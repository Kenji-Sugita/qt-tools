# Workflow Stage Review Record

If an existing review report or work record already captures the same information, there is no need to create a new file.
Use this template in the target application's directory and keep the results out of the workflow template itself.

## Scope and Entry Criteria

- Stage: `<G01–G14, R01, R02, or the name of the stage under review>`
- Scope and objective for this review:
- Source of truth and reference directory:
- Versions of inputs and deliverables: `<commit and uncommitted changes, or a record that identifies what was reviewed>`
- Results of checking the entry criteria:
- Verification method and basis for the expected results:

## Verification Results

| Item checked and supporting specification reference | What was run or compared, with evidence | Result and reason for any unverified item |
| --- | --- | --- |
| `<specification ID or chapter and item>` | `<inputs, actions, commands, logs, images, etc.>` | `<match, mismatch, not checked, or out of scope, with rationale>` |

## Findings and Human Decisions

- Finding ID and where it occurred:
- Supporting evidence and difference between expected and actual results:
- Scope of impact and stages to put on hold:
- Stage to return to and source of truth to correct first:
- Basis for verification if upstream work remains unchanged:
- Questions for a human reviewer and decisions adopted:
- Status: `<passed, pending correction, pending human decision, unable to verify, or stopped>`
- Decisions, inputs, and environment needed to resume:

## Corrections and Reverification

- Related finding ID:
- Corrected deliverables, inputs, and environment, with versions:
- Scope of the rerun and expected changes:
- Downstream stages returned to pending reverification:
- Items excluded from the rerun and basis for retaining their prior results:
- Reverification evidence and outcome:
- Reason for ending the review cycle and remaining work:
- Recurring problems and proposed improvements for workflow maintenance:

## Overall Stage Outcome

- Outcome and scope: `<record the scope and versions that passed, even if there were zero findings>`
- Open issues and downstream stages to put on hold:
- Human decision, reviewer, and review date:
- Next stage or conditions for resuming:
