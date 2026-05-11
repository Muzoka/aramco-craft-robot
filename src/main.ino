// Aramco ITC Showcase Robot · v0.1 PCSD seed
// 5-sensor wall-follower with P-controller + diagonal lookahead.
//
// This is the PCSD (Process Control Systems Design) contribution to the
// multi-craft showcase. The other contributions — welded chassis (welding),
// machined mounts (machinist), wired harness (electrical), drive train
// (mechanical), operating manual (O&M) — are documented in
// docs/CRAFT-CONTRIBUTIONS.md and built off-repo.
//
// Provenance: seeded from the Muzoka/arduino-robotics closed PR #3
// branch (`feat/v1.2-wall-follower`), where the algorithm was originally
// developed and verified in Wokwi. The arduino-robotics repo then
// pivoted to a 1-sensor speed racer (Project A); this 5-sensor design
// found its home here as the basis for the showcase demo.
//
// Hardware:
//   Arduino Uno R3, L298N H-bridge, 5× HC-SR04, 2× DC motors.
//
// Pin map (17 of 18 usable I/O):
//   Left  motor:  ENA=D9   IN1=D8   IN2=D7
//   Right motor:  ENB=D3   IN3=D5   IN4=D4
//   HC-SR04 Front       : TRIG=D10  ECHO=D11   (forward)
//   HC-SR04 Front-Left  : TRIG=D2   ECHO=D12   (~45° left of forward)
//   HC-SR04 Front-Right : TRIG=A0   ECHO=A1    (~45° right of forward)
//   HC-SR04 Left        : TRIG=A2   ECHO=A3    (90° left)
//   HC-SR04 Right       : TRIG=A4   ECHO=A5    (90° right — wall reference)
//   Status LED  : D13 (LED_BUILTIN)
//   D6: free
//
// Algorithm: right-hand wall-follower.
//   FOLLOW (default): drive forward; a P-controller on the right-distance
//   error keeps the right wall at WALL_TARGET_INCHES. Base PWM scales
//   with min(front, front-left, front-right) clearance so the bot is
//   fast in long corridors and slow before walls. No stop-and-reverse.
//
//   Decision tree (right-hand rule, evaluated each loop iteration):
//     1. (after a brief post-turn cooldown) right > WALL_LOST_INCHES
//          AND front not imminent → TURN_RIGHT (90°, time-based)
//     2. front < FRONT_BLOCKED_INCHES:
//          if right also clear → TURN_RIGHT (preferred, right-hand rule)
//          else if left  > SIDE_OPEN_INCHES → TURN_LEFT
//          else → TURN_AROUND (180°)
//     3. else → FOLLOW (drive + PID)
//
// Sensor scheduling: round-robin, one sensor per loop iteration. Each
// pulseIn blocks up to 30 ms (timeout) but typically 1-5 ms in-range,
// so the loop runs at ~50-200 Hz and all 5 sensors refresh in <150 ms.
//
// Limits to be aware of:
//   - No wheel encoders → 90° turns are open-loop time-based; tune
//     TURN_90_MS on physical hardware for your motor/chassis combo.
//   - No IMU → heading drift accumulates; fine for a short demo run,
//     flag for any sustained operation.
//
// State representation: const uint8_t (built-in type), not a user-defined
// C++ enum. The Arduino auto-prototyper inserts function forward
// declarations at the top of the translation unit before user types are
// visible — using a built-in for state values sidesteps that ordering
// pitfall. Don't "clean this up" by re-introducing an enum.

const uint8_t ENA = 9, IN1 = 8, IN2 = 7;
const uint8_t ENB = 3, IN3 = 5, IN4 = 4;

// Sensor index conventions
const uint8_t S_FRONT = 0;
const uint8_t S_FL    = 1;
const uint8_t S_FR    = 2;
const uint8_t S_LEFT  = 3;
const uint8_t S_RIGHT = 4;
const uint8_t SENSOR_COUNT = 5;

