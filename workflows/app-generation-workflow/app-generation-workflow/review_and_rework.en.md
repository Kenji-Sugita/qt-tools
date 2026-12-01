# Review and Rework Decision Procedure

Use this procedure at each stage, from requirements through design and operational decisions, to determine when to start, verify, return to an earlier stage for rework, rerun, or stop.
This procedure supplements the [procedure for the three-document set](three_key_documents_workflow.en.md) by detailing its stages and belongs in the same directory.
AI organizes evidence and findings. People decide which specifications to adopt, make business decisions, determine what is out of scope, and accept risks.
If the request is for review only, return the decision and proposed corrections. Change the deliverables only after receiving a request to make the corrections.

## 1. Common Decision Procedure

### 1.1 What to Establish Before Starting

Before starting a stage, record the scope, the source of truth to use, the version under review, the verification method, and the expected results.
The version can be identified by a commit or by a record that identifies the uncommitted changes, files in scope, and items changed.
Use exactly one source of truth for the pre-specification notes, either `source_memo.md` or `five_source_memos/`.
Specify the base directory for relative paths and make sure reference images correspond to assets that actually exist.
If the source of truth, scope, or expected results are unclear, return to the stage where the missing information can be established.

Verify each stage in the following order.

1. Check the inputs and entry criteria.
2. AI compares the source materials with the deliverables and explains the evidence and impact for each finding.
3. A person decides how to resolve findings that require an adoption or business decision. When transferring already approved content or correcting its implementation, record the basis for the change.
4. If corrections are needed, send the work back for correction and verify the revised version.
5. Record the scope that met the pass criteria and any open issues that block the next stage.

### 1.2 Blocking Findings

In this procedure, a “major inconsistency” is a finding that blocks a stage because it meets at least one of the following criteria.
Assess severity independently of the number or length of the findings.

- The next stage would have to infer requirements, business rules, exclusions, or the outcomes of success or failure.
- Sources of truth conflict with one another, a deliverable conflicts with its source of truth, or observed results differ from expected results.
- The specification omits required content, includes provisional decisions whose adoption has yet to be confirmed, or adds work outside the agreed scope.
- Evidence, an environment, or execution results required for verification at this stage are missing, so the acceptance criteria cannot be evaluated.
- An important decision within the current scope remains open, such as a decision about data protection, permissions, external contracts, or compatibility.

Minor issues such as typos can be deferred if they have no effect on meaning, references, expected results, or downstream decisions. Record the reason for deferral and the planned correction.
If the impact cannot be explained, treat the finding as blocking and ask a person to review it.
Labeling something a “known difference” or “residual risk” does not resolve a specification violation or substitute for a required check.
To proceed with a narrower scope, have a person decide what is in scope, update the requirements, notes, and relevant specifications, and then reassess the revised scope.

Keep the existing 1-line format for open issues. Supplement each issue's record with the affected scope, the stage it blocks, the question, and the answer needed to resume.
Defer only items with a documented reason they do not affect the next stage and a clear stage by which a decision must be made.
Enter `- None` only after the adoption decisions have been made and reflected in the deliverables. Deleting open issues alone does not satisfy the pass criteria.

### 1.3 Decisions and Statuses

| Decision | Criteria and next action |
| --- | --- |
| Pass | Required checks for the scope are complete, there are no blocking findings, and required human decisions are recorded. Proceed to the next stage |
| Awaiting correction | The evidence and the stage to return to are known, and the correction is within the scope of the current request. Return to the applicable stage |
| Awaiting a human decision | A decision is needed on adoption, scope, priorities, or how to resolve conflicting requirements. Present the question and options, and pause work on the affected scope |
| Unable to verify | Required inputs, environment, permissions, or results are missing. Identify the checks that were not run and the conditions for resuming |
| Stopped | A person directed work to stop, or a predefined limit on scope, time, or another resource was reached. Save the current state and remaining work |

