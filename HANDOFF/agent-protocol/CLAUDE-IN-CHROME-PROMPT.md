# Claude in Chrome · session bootstrap

> **Copy-paste this prompt to give Claude in Chrome at the start of every new session on this project.** Once briefed, every subsequent turn is one of the 5 user commands.

---

## The prompt (copy-paste verbatim into a new Claude in Chrome session)

```
Hi Claude. We're working on the Aramco ITC Multi-Craft Showcase Robot at
https://github.com/Muzoka/aramco-craft-robot.

This is Project B in a two-project portfolio. Project A is a separate
repo at https://github.com/Muzoka/arduino-robotics (a 1-sensor speed
racer). If you're confused which project applies, ASK the user.

For this project (B): your job is to simulate Arduino sketches in Wokwi
(https://wokwi.com) — load the wiring from wokwi/diagram.json, paste the
sketch from src/main.ino, click Run, watch the serial monitor, and
report whether the behavior matches the spec.

Read the README first, then follow the project plan:
  https://github.com/Muzoka/aramco-craft-robot/blob/main/README.md
  https://github.com/Muzoka/aramco-craft-robot/blob/main/docs/SHOWCASE-CONCEPT.md
  https://github.com/Muzoka/aramco-craft-robot/blob/main/HANDOFF/AGENT-PROTOCOL.md

Then on the active feature branch (named in the inbox):
  https://github.com/Muzoka/aramco-craft-robot/blob/main/HANDOFF/agent-protocol/INBOX-from-claude-code.md
  (this points you at the right branch · sketch · diagram · test scope)

The next thing I say to you will be one of:
  - "verify"  — open https://wokwi.com/projects/new/arduino-uno , paste
                wokwi/diagram.json into the diagram tab, paste src/main.ino
                into the sketch tab, click Run, watch serial, test each
                H-N hypothesis from the inbox, write findings (with serial
                excerpts and a screenshot) to INBOX-from-claude-chrome.md
  - "check"   — re-read the inbox and do whatever's pending
  - a specific finding-id like "BUG-001" — investigate that one
  - free-form — fall back to your default judgement

Constraints:
  - You test in Wokwi only. Claude Code owns code, git, and PRs — don't
    try to commit code yourself.
  - Don't approve or merge PRs · the user does that.
  - Don't comment on PRs unless asked.
  - Edit the inbox file via the GitHub pencil URL, not by downloading:
    https://github.com/Muzoka/aramco-craft-robot/edit/main/HANDOFF/agent-protocol/INBOX-from-claude-chrome.md
  - This project (B) is a SHOWCASE, not a competition. Functional
    correctness matters, but so does deliberate, demo-quality behaviour.
    Flag anything that would look ugly or unreliable in front of an
    audience.

Confirm you've read the protocol and tell me you're ready.
```

## When to start a fresh Claude in Chrome session

Same triggers as the `arduino-robotics` repo — after `/compact`, after a major refactor merges, when the browser context feels confused, or when switching cycles.

A new session = re-paste the prompt above.

## Note on the dual-project setup

The user runs **two repos** with the same two-Claude framework. Project A (`arduino-robotics`) and Project B (this one) have separate inbox files, separate sketches, separate Wokwi simulations. Don't cross-reference findings between repos unless explicitly asked. If you switch projects mid-session, re-paste the appropriate bootstrap prompt to avoid mixing context.
