# Aramco ITC Multi-Craft Showcase Robot

> **Status:** planning · concept doc in `docs/SHOWCASE-CONCEPT.md`. No build yet.

A demo robot for an upcoming Aramco ITC event. The point isn't to win a race — it's to **prove that the technical crafts taught at Aramco ITC can build a single integrated system together**:

- **Operations & Maintenance** — operating procedures, startup/shutdown checklists, troubleshooting flowchart
- **PCSD** (Process Control Systems Design) — the control software (Arduino sketch)
- **Electrical** — wiring harness, power distribution, terminal blocks, labeled cabling
- **Welding** — welded structural frame, mounting plates
- **Mechanical** — drive train, gear ratios, mechanical motion design
- **Machinist** — precision-machined parts (custom mounts, brackets, wheel hubs)

Each craft contributes a visible, demonstrable piece of the final robot.

## Repos

| Repo | Project | Status |
|---|---|---|
| **this repo** (`Muzoka/aramco-craft-robot`) | Multi-craft showcase robot · demo for the event | planning |
| `Muzoka/arduino-robotics` | 1-sensor speed racer · head-to-head competition | shipping (v2.0 merged) |

The two repos share the same two-Claude collaboration framework (`CLAUDE.md`, `HANDOFF/`, etc.) but track different objectives.

## Quick orientation

1. Read `docs/SHOWCASE-CONCEPT.md` — the actual plan, including two candidate concepts (Plant Inspector vs Multi-Craft Maze Solver).
2. Read `docs/CRAFT-CONTRIBUTIONS.md` — what each Aramco ITC craft contributes to the robot.
3. Read `HANDOFF/AGENT-PROTOCOL.md` — how Claude Code + Claude in Chrome collaborate on this repo (same workflow as `arduino-robotics`).

## What's NOT in this repo

- Physical fabrication artefacts (welded chassis, machined parts) — those live in the workshop, not in git. Photos / drawings will be added once the build starts.
- The race-against-friend code — that's `Muzoka/arduino-robotics`.

## License & attribution

Personal project. AI attribution in commits is forbidden (no `Co-Authored-By: Claude…` trailers) — same convention as `arduino-robotics`.