A pass applies to a specific stage, scope, and version. Completion of the entire application and approval for distribution are separate decisions.
Even if the environment is insufficient, you can compare the materials you can access. Reserve execution verification for checks that were actually run.
For checks deemed out of scope, record the reason and the decision approving that scope. Do not reclassify a check as out of scope just because it was not run.

## 2. Choosing Where to Return for Rework

Identify separately the file where the problem surfaced and the source of truth where the correction should begin.
First check the requirements and adoption decisions, then find where the discrepancy first arose across the notes, three-document set, implementation constraints, prompts, code, tests, and contract and design documents.

| Type of problem | What to check and where to return | Downstream updates |
| --- | --- | --- |
| Missing or conflicting requirements | Requirements and human adoption decisions | Settle the requirements, then reflect the decisions in the notes and downstream deliverables |
| Changes or new decisions about business meaning, display, operations, or exclusions | Pre-specification notes | Apply the changes in order to the three-document set, prompts, code, tests, and contract and design documents |
| Correct notes were carried over incorrectly into the three-document set | Check the relevant item in the notes and return to generation and review of the three-document set | Preserve the meaning of the notes and recheck alignment across the three documents and with downstream deliverables |
| Unresolved build compatibility or implementation approach, or outdated instructions | The implementation approach selected by a person, common implementation constraints, and implementation prompt | Align the constraints and prompt, then recheck the code and build |
| Upstream documents are correct, but the code does not follow them | Check the applicable specification and current implementation prompt, then return to code generation or correction | Keep the correct specification and identify the affected code and verification items for the correction |
| Test expectations differ from the specification | Check the rules and representative examples in the three-document set and return to test creation | Derive the expected values again from the specification. If the specification is ambiguous, return to the notes first |
| Build or runtime environment is incomplete | Build instructions, dependencies, and actual errors | Restore the parts of the environment confirmed to be causing the problem. Leave the code and specifications unchanged while the cause is unknown |
| Missing information in the contract or design documents | Compare the source specifications, code, assets, and verification results, then return to document generation | If the upstream materials are correct, revise only the affected document and review the related content again |

When regenerating an existing application, use the approved implementation design contract as the basis for deciding what must be preserved.
If additional structure needs to be preserved, reflect the conditions approved by a person in G04 and G05 before regenerating.
A draft contract revision can be reviewed earlier. Finalize its alignment with the revised implementation after G10 passes again.

Even when no upstream change is needed, record the part of the source of truth you checked and why it requires no change.
Make code corrections as rework under the current implementation prompt. If the prompt lacks necessary instructions, correct it first.
If the original requirements differ from notes adopted later, trace the adoption record. You can keep the original wording and link it to a record of what changed and when.
If you cannot find the adoption record, ask a person to confirm the decision. A document's later date alone does not establish its authority.

## 3. Rerunning and Stopping

### 3.1 Criteria for Starting a Rerun

Before rerunning a stage, record the findings to resolve, the inputs, deliverables, or environment that were corrected, the expected changes, and the scope of reverification.
Repeat generation, review, or testing with the same inputs and methods only when there is a reason to do so.
When retrying after a temporary external failure, establish the evidence that the problem has cleared or that the failure is temporary, and set limits on the number of retries and the time allowed.

After an upstream change, reset dependent downstream stages that passed to “Awaiting reverification.”
Keep earlier results as historical records. The new version requires its own evidence to pass.

| What changed | Minimum scope to reverify |
| --- | --- |
| Requirements or notes | Applicable specifications, alignment across the three documents, prompts, affected implementation, expected values and tests, and contract and design documents |
| Three-document set, implementation constraints, or prompts | Alignment with the notes, affected implementation, build, tests, implementation results review, and contract and design documents |
| Code or build configuration | Build, related automated tests and manual checks, implementation results review, and affected contract and design documents |
| Expected test values or manual checks | Comparison with the source specifications, execution of the revised checks, and the implementation results review decision |
| Contract or design text only | Comparison with the source materials, consistency within the document and across related documents, and review of the application design document |
| Runtime environment only | Checks that failed or were not run, and the implementation results review and operational decisions that depend on those checks |

