# Wokwi simulation

This directory contains the simulation surface for the Aramco ITC Multi-Craft Showcase Robot — specifically, the PCSD (Process Control Systems Design) contribution. We use **Wokwi** (https://wokwi.com) as the simulator because:

- The wiring is text (`diagram.json`), so it lives in git, diffs cleanly in PRs, and AI can write it directly.
- Wokwi has a stock `wokwi-l298n` part — no L293D substitution dance.
- Wokwi runs the real `arduino-cli` toolchain, so build issues like the auto-prototyper bug surface in seconds.

## Files

- `diagram.json` — wiring (parts + connections). The single source of truth for the simulated circuit.
- `README.md` — this file.

The Arduino sketch is at `src/main.ino` (one level up).

## How to run the simulation

### Quick path (no signup, no save)

1. Open https://wokwi.com/projects/new/arduino-uno in your browser.
2. The page has two tabs: **`sketch.ino`** and **`diagram.json`**.
3. Replace the contents of `diagram.json` with `wokwi/diagram.json` from this repo.
4. Replace the contents of `sketch.ino` with `src/main.ino` from this repo.
5. Click the green ▶ play button. Build runs, simulator boots.
6. Click the serial monitor icon (top-right of the canvas) to watch distance output.
7. To trigger the obstacle behavior: drag the orange ball that appears in front of the HC-SR04 closer to the sensor. When it crosses ~5 in (~12.7 cm), the bot enters STOPPED → BACKING → TURNING.

That's it. No account needed. Closing the tab loses the project — for persistence, sign in with a free Wokwi account and click "Save."

### VS Code path (requires Wokwi extension + a built firmware)

If you're already running `arduino-cli` locally and want to simulate without leaving your editor:

1. Install the [Wokwi VS Code extension](https://marketplace.visualstudio.com/items?itemName=Wokwi.wokwi-vscode).
2. Build the sketch: `arduino-cli compile --fqbn arduino:avr:uno src/main.ino --output-dir build/`
3. Add a `wokwi/wokwi.toml` (not in repo by default — generate locally):
   ```toml
   [wokwi]
   version = 1
   firmware = '../build/main.ino.hex'
   elf      = '../build/main.ino.elf'
   ```
4. Open `wokwi/diagram.json` in VS Code → command palette → "Wokwi: Start Simulator."

The web flow above is fine for verification cycles. The VS Code flow is nice when you're iterating on the sketch locally.

## Pin map (matches `src/main.ino`)

| Connection | Wokwi pin string |
|---|---|
| Left motor enable (PWM)  | `uno:9` ↔ `drv:ENA` |
| Left motor IN1           | `uno:8` ↔ `drv:IN1` |
| Left motor IN2           | `uno:7` ↔ `drv:IN2` |
| Right motor IN3          | `uno:5` ↔ `drv:IN3` |
| Right motor IN4          | `uno:4` ↔ `drv:IN4` |
| Right motor enable (PWM) | `uno:3` ↔ `drv:ENB` |
| HC-SR04 TRIG             | `uno:10` ↔ `hc:TRIG` |
| HC-SR04 ECHO             | `uno:11` ↔ `hc:ECHO` |
| HC-SR04 power            | `uno:5V` ↔ `hc:VCC`, `uno:GND.2` ↔ `hc:GND` |
| L298N power              | `uno:5V` ↔ `drv:VCC`, `uno:GND.1` ↔ `drv:GND` |
| Motor outputs            | `drv:OUT1/2` → left motor, `drv:OUT3/4` → right motor |

The same pin assignments are documented in the comment block at the top of `src/main.ino` and in `docs/WIRING.md`.

## When the diagram needs editing

Two cases come up:

1. **Adding a part** (e.g. side distance sensors in v1.2). Add an entry to `parts`, then a connection per wire to `connections`. Wokwi parts catalog: https://docs.wokwi.com (search "Parts").
2. **Tweaking the layout.** The `top`/`left` numbers are pixel coordinates on the canvas. If the parts overlap visually after import, drag them in the Wokwi editor and copy the new coordinates back into `diagram.json`.

Behavioral changes (timings, thresholds, state machine) live in `src/main.ino`, not here.