const uint8_t TRIG_PINS[SENSOR_COUNT] = { 10, 2,  A0, A2, A4 };
const uint8_t ECHO_PINS[SENSOR_COUNT] = { 11, 12, A1, A3, A5 };
const char* const SENSOR_LABELS[SENSOR_COUNT] = { "F", "FL", "FR", "L", "R" };

const uint8_t LED_PIN = 13;

// Tunables — distances in inches
const float WALL_TARGET_INCHES   = 4.0;
const float WALL_LOST_INCHES     = 8.0;   // right > this → "wall opened, turn right"
const float FRONT_BLOCKED_INCHES = 5.0;
const float SIDE_OPEN_INCHES     = 6.0;
const float FRONT_FAR_INCHES     = 14.0;  // front > this → cruise speed

// Tunables — PWM
const int PWM_MAX  = 180;
const int PWM_MIN  =  70;
const int PWM_BASE = 110;
const float KP     = 8.0;

// Tunables — timing (ms)
const unsigned long TURN_90_MS              = 600;
const unsigned long TURN_180_MS             = 1200;
const unsigned long POST_TURN_COOLDOWN_MS   = 500;
const unsigned long PRINT_MS                = 200;

// State machine
const uint8_t ST_FOLLOW      = 0;
const uint8_t ST_TURN_RIGHT  = 1;
const uint8_t ST_TURN_LEFT   = 2;
const uint8_t ST_TURN_AROUND = 3;
const char* const STATE_LABELS[4] = { "FOLLOW", "TURN_R", "TURN_L", "TURN_180" };

uint8_t state = ST_FOLLOW;
unsigned long stateEnteredAt   = 0;
unsigned long lastTurnExitedAt = 0;
unsigned long lastPrintAt      = 0;

float distances[SENSOR_COUNT] = { -1, -1, -1, -1, -1 };
uint8_t currentSensor = 0;

void left_set(int pwm) {
  if (pwm > 0)      { digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);  analogWrite(ENA, constrain(pwm, 0, 255)); }
  else if (pwm < 0) { digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH); analogWrite(ENA, constrain(-pwm, 0, 255)); }
  else              { digitalWrite(IN1, LOW);  digitalWrite(IN2, LOW);  analogWrite(ENA, 0); }
}

void right_set(int pwm) {
  if (pwm > 0)      { digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);  analogWrite(ENB, constrain(pwm, 0, 255)); }
  else if (pwm < 0) { digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH); analogWrite(ENB, constrain(-pwm, 0, 255)); }
  else              { digitalWrite(IN3, LOW);  digitalWrite(IN4, LOW);  analogWrite(ENB, 0); }
}

void all_stop() { left_set(0); right_set(0); }
void drive(int leftPwm, int rightPwm) { left_set(leftPwm); right_set(rightPwm); }

void readNextSensor() {
  uint8_t i = currentSensor;
  digitalWrite(TRIG_PINS[i], LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PINS[i], HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PINS[i], LOW);
  unsigned long duration = pulseIn(ECHO_PINS[i], HIGH, 30000UL);
  distances[i] = (duration == 0) ? -1.0 : duration / 148.0;
  currentSensor = (currentSensor + 1) % SENSOR_COUNT;
}

// -1 (out of range / no echo) is treated as "very far" for decision purposes.
float distOrFar(uint8_t s) {
  return (distances[s] < 0) ? 100.0 : distances[s];
}

void enterState(uint8_t s) {
  uint8_t prev = state;
  if ((prev == ST_TURN_RIGHT || prev == ST_TURN_LEFT || prev == ST_TURN_AROUND) && s == ST_FOLLOW) {
    lastTurnExitedAt = millis();
  }
  state = s;
  stateEnteredAt = millis();
  if (s != ST_FOLLOW) all_stop();
}

