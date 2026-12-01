# Applying the Review and Rework Procedure to Existing Cases

This document records a desk review that applied the decision criteria in the [Review and Rework Procedure](../app-generation-workflow/review_and_rework.en.md)
 to existing materials for the split-bill demo and Whiteboard.
The review consisted of cross-checking documents, specifications, test code, and past verification records. It did not involve
rebuilding or retesting the existing apps, operating their UIs, changing specifications, or approving any decisions.

The decision in each case identifies what to verify next and which stage to return to under the new procedure.
Past verification successes serve as evidence for the recorded version and scope only. They do not establish that the current code passes.
The paths under `app-generation-workflow-demo2/` identify files from the original review workspace. The split-bill demo used in that review is outside this distribution. The observations needed to follow each decision are included here
so this document can be distributed on its own. Line numbers reflect the locations at the time of writing. If the source materials change, cross-check the headings and relevant items as well.

## Summary of Results

| Case | Main stages | Clarifications needed in the criteria |
| --- | --- | --- |
| C01 The requirements and notes disagree on what is still open | G01, G02, G03 | Trace the decision and where it was reflected. A newer document alone does not establish approval. |
| C02 Reference image location and downstream documents | G01, G02, G05, G11, G13 | Verify the base directory for the reference path, whether the image can be viewed, and whether the reference carries through to downstream documents. |
| C03 Test expectations and rounding | G03, G08, G09 | Derive expected values independently from the specification and distinguish errors in test expectations from implementation errors. |
| C04 Automated tests passed and UI verification is pending | G09, G10, G14 | Keep unperformed required checks pending and make a separate determination for each stage and operational scope. |
| C05 Differences in regenerated code | G06, G09, G10, G11 | Classify differences by specification, contract, constraint, or form. The size of the diff alone is insufficient. |
| C06 Data-saving risk and an unapproved fix | G01, G02, G05, G10 | Distinguish discovery of the issue from approval of the scope of the fix, and define when dependent work can resume. |

## C01 Open Issues in the Requirements Are Settled in the Notes

### Observations and Evidence

- In the split-bill demo's `app-generation-workflow-demo2/split-bill-demo/requirement.txt`,
  “Open Issues” (lines 175–179) still lists the official reference image location, whether participants may share a name,
  and the maximum number of participants.
- In `app-generation-workflow-demo2/split-bill-demo/source_memo.md` for the same app,
  “Reference Image” (lines 45–49) designates the existing image as the official reference. “Input Rules” (lines 75–82)
  sets a maximum of 20 participants, allows duplicate names, and treats each row as a separate participant.
- These 2 documents alone do not establish which decisions a person approved or when.
  There is also no evidence that AI made the decisions in the notes without authorization.

### Applying the Procedure

- **Stages:** G01 Requirements, G02 Pre-specification notes, G03 Three-document set.
- **Starting inputs:** Requirements, notes, the scope of the current change, and the corresponding conversations or approval records. If the records are inaccessible,
  mark approval as unverified.
- **Verification method:** For each of the 3 items, match the open issue in the requirements to the decision in the notes, who approved it, why, and where it was recorded.
  A more recent update timestamp for the notes is insufficient evidence of approval.
- **Decision and return point:** If a later approval record exists, confirm that the notes reflect the decision.
  If the requirements are retained as a historical record, keep that record and make it possible to trace how it relates to the decision currently in force.
  If no supporting evidence is found, return to G01/G02 and ask a person to confirm whether to adopt the decision.
- **Conditions for repeating the review:** Once the basis for approval and the current source of truth are clear and G02 has reconciled the open issues, out-of-scope items, and decisions,
  recheck duplicate names, the 20-person limit, and the image reference in G03.
- **Stop conditions:** While approval remains unverified, pause specification finalization and implementation that depend on these items.
  Removing an unsupported item from “Open Issues” is insufficient to pass the review.

### What Remained Unclear and How the Procedure Was Refined

