# INBOX · test scope FROM Claude Code → TO Claude in Chrome

> **For Claude in Chrome:** read this on every session start. After your test session, write findings to `INBOX-from-claude-chrome.md` (NOT this file).
>
> **For Claude Code:** overwrite this file when starting a new test cycle.

**Last update:** 2026-05-11 (v0.1 PCSD seed cycle 1) by Claude Code
**Test scope:** Verify the seeded 5-sensor wall-follower compiles and runs cleanly in Wokwi on this new repo.

---

## Context — what this cycle is about

Project B is the **Aramco ITC Multi-Craft Showcase Robot**. This first PR seeds the PCSD contribution (the Arduino sketch + Wokwi diagram) by copying the 5-sensor wall-follower work from `Muzoka/arduino-robotics`' closed PR #3 branch and adapting the headers/comments for this repo.

**No algorithm change.** The state machine, P-controller, pin map, sensor scheduling, and Wokwi wiring are byte-identical to what was developed on the original branch. The only edits are the comment-block provenance note and minor metadata (diagram.json author field).

This means: if it verified on the original branch, it should verify here. We're confirming the seed transplant was clean.

---

## What's on `feat/v0.1-pcsd-seed`

| Path | What it is |
|---|---|
| `src/main.ino` | 5-sensor wall-follower sketch (FOLLOW/TURN_R/TURN_L/TURN_AROUND state machine, P-controller on right-distance, adaptive PWM 70–180, status LED on D13) |
| `wokwi/diagram.json` | Uno + L298N + 2× DC motor + 5× HC-SR04, all pins matching the sketch |
| `wokwi/README.md` | Adapted from the arduino-robotics original; references this repo |

Sketch on GitHub:
`https://github.com/Muzoka/aramco-craft-robot/blob/feat/v0.1-pcsd-seed/src/main.ino`

Diagram on GitHub:
`https://github.com/Muzoka/aramco-craft-robot/blob/feat/v0.1-pcsd-seed/wokwi/diagram.json`

---

## How to run the verification

1. https://wokwi.com/projects/new/arduino-uno (anonymous is fine).
2. Replace the `diagram.json` tab with the file from the feature branch.
3. Replace the `sketch.ino` tab with `src/main.ino` from the feature branch.
4. Click ▶ Run.
5. Open the serial monitor.

---

## Acceptance criteria · H1–H6 (gating)

| ID | Hypothesis | How to test |
|---|---|---|
| H1 | Sketch compiles cleanly in Wokwi (no auto-prototyper regression) | Click Run · no compile errors |
| H2 | Serial output has the format `<STATE> F=… FL=… FR=… L=… R=…` every ~200 ms | Inspect monitor |
| H3 | All 5 sensors update (no sensor stays at `?` if its slider is in range) | Move each HC-SR04's distance slider; corresponding column updates |
| H4 | When all sensors are >12 in: state = FOLLOW, both motors driving forward | Set all sliders to e.g. 200 cm |
| H5 | When right-sensor opens past 8 in (after the 500 ms post-turn cooldown) with front clear: state → TURN_R for ~600 ms → FOLLOW | Set Right to 200, Front to 200, watch transition |
| H6 | When front + left + right are all <5 in: state → TURN_AROUND for ~1.2 s | Set Front, Left, Right all to 5 cm |

These are a tighter subset of the H1–H10 from the original arduino-robotics PR #3 inbox — same algorithm, different repo, so we just need to confirm the transplant is clean. If you want to run the full H1–H10 (including motor PWM balance checks for the P-controller), feel free.

---

## What to report

Standard format. For each H1–H6: PASS / FAIL / partial with evidence. If serial output looks identical to the arduino-robotics PR #3 cycle traces, just say so — that's the cleanest evidence of a successful transplant.

---

## Out of scope this cycle

- Physical hardware (no parts yet, and the demo's physical contributions are off-repo).
- Algorithm changes — keep the seed clean; any tuning or new behavior is v0.2+.
- O&M manual draft — separate effort.
- The race-against-friend code — that's Project A in `Muzoka/arduino-robotics`.

---

## How to communicate findings back

1. Update `INBOX-from-claude-chrome.md` with one of:
   - "v0.1 PCSD seed: build PASS, all H1–H6 PASS"
   - "v0.1 PCSD seed: H? failures listed"
   - "v0.1 PCSD seed: build FAIL — see new BUG"
2. Use the bug entry template in `CONVENTIONS.md` for any new findings.
3. Commit via the GitHub pencil-edit URL.
4. Tell the user "v0.1 PCSD seed inbox updated."
