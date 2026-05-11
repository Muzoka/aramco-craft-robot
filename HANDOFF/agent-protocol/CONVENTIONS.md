# Conventions · severity · status · file naming

Both agents (Claude Code and Claude in Chrome) follow these conventions when writing to the inboxes or report files.

---

## Severity scale

| Symbol | Name | Meaning |
|---|---|---|
| 🔴 | block | Surface unrenderable / hard error / function-blocking. Demo cannot proceed. |
| 🟡 | important | Works but the buyer will notice and lose confidence |
| 🟢 | minor | Polish item · doesn't affect demo flow but worth fixing |
| ⚠ | concern | Works on the path tested, but follow-up paths untested |
| ℹ | info | Not a bug · informational note for the other agent |

**Severity tiers for fix-prioritisation:**
- **Tier 1** — every 🔴 block + the highest-impact 🟡. Ship before any new feature.
- **Tier 2** — remaining 🟡 important items. Ship before public demo.
- **Tier 3** — 🟢 minor polish. Ship whenever.

---

## Status taxonomy

| Status | Meaning |
|---|---|
| `Open` | Filed, not yet triaged |
| `Triaged` | Receiving agent acknowledged + assigned a tier |
| `Fixed in PR #N` | Fix shipped on a branch with a PR open for review |
| `Merged in PR #N` | Fix merged to `main`. Issue can be archived. |
| `Won't fix` | Decided not to fix, with reason in the issue body |
| `Cannot reproduce` | Receiving agent could not reproduce; needs more detail |

---

## Bug entry template

```markdown
### BUG-NNN · Title · severity · OWNING-COMMIT-OR-PR

**Where:**   surface(s) affected
**Surface:** specific file path or URL pattern
**Repro:**
1. step 1
2. step 2
3. step 3

**Expected:** (what should happen)

**Actual:**   (what happens)

**Recommendation:** (one-line fix or design note)

**Severity rationale:** (why 🔴/🟡/🟢)

**File:line pointer:** `<path>:LINE` (when known)

**Status:** Open
```

---

## File naming

| File | Purpose | Lifecycle |
|---|---|---|
| `INBOX-from-claude-chrome.md` | Findings/requests Chrome → Code | Overwrite each cycle |
| `INBOX-from-claude-code.md` | Test scope/instructions Code → Chrome | Overwrite each cycle |
| `v1.X-MANUAL-TEST-REPORT.md` | Snapshot of one test cycle, durable | Append-only historical |
| `v1.X-MANUAL-TEST/*.png` | Proof screenshots for that cycle | Co-located with the report |

---

## Branch + PR naming

| Branch prefix | Purpose | PR title prefix |
|---|---|---|
| `feat/v1.X-description` | New feature | `feat(v1.X-A): description` |
| `fix/v1.X-description` | Fix-pass for known bugs | `fix(v1.X-A): description` |
| `test/v1.X-description` | Test report or QA infra | `test(v1.X-A): description` |
| `docs/description` | Docs only | `docs(scope): description` |
| `refactor/description` | Refactor with no behaviour change | `refactor(scope): description` |

**One ship = one PR.** Don't bundle unrelated changes.

---

## Commit messages

Standard conventional-commit format:

```
<type>(v1.X-A): <description>

<body explaining what + why>

<optional: bullet list of file changes>
```

`<type>` is one of `feat`, `fix`, `docs`, `test`, `refactor`, `chore`, `perf`.

**No AI attribution** — never add `Co-Authored-By: Claude…` trailers.
