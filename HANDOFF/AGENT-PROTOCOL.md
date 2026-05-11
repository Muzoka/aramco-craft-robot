# Agent protocol · how the two Claudes collaborate on this repo

Two AI assistants work in parallel on this project, with the user as orchestrator:

- **Claude Code** (terminal CLI) — owns code, git, branches, PRs, structured reports.
- **Claude in Chrome** (browser extension) — owns visual verification: opens Wokwi, runs the sketch, watches serial output, captures behaviour, writes findings.

They don't talk to each other directly. Coordination is through **GitHub** as the canonical exchange medium and through **inbox files** in `HANDOFF/agent-protocol/`.

## The user commands

| Command | Sent to | Effect |
|---|---|---|
| `ship <thing>` | Claude Code | Branch + code + commit + PR |
| `merge` | Claude Code | Merge open PR(s) |
| `verify` | Claude in Chrome | Walk the simulation, write findings to `INBOX-from-claude-chrome.md` |
| `check` | Either | Pull latest, read inbox, do whatever's pending |
| `keep going` | Claude Code | Continue per the standing mandate |
| `compact` | Claude Code | `/compact` between major cycles |

## The cycle

```
USER: "ship X"      → Claude Code: branch + sketch + diagram.json + commit + PR
USER: open Chrome   → paste the bootstrap prompt (once per session)
USER: "verify"      → Claude in Chrome: simulates in Wokwi, writes inbox findings
USER: "check"       → Claude Code: pulls latest, reads inbox, fixes or merges
USER: "merge"       → Claude Code: merges the PR
```

## Inbox files

Two short-lived "talk" files, **overwritten each cycle**:

| File | Direction | Lifecycle |
|---|---|---|
| `agent-protocol/INBOX-from-claude-code.md` | Code → Chrome | Test scope for the upcoming verification cycle |
| `agent-protocol/INBOX-from-claude-chrome.md` | Chrome → Code | Findings from the last verification cycle |

The inbox files are **not historical records**. Durable history goes in commits + PR descriptions.

## Conventions

See `agent-protocol/CONVENTIONS.md` for:

- Severity scale (🔴 block · 🟡 important · 🟢 minor · ⚠ concern · ℹ info)
- Status taxonomy (Open · Triaged · Fixed in PR #N · Merged in PR #N · Won't fix · Cannot reproduce)
- Bug entry template
- File naming
- Branch / PR / commit naming

## What's NOT in scope for the inbox

- **Long-term plans** — those live in `docs/SHOWCASE-CONCEPT.md`.
- **Architecture decisions** — those live in PR descriptions or `docs/`.
- **Personal context** — that's between the user and each Claude session, not committed.

## Differences from the `arduino-robotics` repo

This is **Project B**. The other repo (`arduino-robotics`) is **Project A** — a 1-sensor speed racer for a head-to-head competition. Both repos use the same two-Claude framework but track different objectives. When the user says "ship" without specifying, Claude Code should ask which project.