When limiting the scope, list the changed items and what depends on them.
For unaffected items you do not rerun, record the version whose results you are retaining and why.
If you cannot determine the impact, reverify everything that depends on the affected deliverable.

### 3.2 Criteria for Stopping Iteration

- If a finding recurs after correction with the same root cause and you cannot justify a further change, stop regeneration and give the proposed approach to a person for review.
- If progress requires adopting a new requirement, changing what is out of scope, or making an important business decision, set the affected scope to Awaiting a human decision.
- If a required input or verification environment is unavailable, or a specified limit has been reached, use Unable to verify or Stopped, as applicable.
- If a person directs work to stop, stop and save the changed deliverables, open issues, and conditions for resuming.

In each case, record completion only when supported by evidence. Work on another scope can proceed if you can establish that it is independent.
For recurring problems, keep a record separate from the current correction that covers the cause, gaps in the procedure or template, and proposed improvements for next time.
Send workflow changes back to the workflow maintenance process. Leave the copied workflow unchanged while correcting the application.

## 4. Criteria by Stage

Every stage uses the decisions in Section 1, the rework destinations in Section 2, and the rerun and stop criteria in Section 3.
“Stop” blocks progression from the current stage to downstream stages. Investigation into the cause can continue.

### G01 Review Requirements and Establish Scope

- Entry criteria: The original requirements, purpose, and work in scope can be identified. For existing code with no original requirements, use the observations organized in R01 and the decisions adopted by a person as the requirements input.
- Verification method: Compare the 9 interview items, main states and operations, exceptions and boundary values, representative examples, exclusions, and open issues with the requirements. Distinguish AI recommendations from adopted requirements.
- Pass criteria: The decisions needed for the notes and the three-document set are in place. For items that can be deferred to a later stage, record why they do not affect intervening work and which stage they block.
- Rework criteria and destination: If the purpose, operations, or business rules conflict or are incomplete, return to the requirements and human adoption decisions.
- Rerun criteria: The person's answers or adoption decisions are reflected in the requirements and decision records, and dependent items can be checked again.
- Stop criteria: If adoption of a requirement is unconfirmed or the next stage would need to make assumptions, set the status to Awaiting a human decision.

### G02 Create and Review the Pre-Specification Notes

- Entry criteria: G01 has passed, the application directory is identified, and either a single file or a set of split files has been selected as the source of truth.
- Verification method: Check how each requirement maps to the notes, and verify exclusions, open issues, representative examples, expected results, and referenced assets. Check whether anything is stated as settled before its adoption has been confirmed.
- Pass criteria: Requirements and adoption decisions are traceable, no open issues or contradictions block generation of the three-document set, and a person has reviewed the content.
- Rework criteria and destination: Return to G01 for missing requirements and to the authoritative notes for omissions. Check differences from the original wording against the adoption records.
- Rerun criteria: The notes reflect the changes and decisions, and the mappings, open issues, and related representative examples can be checked again.
- Stop criteria: Stop if the source of truth cannot be selected or adoption of an important rule or referenced asset cannot be decided.

### G03 Generate and Review the Three-Document Set

- Entry criteria: The authoritative notes have passed G02, and the review stage has been selected.
- Verification method: Compare the objectives and success criteria in the use-case specification, the inputs, displays, and operations in the UI specification, and the validation, calculations, and persistence in the business-layer specification against the notes and across all three documents. Derive the expected results for normal cases, error cases, and boundary values.
- Pass criteria: The three documents agree, including on exclusions and deferred items, the implementation approach can be determined, and a person has confirmed the documents as the specifications.
- Rework criteria and destination: Return to G02 for missing or changed decisions. For omissions in transferring content, check the supporting notes and return to G03.
- Rerun criteria: The affected sections, related content across the three documents, and expected results have been revised, and the cross-document review can be repeated.
- Stop criteria: Stop if the expected results differ for the same input or if an open issue affects implementation.

