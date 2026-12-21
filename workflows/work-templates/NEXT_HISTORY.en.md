# How the NEXT.md Template Evolved

This document traces changes to the `work-templates/NEXT.md` template. Dates and changes come from Git history. The reasons and adoption plan for September 19, 2026, come from the discussion in which those improvements were made. Written October 30, 2026. Last updated December 9, 2026.

## April 25, 2026 — First version

Commit `a7ba7f2`

- Introduced four sections: next actions, unfinished work, files to work on, and notes.
- Asked the writer to identify one or two actions to begin with next time, if possible.
- Gave example filenames and constraints.

This established a short Markdown handoff for resuming the work.

## May 1–2, 2026 — Restoring the general-purpose template

Commits `f064ff7` and `0211178`

- On May 1, the file recorded a specific project's workspace, outputs, and build and test results.
- On May 2, the general-purpose fields from the original template were restored.

These commits restored the file to its role as a template. They illustrate why the template itself needs a distinct role from notes about work on its own directory.

## May 24, 2026 — Guidance on how much history to include

Commit `e5f9f12`

- Explained that the file holds the immediate context needed to resume.
- Suggested covering up to the last five actual working days, or until the current work topic is complete.
- Defined a working day as a day on which work, a decision, verification, or a commit took place.
- Made clear that neither the number of sessions nor calendar days alone determines the boundary.
- Allowed long histories of completed work to be moved to a separate file when necessary, after approval.

This helped keep long histories from obscuring the information needed to restart.

## May 25, 2026 — Dividing responsibilities with backlog.md

Commit `564fc0f`

- Designated `backlog.md` for longer-term remaining work, problems, and deferred items.
- Kept the essential restart information and relevant references in `NEXT.md`.
- Limited the unfinished-work section to items needed for the next working decision.

Immediate restart context and longer-term work could now be managed separately.

## May 27, 2026 — Protecting the operating rules

Commit `1edd32e`

- Added an instruction to retain the opening operating rules.

This kept routine changes to work notes from rewriting the shared operating policy. The wording was later revised to permit a change expressly requested by the user.

## July 24, 2026 — Information protection and the roles of three files

Commit `3741141`

- Limited the suggested time window to dated work records.
- Exempted current specifications, design decisions, reasons for rejecting alternatives, and operating constraints from that window.
- Designated `DECISIONS.md` as the place for decisions and constraints.
- Required checking, before deleting completion history or verification logs, that the information survives in a README, CHANGELOG, identifiable commit, or comparable source.
- Specified that date, line count, or age alone cannot justify deleting information.
- Required advance approval for major restructuring and certain deletions. The proposal must identify the affected material, the reason, and where it will be kept.
- Added sections for current state and related files.

Alongside guidance on length, the template now explicitly protected reasons and constraints from being lost.

## August 2, 2026 — Referring to shared rules outside the template

Commit `155c6e9`

- Replaced the detailed operating rules in the body with a reference to `~/AGENTS.next.md`.
- Instructed the reader to consult those shared rules before reading or updating the file.
- Instructed the reader to ask the user before reorganizing or deleting anything if the shared rules file was unavailable.
- Allowed changes to the opening rules only at the user's explicit request.

A consistent location for the shared rules kept the template concise. The commit diff documents the switch to an external reference. The history of the home-directory file itself is separate.

## September 19, 2026 — Seven refinements

Commit `2af019b`

| Improvement | Change | Purpose |
|---|---|---|
| 1. Clarify what belongs in the record | Limit detailed work history and verification logs to what the next decision requires. | Make restart information easy to find. Follow the shared rules when considering deletion of existing information. |
| 2. Narrow the next action | Replace “if possible” with “as a rule, one or two.” For several topics, give the next action for each. | Provide an immediate starting point while supporting more than one topic. |
| 3. Clarify unfinished-work classification | Put decisions and operating constraints in `DECISIONS.md`. | Alongside the existing backlog classification, clarify the three files' roles. |
| 4. Give a reason for each file | Record the files to work on next and why. | Explain the purpose of checking or editing them. |
| 5. Make the notes field specific | List constraints, accident prevention, pending approvals, and easily broken behavior. | Make it easier to record precautions to check before starting. |
| 6. Explain what references are for | Identify the roles of `DECISIONS.md` and `backlog.md`. | Let the next reader know why to open each document. |
| 7. Explain how the template is used | Replace the working sections in the copy with the minimum information needed for the next restart. | Help people distinguish the distributed template from the live work record. |

### Decisions on scope and adoption

- Because 104 existing NEXT.md files and new copies referred to the shared rules, this change deliberately left `~/AGENTS.next.md` as it stood.
- Introduce the improvements gradually for new files and when existing files next need an update. No bulk migration was planned.
- Add short clarifications to the template that are consistent with the shared rules.
- Treat the suggested count as a default. The qualification for multiple topics prevents a numerical limit from excluding necessary information.
- Explain how the copy becomes the actual work record. A bare statement that “this is a template” could obscure that use.
- At the time, `git diff --check -- NEXT.md` reported no problems.
- For the time being, use `resume` to resume work on this directory itself, keeping `NEXT.md`, `DECISIONS.md`, and `backlog.md` as templates.

## Inspect the history

Run these commands in the authoritative repository's `work-templates` directory:

```sh
git log --format='%h %ad %s' --date=short -- NEXT.md
git log -p -- NEXT.md
git show 2af019b -- NEXT.md
```

This document explains how the template evolved. For current operations, follow the instructions in `~/AGENTS.next.md`, referenced at the beginning of NEXT.md.

## December 7, 2026: Identify the target host in device-specific records

The Current State section now instructs users to include the host name verified on the actual device for host-specific operations and measurements. This helps someone resuming work on another host identify where the results were obtained.

## December 9, 2026 — Check next actions and waiting tasks at each update

The opening now shows where work stands and what to do next. For a waiting task, the record says what must happen before it can resume. When a version, schedule, or completion status changes, the same update corrects outdated instructions under Next Actions and Incomplete Items. If the details of completed work can be traced elsewhere, the record keeps the conclusion and a reference. The existing “Protecting Information” rules apply to material from other projects and lengthy repetition.
