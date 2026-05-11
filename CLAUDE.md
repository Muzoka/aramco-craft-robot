# CLAUDE.md · root project instructions (auto-loaded)

This file is auto-loaded by Claude Code at the start of every session in this repo. Read it before anything else, then `README.md`, then `docs/SHOWCASE-CONCEPT.md`.

## What this repo is

**Aramco ITC Multi-Craft Showcase Robot** — a demo robot for an upcoming event, built to demonstrate that the technical crafts taught at Aramco ITC (Operations & Maintenance, PCSD, Electrical, Welding, Mechanical, Machinist) can build one integrated system together.

This is **Project B** in a two-project portfolio. **Project A** lives in a separate repo at `https://github.com/Muzoka/arduino-robotics` (a 1-sensor speed racer for a head-to-head competition). When the user says "ship X" without specifying the project, ask which one they mean.

Current status: **planning**. The concept is documented but no build has started. See `docs/SHOWCASE-CONCEPT.md`.

## How AI assistants work in this repo

Same two-Claude framework as `arduino-robotics`:

1. **Claude Code** (terminal CLI) — code, git, branch/PR/merge, structured reports.
2. **Claude in Chrome** (browser extension) — Wokwi simulation, visual verification of behavior.

Coordination is via GitHub (canonical exchange medium) and filesystem inboxes in `HANDOFF/agent-protocol/`.

Full workflow: `HANDOFF/AGENT-PROTOCOL.md`.

## Hard rules in this repo

- Never push to `origin/main` without an explicit user OK in chat.
- Use feature branches + PRs for new work (pattern: `feat/v0.X-…`, `fix/…`, `docs/…`).
- AI attribution in commits is forbidden. No `Co-Authored-By: Claude…` trailers.
- Inbox files are the live communication channel — overwrite freely each cycle.
- **The showcase is a multi-craft demo, not a competition.** Goal is integration, not raw performance.

## Project Distinction

When working in *this* repo, the deliverables are:

1. **Software** (the PCSD craft's contribution) — Arduino sketch(es) and Wokwi diagrams.
2. **Documentation** for the other crafts' contributions:
   - **O&M:** operating procedures, startup checklist, troubleshooting flowchart
   - **Electrical:** wiring diagrams, terminal-block layouts, labeled harness photos (once built)
   - **Welding:** frame drawings, welded-joint references (once built)
   - **Mechanical:** drive train sketches, gear-ratio calcs
   - **Machinist:** parts drawings (mounts, brackets, wheel hubs) — once built
3. **The integration story** — how it all fits together for the demo.

We don't fabricate the physical parts here (that's the actual craft work in the workshop). We document and code.

## Pointer files

| Topic | File |
|---|---|
| **Concept / plan** | `docs/SHOWCASE-CONCEPT.md` |
| **What each craft contributes** | `docs/CRAFT-CONTRIBUTIONS.md` |
| Two-Claude collaboration protocol | `HANDOFF/AGENT-PROTOCOL.md` |
| Inbox · Chrome → Code | `HANDOFF/agent-protocol/INBOX-from-claude-chrome.md` |
| Inbox · Code → Chrome | `HANDOFF/agent-protocol/INBOX-from-claude-code.md` |
| Severity / status / naming | `HANDOFF/agent-protocol/CONVENTIONS.md` |
| Claude-in-Chrome bootstrap prompt | `HANDOFF/agent-protocol/CLAUDE-IN-CHROME-PROMPT.md` |
| Related repo (speed racer) | `https://github.com/Muzoka/arduino-robotics` |

## Quick session-start checklist for Claude Code

1. Read this file.
2. Read `README.md` and `docs/SHOWCASE-CONCEPT.md`.
3. **Check `HANDOFF/agent-protocol/INBOX-from-claude-chrome.md`** for findings to act on.
4. Run `git log --oneline -10` to see recent activity.
5. Run `git status` for uncommitted changes.
6. Decide what to do based on the user's request + the inbox state.