### G04 Implementation Approach and Common Implementation Constraints

- Entry criteria: G03 has passed, and the target environment and existing project constraints are available for review.
- Verification method: Check the language, framework, build and test methods, dependencies, persistence method, and areas where changes are prohibited. Distinguish the business decision about whether data must be saved from the technical decision about how to save it.
- Pass criteria: A person has selected the required implementation approach, and any common constraints and where to find them are known.
- Rework criteria and destination: Return to G04 for unresolved technical choices and to G02 for decisions that change user-facing behavior or whether data must be saved.
- Rerun criteria: The adopted approach and constraints are documented, and the corresponding verification methods are available.
- Stop criteria: Stop if unresolved compatibility, dependencies, or limits on permissible changes prevent a concrete implementation prompt from being written.

### G05 Create and Review the Implementation Prompt

- Entry criteria: G03 and G04 have passed, and the source of truth, target directory, and implementation scope have been established.
- Verification method: Verify that referenced materials exist, check their versions, and check alignment among the notes, three-document set, and constraints. Check required fields, build instructions, testability, exclusions, and open issues.
- Pass criteria: All template fields are filled in, references are current, the prompt can direct the current implementation, and a person has confirmed the approach and scope.
- Rework criteria and destination: Return to G02 for specification decisions, G03 for omissions in the three-document set, G04 for technical choices, or G05 if the only issue is an omission in transferring instructions to the prompt.
- Rerun criteria: The references and instructions are updated, and their alignment with the affected specifications and constraints can be checked again.
- Stop criteria: Stop if a required file is missing, the target is unclear, a field is incomplete, or an open issue affects implementation.

### G06 Generate Code and Check Its Structure

- Entry criteria: G05 has passed, and the target directory, permitted changes, and files to protect can be identified.
- Verification method: Review the generated diff, check for required files, examine the boundary between the UI and business logic, look for additions outside the specifications, and assess effects on existing APIs, storage formats, and dependencies.
- Pass criteria: Code generation for the instructed scope is complete, the structure and changes can be explained, and the result can be verified in G07.
- Rework criteria and destination: Return to G05 for incomplete instructions, G02 for gaps in the specifications, and G06 under the current prompt for clear omissions in the implementation.
- Rerun criteria: Instructions can specify what to correct and which specifications and files to preserve, and there is a basis for changing the previous result.
- Stop criteria: Stop if protected items were changed, unapproved features were added, or the meaning of changes in the generated output cannot be determined.

### G07 Build

- Entry criteria: The code from G06, build instructions, toolchain, and required dependencies are available.
- Verification method: Configure and build in the target directory. Record the commands, environment, exit results, and where any errors occurred.
- Pass criteria: Configuration and build succeed for the target version in the target environment, and the build artifacts can be identified.
- Rework criteria and destination: Use the error evidence to determine where to return. For missing environment prerequisites, revisit the environment and instructions. For omitted constraints, return to G04 and G05. For code defects, return to G06.
- Rerun criteria: After restoring the environment or correcting the instructions or code, the same acceptance build can be run, including any required reconfiguration.
- Stop criteria: Set the status to Unable to verify if required tools are missing, dependencies cannot be obtained, or the cause is unknown. Keep the functional requirements in force when fixing a build failure.

### G08 Create Automated Tests and Manual Checks

- Entry criteria: G07 has passed, and the reviewed specifications, prompt, and code are available.
- Verification method: Use specification IDs or items to derive inputs, initial states, operations, expected results, and normal, error, and boundary cases. Calculate expected values from the formulas and rules in the specifications and verify them independently of the code's output.
- Pass criteria: The scope, steps, and expected results for the required automated tests and manual checks are in place, and a person has confirmed that the expected values are valid. If test code or build settings are added or changed, return to G07 to reconfigure and rebuild before proceeding to G09.
- Rework criteria and destination: Return to G02 and G03 for unresolved expected results, G05 and G06 for a structure that is difficult to test, and G08 for errors introduced when transferring specification content into tests.
- Rerun criteria: The underlying rules or test items have been corrected, and the expected values and boundary values can be checked again.
- Stop criteria: Stop if the expected values can only be explained by reference to the code or if the required checks cannot be listed.

