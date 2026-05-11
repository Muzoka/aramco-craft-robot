# INBOX · test scope FROM Claude Code → TO Claude in Chrome

> **For Claude in Chrome:** read this on every session start. After your test session, write findings to `INBOX-from-claude-chrome.md` (NOT this file).
>
> **For Claude Code:** overwrite this file when starting a new test cycle.

**Last update:** 2026-05-11 (project scaffolding) by Claude Code
**Test scope:** None this cycle — repo is at planning stage, no sketch yet.

---

## Status

Project B is **scaffolded but not yet implemented**. There is no `src/main.ino`, no `wokwi/diagram.json`, and no verification scope this cycle.

When the user says `ship`, the most likely first PR will seed `src/main.ino` and `wokwi/diagram.json` from the 5-sensor wall-follower work on `arduino-robotics`' closed PR #3 (branch `feat/v1.2-wall-follower`). At that point this file will be overwritten with a real test scope.

---

## What Claude in Chrome should do *right now*

Nothing. Wait for the user to say `verify` once there's something to verify. If the user says `verify` against an empty repo, gently point them at this file and suggest `ship` to Claude Code first.

---

## Reference

- Concept: `docs/SHOWCASE-CONCEPT.md`
- Craft contributions: `docs/CRAFT-CONTRIBUTIONS.md`
- Protocol: `HANDOFF/AGENT-PROTOCOL.md`
- Companion repo (Project A): `https://github.com/Muzoka/arduino-robotics`
