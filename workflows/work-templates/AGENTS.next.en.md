# Shared Rules for Work Management Files

## Scope

Apply these rules when reading or updating `NEXT.md`, `DECISIONS.md`, or `backlog.md`.
However, "Reminders at Work Milestones" also applies when the user has not requested reading or updating the work management files.

- When asked to read `NEXT.md`, also read `DECISIONS.md` and `backlog.md` to understand the work state from all three files. Do not change files when the request is only to read them.
- When asked to update `NEXT.md`, also read `DECISIONS.md` and `backlog.md`, and update all three as needed to reflect the current work state. Complete the checks, classification, updates, validation, and reporting below.
- The user does not need to list `DECISIONS.md` and `backlog.md` in the request.

## Handoffs Across Hosts

- For host-specific states and operations, such as disk capacity, device settings, or local validation results, verify the host name on the actual target host using a command such as `hostname` and include it in the relevant heading or entry. You may omit the host name for work common to all hosts.
- When resuming host-specific operations, match the host recorded in the notes to the host on which you will act. Treat completion records and measurements from another host as results for that host only. If older records do not identify the target, mark it as "Target host unconfirmed" and verify it before proceeding.
- For backup records, include the storage location, the host whose data was verified, and when it was verified. Even if hosts share an external drive, the restore history of one host does not establish whether another host has a backup.

## Checks Before Updating

Before updating, review Git diffs, recent commits, all three work management files, and related documents.
Protect existing uncommitted changes and do not modify files unrelated to the request.

## Classifying Information

- Put the current state, next actions, and procedures and precautions needed to resume next time in `NEXT.md`.
- Put long-term remaining work, problems, and deferred items that will not be tackled immediately next time in `backlog.md`. Reference them from `NEXT.md` as needed.
- Put lasting specifications, adopted design decisions and their rationale, reasons for rejection, unresolved questions, decision criteria, and operating constraints in `DECISIONS.md`. Reference them from `NEXT.md` as needed.

As a guideline, retain dated work records in `NEXT.md` from the most recent five actual working days, or until the current work topic is completed.
An actual working day is a day on which work, decisions, validation, or commits took place in that repository.
Do not use session counts or calendar days alone to determine the cutoff.
This time guideline applies only to work history, not to still-valid specifications, design decisions, rejection rationale, or operating constraints.

## Protecting Information

Do not delete information solely because of its date, length, or age.
Before deleting completion history or validation logs, verify that the same information remains in `CHANGELOG.md`, `README.md`, or an identifiable Git commit.
Before deleting conclusions, rationale, or constraints that affect future decisions, preserve them in a tracked document.
If no destination exists, move the information to an appropriate document before deleting it.

If deleting entire sections, deleting multiple independent items, deleting design decisions or rejection rationale, or major restructuring is necessary, do not make the changes yet.
Present the targets, reasons, and destinations, and obtain the user's approval in advance.
Otherwise, additions, item moves, and corrections to reflect the current state are routine updates.

## Validation and Reporting After Updating

Reread the updated `NEXT.md` and check the following points.

- Can the reader tell from the opening where work stands and what to do next? If a task is waiting, say what must happen before it can resume.
- Do Next Actions and Incomplete Items reflect the versions, dates, or completion status that changed in this update? Correct any outdated instructions in the same update.
- If a tracked document or an identifiable Git commit contains the details of completed work, keep the conclusion needed to resume and a reference to the record. If you find material from another project or lengthy repetition, follow “Protecting Information” when organizing it.

Review the diff after updating and run `git diff --check` if possible.
Finally, report the changes and validation results separately for `NEXT.md`, `DECISIONS.md`, and `backlog.md`.

## Reminders at Work Milestones

When a phase of work is complete, if the current state, next actions, or important decisions have changed and those changes have not yet been reflected in the handoff files, include a brief reminder in the final report: "Recording this work in NEXT.md and related files will make it easier to resume next time."
Do not include the reminder if the files are already up to date or there are no changes to carry forward.
This rule itself does not instruct you to update files automatically.

Do not change these rules unless the user explicitly instructs you to do so.