The criterion “there are no open issues” was insufficient to determine whether the older entry or the later decision was in force.
The starting conditions now identify the source of truth and its version. The verification method now traces approval records and where decisions were reflected,
 and the stop conditions now cover cases where the basis for approval cannot be verified. The procedure does not require automatically overwriting the requirements.

## C02 The Reference Image Path and Its Use in Downstream Documents

### Observations and Evidence

- In `app-generation-workflow-demo2/split-bill-demo/requirement.txt`,
  “Reference Image” (lines 35–38) distinguishes the specified path `split-bill-demo/ui-mockups/split-bill-ui-proposal-3-participants.png`
  from the existing path `ui-mockups/split-bill-ui-proposal-3-participants.png`. Line 177 leaves the location open.
- Lines 45–49 of `app-generation-workflow-demo2/split-bill-demo/source_memo.md`
  designate the existing path as the official reference and specify that the image should stay there.
- Lines 141 and 216 of `app-generation-workflow-demo2/split-bill-demo/implementation_design_contract.md`
  and lines 35–39 of `app-generation-workflow-demo2/split-bill-demo/app_design.md`
  carry forward the image path, the main screen elements, their layout, and the information displayed.

### Applying the Procedure

- **Stages:** G01 Requirements, G02 Pre-specification notes, G05 Implementation prompt, G11 Implementation design contract, G13 Application design document review.
- **Starting inputs:** The officially adopted image, the base directory for its path, the relevant section of the UI specification, and downstream documents.
- **Verification method:** Verify which working directory the path is resolved from and whether the references point to the same asset.
  If verification depends on the image, open it and list the main screen elements and the items to check.
  Trace layout requirements that cannot be verified from code alone through the implementation design contract, the application design document, and the manual checks.
- **Decision and return point:** If the official asset is still undecided, return to G01/G02. If the source of truth identifies it clearly but the prompt or application design document omits the reference,
  return to the stage that generated the document with the omission. Keep the reference image in its existing location unless a move is approved.
- **Conditions for repeating the review:** Once the official reference and base directory are confirmed and each document can reference the same asset,
  cross-check the relevant documents and manual checks again.
- **Stop conditions:** If a required image cannot be viewed, stop the visual check that depends on it and record it as not performed.
  The presence of a path string alone is insufficient to pass a visual check.

### What Remained Unclear and How the Procedure Was Refined

The criterion “the reference documents exist” did not account for relative path resolution or external assets.
The list of sources of truth now includes assets and their base directories. G05, G11, and G13 now also check the basis for specification requirements that are not visible in the code.
This desk review verified that the references could be traced through the documents. A passing visual comparison would require comparing the image with the running UI.

## C03 The Rounded Split-Bill Total Can Exceed the Original Amount

### Observations and Evidence

- “Representative Example and Expected Results” (lines 195–209) in `app-generation-workflow-demo2/split-bill-demo/source_memo.md`
  lists a total of 18,400 yen, weights of 1.0 for standard, 1.2 for a higher share, and 0.8 for a lower share,
  individual shares of 6,200 yen, 7,400 yen, and 5,000 yen, and an unallocated amount of 3,400 yen.
- “Processing Rules” (lines 135–149) in `app-generation-workflow-demo2/split-bill-demo/specs/03_business_spec.md`
  specifies rounding each person's share up to a multiple of 100 yen and returning the rounded amounts even if their total
  exceeds the original amount. “Representative Example and Expected Results” (lines 170–180) lists a total of 18,600 yen.
- `referenceCalculation` (lines 34–56) in `app-generation-workflow-demo2/split-bill-demo/tests/tst_splitbillcalculator.cpp`
  checks those expected values.

### Applying the Procedure

- **Stages:** G03 Three-document set, G08 Test creation, G09 Automated and manual verification.
- **Starting inputs:** Approved calculation rules, representative inputs, boundary values, and the version under test.
- **Verification method:** Derive the expected values from the formulas in the specification, independently of the code.
  Rounding `18,400 × 1.0 / 3.0`, `18,400 × 1.2 / 3.0`, and `18,400 × 0.8 / 3.0` individually
  up to multiples of 100 yen yields 6,200, 7,400, and 5,000, for a total of 18,600.
  The unallocated amount is 3,400, calculated by subtracting the 15,000 already paid from 18,400. The sum of the individual shares does not enter this calculation.
