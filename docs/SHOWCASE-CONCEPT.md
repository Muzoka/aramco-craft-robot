# Showcase concept

## The brief

Build a robot demonstration for an Aramco ITC event where **every craft taught at the centre contributes a visible piece of the final robot**. The audience should be able to look at the robot, point at any part of it, and a craft instructor should be able to say "that's our work."

Crafts to feature:

- **Operations & Maintenance (O&M)**
- **PCSD** — Process Control Systems Design
- **Electrical**
- **Welding**
- **Mechanical**
- **Machinist**

This is a **demo**, not a competition. We're not racing anyone. The judge is the audience experiencing the integration.

## Two candidate concepts

### Concept B-1 — "Multi-Craft Wall-Follower" (recommended starting point)

A robot that autonomously navigates a small tabletop course (a curved corridor or open room with obstacles), using 5 ultrasonic sensors for awareness. Reuses the 5-sensor wall-following sketch already written in `arduino-robotics`'s closed PR #3 branch (`feat/v1.2-wall-follower`).

**Why this is the recommended v0.1 target:**
- The PCSD contribution (software) is **already ~80% done** — `feat/v1.2-wall-follower` has a real 5-sensor right-hand wall-follower with P-controller, adaptive speed, and a 4-state machine.
- The *visible* differentiator is the **build quality**: a welded steel chassis, machined sensor brackets, a clean labeled wiring harness, posted O&M procedures.
- Lower risk: we already know the software works; what we're proving is that the crafts can produce a polished physical realisation of it.

**Build:**

| Craft | Contribution |
|---|---|
| Welding   | TIG-welded aluminium chassis (16 cm × 20 cm tray with raised sides) |
| Machinist | Precision-machined sensor brackets (5×) and motor mounts (2×) |
| Mechanical | Drive train: 2 DC gearmotors @ 6 V / 1:48 ratio, 65 mm wheels, ball-caster front, balanced weight distribution |
| Electrical | Wiring harness with terminal strips, fused 12 V→5 V regulation, labeled cables, twisted-pair sensor runs |
| PCSD      | 5-sensor wall-follower code (reuse the closed PR #3 work — adapted for this repo's main.ino) |
| O&M       | Printed maintenance manual: power-on checklist, motor + sensor diagnostic procedure, troubleshooting flowchart, daily-care routine |

**Demo flow (3-5 minutes per run):**

1. Audience member places the robot at the entrance of a course (taped lines or low walls on a table or floor).
2. Operator follows the printed O&M startup checklist (verify battery voltage, sensor function, motor freedom).
3. Press start. Robot autonomously follows the right wall, navigating turns and openings.
4. Robot reaches the end. Stops, plays a tone (optional buzzer).
5. Operator points to a board explaining each craft's contribution.

### Concept B-2 — "Plant Inspector" (stretch target / v1.0)

Same physical robot as B-1 but with added **marker-reading and status-reporting** behaviour. Simulates an autonomous plant-inspection bot.

**Additional build elements (beyond B-1):**

- **Electrical**: addition of a 16×2 I²C LCD module for status display
- **PCSD**: marker recognition + status state machine (read colour markers via a simple TCS3200 or similar, or RFID tags via MFRC522 if budget allows)
- **O&M**: inspection logbook template, simulated "operating procedure" for plant rounds

**Demo flow:**

1. Robot is at a "control room" placard.
2. Audience presses "start round."
3. Robot drives the course, stopping briefly at 3-5 "equipment" markers (placards labelled "P-101 Pump", "V-201 Valve", etc.).
4. At each marker, the LCD displays e.g. `P-101: STATUS OK` based on a colour code on the marker (green=OK, yellow=watch, red=fault).
5. Robot returns to start, displays `ROUND COMPLETE · 5/5 INSPECTED`.

Concept B-2 is harder (needs an additional sensor, a display, and more software) but tells a richer story.

## Recommended trajectory

```
v0.1 — Concept B-1: multi-craft wall-follower
       ─ ship the integration, prove the crafts can produce a polished robot
       ─ deliverable: working robot + printed O&M manual + craft-contribution placards

v0.2 — Refinement: tuning + demo polish
       ─ tune motor speed, turn timing, sensor placement on real hardware
       ─ rehearse the demo, time it, choreograph the operator's narration

v1.0 — Concept B-2: plant inspector (optional, if time + budget allow)
       ─ add marker reading, LCD display, inspection logbook
       ─ richer demo story
```

## What goes in this repo

- **The PCSD contribution** — Arduino sketch (`src/main.ino`) + Wokwi simulator (`wokwi/diagram.json`)
- **The O&M contribution** — operating manual, startup checklist, troubleshooting guide (under `docs/o-and-m/`)
- **Reference photos** of the physical contributions (under `docs/build/`) as the build progresses — welded chassis, machined parts, wiring harness
- **The integration story** — the demo script, the placard text, the operator narration

## What does NOT go in this repo

- Physical hardware (chassis, motors, electronics) — those live in the workshop
- Photographs of work-in-progress that haven't been approved by the user
- The race-against-friend code — that's `Muzoka/arduino-robotics`

## Status

| Item | Status |
|---|---|
| Concept doc (this file) | Drafted 2026-05-11 |
| Craft-contribution breakdown | `docs/CRAFT-CONTRIBUTIONS.md` |
| PCSD code (sketch) | Not started in this repo · seed candidate: `arduino-robotics` closed PR #3 branch |
| Wokwi diagram | Not started in this repo · seed candidate: same source |
| O&M manual | Not started |
| Build (welding, machining, electrical, mechanical) | Not started · physical work, not a git artefact |
| Demo script | Not started |

Next step (when user says ship): branch `feat/v0.1-pcsd-seed`, copy the 5-sensor wall-follower sketch + diagram from `arduino-robotics` closed PR #3, adapt for this repo, open PR.