void followWall() {
  // P-controller on right-distance error — right wall is our reference
  float right = distOrFar(S_RIGHT);
  if (right > 12.0) right = 12.0;          // saturate so PID doesn't peg
  float error = WALL_TARGET_INCHES - right;
  float correction = KP * error;

  // Adaptive speed from forward + diagonal clearance
  float clearance = distOrFar(S_FRONT);
  if (distOrFar(S_FL) < clearance) clearance = distOrFar(S_FL);
  if (distOrFar(S_FR) < clearance) clearance = distOrFar(S_FR);

  int base;
  if (clearance > FRONT_FAR_INCHES) {
    base = PWM_MAX;
  } else if (clearance < FRONT_BLOCKED_INCHES * 1.5) {
    base = PWM_MIN;
  } else {
    float t = (clearance - FRONT_BLOCKED_INCHES * 1.5) / (FRONT_FAR_INCHES - FRONT_BLOCKED_INCHES * 1.5);
    base = PWM_MIN + (int)((PWM_MAX - PWM_MIN) * t);
  }

  drive(base + (int)correction, base - (int)correction);
}

void setup() {
  pinMode(ENA, OUTPUT); pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  for (uint8_t i = 0; i < SENSOR_COUNT; i++) {
    pinMode(TRIG_PINS[i], OUTPUT);
    pinMode(ECHO_PINS[i], INPUT);
    digitalWrite(TRIG_PINS[i], LOW);
  }
  pinMode(LED_PIN, OUTPUT);

  Serial.begin(9600);
  enterState(ST_FOLLOW);
}

void loop() {
  readNextSensor();
  unsigned long now = millis();

  // Heartbeat LED — solid in FOLLOW, fast-blink in any turn state
  digitalWrite(LED_PIN, (state == ST_FOLLOW) ? HIGH : ((now / 100) & 1));

  // Periodic serial trace
  if (now - lastPrintAt >= PRINT_MS) {
    lastPrintAt = now;
    Serial.print(STATE_LABELS[state]);
    for (uint8_t i = 0; i < SENSOR_COUNT; i++) {
      Serial.print(" "); Serial.print(SENSOR_LABELS[i]); Serial.print("=");
      if (distances[i] < 0) Serial.print("?");
      else                  Serial.print(distances[i], 1);
    }
    Serial.println();
  }

  switch (state) {
    case ST_FOLLOW: {
      float front = distOrFar(S_FRONT);
      float right = distOrFar(S_RIGHT);
      float left  = distOrFar(S_LEFT);
      bool postTurnCooldown = (now - lastTurnExitedAt < POST_TURN_COOLDOWN_MS);

      if (!postTurnCooldown && right > WALL_LOST_INCHES && front > FRONT_BLOCKED_INCHES * 1.2) {
        // Right corridor opened — take it (right-hand rule)
        enterState(ST_TURN_RIGHT);
      } else if (front < FRONT_BLOCKED_INCHES) {
        // Front blocked — pick a turn direction
        if (right > FRONT_BLOCKED_INCHES) {
          // Right is clearer — turn right
          enterState(ST_TURN_RIGHT);
        } else if (left > SIDE_OPEN_INCHES) {
          enterState(ST_TURN_LEFT);
        } else {
          enterState(ST_TURN_AROUND);
        }
      } else {
        followWall();
      }
      break;
    }

    case ST_TURN_RIGHT:
      drive(PWM_BASE, -PWM_BASE);            // left fwd, right rev → tank-turn right
      if (now - stateEnteredAt >= TURN_90_MS) enterState(ST_FOLLOW);
      break;

    case ST_TURN_LEFT:
      drive(-PWM_BASE, PWM_BASE);            // tank-turn left
      if (now - stateEnteredAt >= TURN_90_MS) enterState(ST_FOLLOW);
      break;

    case ST_TURN_AROUND:
      drive(PWM_BASE, -PWM_BASE);            // 180° via right turn
      if (now - stateEnteredAt >= TURN_180_MS) enterState(ST_FOLLOW);
      break;
  }
}