- **Decision and return point:** Under this specification, a total of individual shares that differs from 18,400 is allowed.
  If the specification is clear and only the test differs, return to G08. If the test matches the specification and only the implementation differs, return to G06.
  To change the rounding rule itself, return to G01/G02 for a person to decide whether to adopt the change.
- **Conditions for rerunning the checks:** Confirm that the expected values follow from the governing specification, then rerun the normal and boundary cases for the changed logic.
  If the test changes, review the reason for the change and verify again that the expected values were derived independently of the code.
- **Stop conditions:** If conflicting rules prevent you from deriving a unique expected value, withhold a passing test verdict.
  Copying the current code’s output into the expected values cannot establish a pass.

### What Remained Unclear and How the Procedure Was Refined

The rule “fix the code when a test fails” did not account for errors in the test or ambiguity in the specification.
The procedure now calls for independently verifying the basis for the expected values before deciding which stage to return to.
This review compared the documented rules with the test expectations. Current test execution results were outside its scope.

## C04 Passing Automated Tests Leaves UI Verification and Distribution Approval Pending

### Observations and Evidence

- “Verification Status” (lines 42–47) in the demo’s `app-generation-workflow-demo2/NEXT.md`
  records successful configure, build, and ctest runs and a passing result for 1 test target.
- “Outstanding Work” (lines 65–66) in the same file lists recording the manual UI verification results and finalizing the distribution format, target OS, Qt runtime environment,
  and launch instructions.
- “Manual UI Verification” (lines 105–122) in `app-generation-workflow-demo2/split-bill-demo/post_generation_workflow.md`
  lists checks such as the initial 3 rows, `-` before calculation, the 20-person limit, and retention of the previous result after an input error.
- Lines 238–240 of `app-generation-workflow-demo2/split-bill-demo/implementation_design_contract.md`
  specify that passing automated tests alone is insufficient to establish production readiness.

### Applying the Procedure

- **Stages:** G09 Automated and manual verification, G10 Implementation review, G14 Operation and handoff.
- **Starting inputs:** A runnable build, the target environment, the UI specification, the manual checks, and the scope of the intended use.
- **Verification method:** Check what the automated tests covered and how many ran, then separately verify the evidence for manual UI checks.
  The passing result for 1 target is historical evidence limited to that target’s scope.
  For each manual check, record the action, the expected and actual results, the version and environment, and who performed it.
- **Decision and return point:** The materials reviewed do not establish that the UI was verified. Return unperformed checks or checks with insufficient evidence to G09.
  They require verification work and leave the specification unchanged. If verification reveals a discrepancy with the UI specification, determine whether the specification is incomplete or the implementation departs from it.
- **Conditions for rerunning the checks:** Prepare the environment and runnable build, then perform and record the outstanding checks. If the code has changed,
  rerun the affected automated tests to obtain results for the current code.
- **Stop conditions:** A stage that requires a manual UI check can pass only after that check is performed and passes.
  At G14, hold distribution to users until the distribution conditions and UI results are settled. A past statement allowing limited use as a local demo
  establishes only that permission. UI verification and production distribution approval require their own evidence.

### What Remained Unclear and How the Procedure Was Refined

The rule “proceed when the tests pass” did not account for the UI’s appearance, how it responds to user actions, or the conditions for distribution.
The procedure now distinguishes required automated checks from required manual checks and records each item as passed, failed, or not performed.
It also records permission for limited use, passage of the development stage, and approval for distribution to users as separate decisions.

## C05 Regenerated Code Differs Substantially Even Though the Tests Pass

### Observations and Evidence

- “Current State” (lines 15–18) in Whiteboard’s [regeneration alignment plan (Japanese)](../../../tools/whiteboard/whiteboard-app/regeneration_alignment_plan.md)
  records a comparison in which the existing tests passed and regeneration produced substantial differences in
  `src/`, `include/`, and `CMakeLists.txt`.