### G09 Run Automated Tests and Manual Checks

- Entry criteria: The items that passed G08, the deliverables that passed G07 after tests were added or changed, and the list of detected tests are available. The execution environment and reference assets are accessible.
- Verification method: Run the tests and record how many ran, what they covered, and any deviations from the expected results. For each manual check, record the actions and inputs as well as the resulting display and state.
- Pass criteria: The required automated tests and manual checks for the scope have succeeded. For anything out of scope, record the reason and the human decision.
- Rework triggers and destinations: Return errors in test definitions to G08, implementations that violate the specifications to G06, unresolved questions about intended behavior to G02, and environment deficiencies to verification environment setup.
- Rerun criteria: After the fixes, verify the G07 build and ensure that the failed checks and affected regression checks can be run.
- Stop criteria: Block the affected scope from passing if a check fails or was not run, tests are not detected, or the UI cannot be verified. Do not use passing automated tests as a substitute for UI verification or distribution approval.

### G10 Review implementation results and verify updates to the specifications

- Entry criteria: Results from G06–G09 are available. A partial review can begin to classify causes even if some checks failed or verification was not possible.
- Verification method: Trace the source of truth through to the code and tests. List additions outside the specifications, provisional decisions, reference assets, and unverified items. Assign each finding a rework destination from Section 2.
- Pass criteria: G07–G09 have passed, and a human has confirmed that there are no major inconsistencies, changes missing from the specifications, or unresolved provisional decisions.
- Rework triggers and destinations: Return to the earliest stage that caused the issue. Carry accepted changes from the notes into the relevant deliverables.
- Rerun criteria: The fixes and required rechecks for G07–G09 are complete, and each finding can be reviewed again against the deliverables updated to address it.
- Stop criteria: Block progression to G11 if only a partial review has been completed, required checks are incomplete, or decisions about whether to adopt changes are pending.

### G11 Create and verify the implementation design contract

- Entry criteria: Creating a new contract or finalizing a contract requires specifications, code, and verification results from the same revision that passed G10. Before G10 passes, work may begin on reviewing the conditions to preserve under the existing contract or drafting revisions. Finalization requires a G10 pass.
- Verification method: Check how specification items correspond to implementation locations, public APIs, structure, tests, reference images, manual checks, and remaining risks.
- Pass criteria: A human has confirmed that the contract can be traced to the implementation and that unverified items and known discrepancies are clearly distinguished from finalized specifications.
- Rework triggers and destinations: Return omissions confined to the contract to G11. For discrepancies with upstream work, return through G10 to the stage that caused the issue.
- Rerun criteria: The source materials have been checked and the contract corrected, or the upstream stages have passed again and the contract can be updated.
- Stop criteria: Keep the contract open if doing otherwise would codify a specification violation in the current code or if a major inconsistency is found.

### G12 Create the application design document

- Entry criteria: G11 has passed, and the three-document set, contract, and code from the same revision are accessible.
- Verification method: Map the structure, responsibilities, main processing flows, errors, assets, tests, and build and operating procedures to the source materials.
- Pass criteria: A draft can be traced to the referenced specifications and code, and it distinguishes unverified items from known discrepancies so both can be cross-checked at G13.
- Rework triggers and destinations: Return omissions in the document to G12, gaps in the contract to G11, and inconsistencies between the specifications and implementation to G10.
- Rerun criteria: The affected design sections can be updated from the corrected source materials.
- Stop criteria: If the specifications, contract, and code conflict, return the conflict as a finding and leave it unresolved in the draft.

### G13 Review the application design document and verify final consistency

