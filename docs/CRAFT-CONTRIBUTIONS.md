# Craft contributions

Each Aramco ITC craft contributes a visible, demonstrable piece of the showcase robot. This file is the **per-craft breakdown** of what's built where, by whom (in role terms), and what it proves at the demo.

The matrix below is the canonical reference. Update it when scope shifts. Each row's "Demonstrates" column should land in the operator's narration at the event.

## Concept B-1 (multi-craft wall-follower)

### 1. Operations & Maintenance (O&M)

**Contribution:** the **printed operating manual** displayed alongside the robot at the demo.

**Contents of the manual:**
- Pre-run checklist (12-volt battery voltage, all 5 sensors reading distance, motor freedom, no loose connectors)
- Startup procedure (power-on order, expected serial-monitor signature)
- Running procedure (where to place the bot, how to start, what to expect)
- Shutdown procedure (correct power-down order)
- Troubleshooting flowchart for the three most likely failure modes: a stalled motor, a dead sensor, a stuck state machine
- Daily-care routine (cleaning sensor faces, checking wheel screws, log entry)
- Maintenance log template (date · operator · run count · anomalies · resolution)

**Demonstrates:** that the craft of *running* and *keeping running* a system is a discipline of its own — the difference between "it works once" and "it works every Tuesday."

**Where it lives in this repo:** `docs/o-and-m/` (TBD).

### 2. PCSD (Process Control Systems Design)

**Contribution:** the **Arduino control software** — the bot's decision-making logic.

**Contents:**
- 5-sensor read scheduler (round-robin, non-blocking)
- Right-hand wall-following with P-controller on right-distance
- Adaptive speed (slow near walls, fast in open corridors)
- 4-state machine: FOLLOW · TURN_R · TURN_L · TURN_AROUND
- Status LED feedback
- Serial trace for diagnostics

**Seed candidate:** the sketch on `arduino-robotics`' closed PR #3 branch (`feat/v1.2-wall-follower`). It's already designed, written, and built clean — just needs to be brought over and adapted for this repo's exact deployment.

**Demonstrates:** the craft of designing a control system that is *deterministic* (always does the same thing in the same situation) and *robust* (degrades gracefully when a sensor misreads).

**Where it lives in this repo:** `src/main.ino` (TBD when seeded), `wokwi/diagram.json` (TBD).

### 3. Electrical

**Contribution:** the **wiring harness** — power distribution, signal routing, terminal blocks, cable management.

**Contents:**
- 12 V battery / adapter input with a fuse
- L298N motor driver, properly heat-sunk
- 5 V regulation to the Arduino (using the L298N's onboard regulator, *or* a separate buck regulator for cleaner 5 V if motor noise becomes a problem)
- Terminal blocks for sensor power rails (one 5 V rail, one GND rail)
- Twisted-pair runs for each HC-SR04's TRIG/ECHO to reduce crosstalk on long sensor cables
- Each cable labeled (heat-shrink labels) with its endpoint name (e.g. `HC-FL-TRIG → D2`)
- All connections terminated in dupont or Wago-style connectors (no bare twists, no electrical tape over solder joints)

**Demonstrates:** the craft of *making electrical work survive*. Someone unfamiliar with the bot should be able to trace any signal in under 30 seconds.

**Where it lives in this repo:** wiring diagram and photos in `docs/electrical/` (TBD).

### 4. Welding

**Contribution:** the **structural chassis** — the metal frame that the robot is built on.

**Contents:**
- TIG-welded aluminium tray (16 cm × 20 cm, 2 mm wall stock, 25 mm side walls)
- Welded reinforcement gussets at the corners
- Welded sensor-mount brackets (5×) at the corner positions for the HC-SR04s
- Welded battery-cradle tabs to hold the 12 V supply securely
- All welds dressed and cleaned, no spatter

**Demonstrates:** the craft of joining metal *cleanly enough to be the foundation of a precision system*. The frame's accuracy is what every other contribution sits on.

**Where it lives in this repo:** frame drawing and welded-joint reference photos in `docs/welding/` (TBD).

### 5. Mechanical

**Contribution:** the **drive train and motion design**.

**Contents:**
- 2× DC gearmotor selection (6 V, 1:48 reduction, ~200 RPM no-load) with rationale (matches expected wheel diameter and target ground speed)
- 65 mm rubber-treaded wheels selected for traction on smooth and slightly-textured surfaces
- Ball-caster on the front for tricycle-style steering geometry
- Centre-of-mass calculation — battery placed low and centred for stability
- Motor-mount alignment spec (wheels parallel within 0.5° so the bot tracks straight)
- Wheel-shaft to motor-shaft coupling (set-screw collars or D-bore fit)

**Demonstrates:** the craft of *making motion deterministic*. A bot that wobbles or pulls left can't be reliably tuned in software.

**Where it lives in this repo:** drive-train calcs and motor selection rationale in `docs/mechanical/` (TBD).

### 6. Machinist

**Contribution:** **precision-machined parts** that aren't available off-the-shelf and that the demo can show before/after.

**Contents (candidates):**
- Custom wheel hubs adapting the DC motor shafts to the chosen 65 mm wheels (D-bore + set screw)
- HC-SR04 sensor mounts: machined aluminium brackets that hold the sensor at the correct angle (front: 0°, FL/FR: ±45°, L/R: ±90°)
- Motor mounting plates with screw-hole patterns matched to the welded chassis brackets
- Optional: a turned aluminium "start button" if we want a tactile, hand-machined demo accessory

**Demonstrates:** the craft of *making something fit perfectly that no catalogue sells*. The contrast between an off-the-shelf 3D-printed bracket and a machined aluminium one is the visible payoff.

**Where it lives in this repo:** parts drawings (DXF / PDF) and finished-part photos in `docs/machining/` (TBD).

## Integration matrix

| Craft | Output | Demonstrable at the booth |
|---|---|---|
| O&M       | Printed manual | Audience can read it; operator references it during the demo |
| PCSD      | Working sketch | Audience sees the bot react; serial monitor on a laptop shows live state |
| Electrical| Clean harness | Audience can see labeled cables, terminal strips, no exposed solder |
| Welding   | Welded chassis | Audience can pick up the bot and see the welds |
| Mechanical| Drive train | Audience sees the bot move straight, turn cleanly, hold position |
| Machinist | Machined parts | Side-by-side display: 3D-printed alternative vs the machined original |

## What the audience leaves with

A clear sense that "robotics" is **not just code**. It's a chain of trades — and the chain is only as strong as its weakest link.