- “Classifying Differences and Routing Them Back” (lines 209–218) in the same file defines 4 categories: functional specification, implementation design contract, implementation constraints, and form.
- Lines 24–25 and 111–114 of the same file specify that recurring omissions should be addressed in the workflow templates or prompts,
  where the correction can apply across apps, instead of repeatedly adding them to individual apps’ notes.

### Applying the Procedure

- **Applicable stages:** G06 Code Generation, G09 Verification Run, G10 Implementation Results Review, G11 Implementation Design Contract.
- **Starting inputs:** The baseline version, inputs used for generation, public APIs, storage formats, and state transitions to preserve, implementation constraints,
  existing tests, and any additional manual checks needed. In this case study, `implementation_design.md` is the case-specific filename for the implementation design contract.
- **Verification method:** Review test results alongside the diff to distinguish changes in user-visible behavior, public boundaries, storage compatibility, and environment-dependent processing
  from equivalent ways of expressing the implementation. The number of changed lines alone does not determine whether the result passes.
- **Decision and return path:** If a functional specification is missing, return to G02 and proceed to G03. If the conditions for preserving the structure are incomplete, have a person decide which conditions to adopt, then return to G04 and G05.
  If an OS or Qt workaround was lost, return to the implementation constraints in G04. If the source of truth is sufficient and the code deviates from it, return to G06.
  Differences in implementation expression that preserve both behavior and the contract require no correction if the reason for accepting them can be recorded.
  A draft revision to the existing contract may be considered earlier. Finalize the revised contract in G11 only after it passes G10 again.
- **Rerun conditions:** Record each identified gap in the appropriate document and trace its impact through to the G05 inputs.
  Then repeat generation, builds, tests, and diff review at the necessary scope.
- **Stop conditions:** Passing tests alone is insufficient to accept regenerated code. If a difference cannot be classified, a required check has yet to be performed,
  or the acceptance criteria are still undecided, suspend the acceptance decision for that difference.
  Do not keep regenerating the same discrepancy with unchanged inputs and verification methods.

### Unresolved decisions and refinements to the procedure

Lines 202–207 of the existing plan suggest that a large diff alongside passing tests may indicate gaps in the contract or test coverage.
Those observations alone do not establish the cause. The diff could reflect equivalent implementation choices, or the generated code could have deviated from an adequate contract.
The revised procedure determines where to return by checking the implementation and verification evidence against the source of truth, regardless of diff size.
If the same kind of omission recurs, fix the individual instances and then flag the recurring omission for improvement to the shared procedure.

## C06 Save risks found during review and unapproved scope of changes

### Observations and evidence

- The “Issues” section of Whiteboard’s [backlog record (Japanese)](../../../tools/whiteboard/backlog.md) (lines 18–21)
  records two findings from the review. The normal save path does not check whether the write succeeded, and an existing code path can overwrite the original save file
  with the initial state after a failed restore. The entry states that the fix is pending and the scope of the fix requires approval.
- The “Deferred Items” section of the same file (lines 25–29) puts the page-limit change on hold and states that
  the code, formal specifications, and distributable artifacts are to remain unchanged until the open issues are resolved and implementation instructions are issued.
- Lines 6–7 of [draft page-limit prompt (Japanese)](../../../tools/whiteboard/whiteboard-app/prompts/page_limit_change_prompt_draft.md)
  distinguish approval to prepare a draft from adoption of the specification change. D09 (line 92 and lines 198–204) offers three options for save protection:
  include it in the same change, handle it as a separate change, or leave it out of scope for this change. Line 231 explicitly states that a partial answer alone
  does not satisfy the conditions for starting implementation.

### Applying the procedure

- **Applicable stages:** G01 Requirements, G02 Pre-Specification Notes, G05 Implementation Prompt, G10 Implementation Results Review.
- **Starting inputs:** The scope of the current request, the current save specification, the observed risks, open issue D09, and the record of decisions on what to adopt.
- **Verification method:** Check separately which risks already existed, how the current change affects them, and what scope has been approved.
  Check whether expected outcomes are defined for save failure notifications, preservation of the original file, whether editing is allowed while operations are suspended, and the conditions for resuming operations.