- Entry criteria: The G12 draft and the revisions and verification results used through G11 are available.
- Verification method: Check that the specifications, contract, implementation, and application design document align, and look for contradictions within the document. Check whether any asset paths, known discrepancies, or untested items have been omitted.
- Pass criteria: A human has reviewed and verified the design, and there are no major inconsistencies.
- Rework triggers and destinations: Return errors confined to the documents to G11 or G12, implementation discrepancies to G10, and changes to specification decisions to G02.
- Rerun criteria: After document corrections, review the affected sections again. If the code or specifications change, rerun verification from the affected stage and pass G10 and subsequent gates again.
- Stop criteria: Do not finalize if there is a specification mismatch, an unapproved addition, or a recorded pass based on outdated results.

### G14 Decide the operating stage and hand off

- Entry criteria: The applicable scope has passed through G13, and the README and required operating information are available for review.
- Verification method: Check that the target environments, build, test, and startup procedures, verified scope, distribution conditions, and remaining risks support the operating stage to be authorized.
- Pass criteria: A human has decided which operating stage to authorize and saved the rationale and outstanding work in the README and resumption notes.
- Rework triggers and destinations: Correct missing procedures in the README, return insufficient verification to G07–G09, and return conflicts between the specifications and design to the stage that caused them.
- Rerun criteria: The missing conditions can be established and verified, and the operating stage can be reassessed.
- Stop criteria: Block distribution to users if the distribution format, target environments, dependencies and licenses, startup procedures, or required manual checks have yet to be finalized. Save the work in progress when work ends, even if this gate has yet to pass.

## 5. Workflow branches

### R01 Reverse-engineer specifications from existing code

- Entry criteria: The target code and revision, whatever execution results are available, and the existing documentation are available.
- Verification method: Distinguish observed use cases, UI behavior, and business logic from inferences and suspected bugs. After the AI review, a human verifies the observations. For the reverse-engineering review notes, the AI also reviews first, and a human then decides what to adopt.
- Pass criteria: The behaviors to adopt, behaviors to fix, items out of scope, and open issues are clearly distinguished. If the original requirements are unavailable, use the observations and adoption decisions as requirements input at G01 to confirm the scope. The formal specifications can then be created and reviewed at G02 and G03.
- Rework triggers and destinations: Return oversights to observation and reverse engineering. Refer decisions about what should be specified back to a human.
- Rerun criteria: Additional execution evidence or adoption decisions have been recorded, and boundary values and representative examples can be checked again.
- Stop criteria: Stop if current behavior cannot be distinguished from the adopted specifications or if proceeding would require making definitive claims about unobserved behavior.

### R02 Split the notes and switch the source of truth

- Entry criteria: The material to be split, the current source of truth, and the human decision about the split can be identified. If the notes will be split from the outset, use the G01 requirements.
- Verification method: Map each item, term, shared rule, representative example, out-of-scope item, and open issue from before the migration to its counterpart after the migration, and verify that references have been redirected.
- Pass criteria: The migration preserves every item and its meaning, and G02 and G03 can be verified using `five_source_memos/` as the sole source of truth.
- Rework triggers and destinations: Return migration omissions to the note-splitting step and send items that require a change in meaning back to G02 for an adoption decision.
- Rerun criteria: The mapping and references have been corrected, and the related three-document set and prompts can be checked again.
- Stop criteria: Do not switch if it is unclear whether the old or new notes are the source of truth, or if any open issues were lost.

## 6. Record decisions

In the application's existing review report or work log, record the stage, revision under review, scope, evidence, findings, decision, rework destination, and criteria for resuming work.
Requirements verification alone does not require a dedicated file.
If you need a template, use `templates/review_record.md`.
Keep past and current findings distinct so readers can trace the decision before the fix, what was corrected, and the decision after rechecking.

For the results of applying the workflow to case studies as a tabletop exercise, see `docs/workflow_review_case_studies.md` in the distribution package.