- **Decision and return path:** Return to G01/G02 and ask a person to decide how to handle the existing risks.
  Review findings and recommendations do not authorize implementation. If the change affects behavior that the existing specification treated as out of scope,
  update the specifications, constraints, and prompt to reflect the approved scope.
- **Rerun conditions:** Resume the affected implementation stage once the scope and the expected outcomes for related failures have been approved,
  and the review of the affected requirements, pre-specification notes, three-document set, and prompt is complete.
- **Stop conditions:** Suspend any implementation that depends on D09 or related items while they remain open.
  The merits of save protection alone do not justify implementing it ahead of approval. Even if a person leaves it out of scope,
  recheck the starting conditions if the current change conflicts with the decision to leave the risk in place, for example by introducing additional cases in which restoration is rejected.

### Unresolved decisions and refinements to the procedure

A rule to fix any issue found was insufficient for handling existing defects outside the current scope or proposals awaiting approval.
The procedure now includes a finding category for items that require a person to decide whether to adopt the proposed change. It also requires recording which work must stop, what answers are needed, and which documents
must be reviewed again after work resumes. Applying the procedure in this case does not establish that the D09 proposal was adopted or that save protection was implemented.

## Additional notes on handling environmental factors

Lines 74–90 of the split-bill demo’s `app-generation-workflow-demo2/split-bill-demo/post_generation_workflow.md`
provide instructions for running commands with an environment variable to account for a possible Qt License Service lock.
Lines 44–47 of the demo’s `app-generation-workflow-demo2/NEXT.md` record previous successful configure, build, and ctest runs with that variable set.
The materials reviewed contain no raw logs from an actual lock, so the incident cannot be confirmed as an observed build failure.

When applying the G07 conditions, first check the failure log, the command, the working directory, and the location where Qt was found.
If the command has not run because the environment lacks a prerequisite, record why it has not run and what must be in place before it can run. Do not work around the issue by changing the specifications or disabling tests.
Do not copy a case-specific environment variable as a general recommendation or an unconditional remedy.

## Additional checks of decision paths and stop conditions

In addition to reviewing the six existing case studies, we traced the following boundary conditions through the procedure. All were walkthroughs on paper, with no execution results.

| Input state | Decision and path to resume | Revised condition |
| --- | --- | --- |
| The same finding recurs after a fix, and there is no basis for deciding what to change next | Stop iterating and refer the finding, attempted fixes, and pending decision to a person. Resume once a new approach to the fix has been decided | Sections 3.1 and 3.2 of the shared procedure stop iteration when there is no basis for another change |
| Tests and build definitions were added for the first time in G08 | Reconfigure and build in G07, then verify the discovered tests and build artifacts before running G09. The build from before those additions is insufficient to start G09 | G08 and G09 explicitly document the initial rebuild path |
| Existing code is incorporated without the original requirements text | In R01, distinguish observed behavior from decisions about what to adopt. Use both as inputs to G01 to confirm scope, then proceed to G02 and G03 | Connect the starting conditions for R01 and G01 |
| The pre-specification notes were split, but the prompt still refers to the former source of truth | Hold the R02 transition, correct the references and migrated content, then recheck G02, G03, and G05 | Verify in R02 and G05 that there is a single source of truth and that references now point to it |
| The application design document omits a reference image path, while the original specification, contract, and code are unchanged | Return to G12 to correct the document, then recheck G13. Record the version that retains the execution results and the basis for concluding that the omission did not affect them | Tailor the scope of rechecks to document corrections and implementation changes so a rebuild is only required where applicable |

The walkthrough also revealed a circular dependency in C05. Returning directly to G11 to address missing preservation conditions would prevent contract finalization from starting because G10 had yet to pass.
The revised procedure sends adoption of preservation conditions and updates to the instructions back to G04 and G05. Drafting the contract revision can happen before G10 passes again, and finalization follows that successful review.
