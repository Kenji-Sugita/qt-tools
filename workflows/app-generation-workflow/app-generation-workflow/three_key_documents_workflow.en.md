# App Development Workflow Using Pre-Specification Notes and the Three-Document Set

## Purpose

This document describes how to develop an app by preparing pre-specification notes and the three-document set before starting implementation.

The document is intended both for people to follow and for AI to use as the basis for its work.

For specific criteria on when to start, pass, return for rework, rerun, or stop a stage, also read
[Review and Rework Decision Procedure](review_and_rework.en.md) in the same directory.

## General Guidelines

- Do not start with implementation.
- Refer only to the copy of the workflow already in the user's workspace.
- Do not refer to workflows in other locations.
- Treat the copied workflow as a template and keep app-specific content out of it.
- Accept user requirements as a free-form `.txt` file.
- To reduce the number of open issues, copy `templates/requirement.txt` and use it to organize the requirements.
- Have AI review the requirements definition before creating the pre-specification notes.
- When you receive the requirements `.txt` file, first create a new directory for the app.
- Keep the pre-specification notes, three-document set, implementation prompt, source code, implementation design contract, and application design document under the app directory.
- Start by gathering material from the requirements `.txt` file in the pre-specification notes.
- Create the three-document set from the pre-specification notes.
- The three-document set consists of the use-case specification, UI specification, and business-layer specification.
- Specify the implementation approach after completing the three-document set.
- When revising the three-document set, always check the rationale in the pre-specification notes. If a specification decision changes, update the notes first. If the only issue is an omission when transferring content, update the affected specification from the correct notes.
- Do not edit source code directly. Always create or revise it by following the instructions in the implementation prompt.
- Do not add specifications absent from the three-document set without authorization.
- Clarify any open issues that affect implementation before starting work on the code.
- Feed provisional decisions made during implementation back into the pre-specification notes or the three-document set.
- If the implementation differs from what was intended, do not immediately edit the code.
- To correct a mismatch with the intended behavior, first check the pre-specification notes and the decisions on what to adopt, then determine where to return for rework.

## Workflow Overview

```text
Understand the pre-specification notes and the three-document set
  ↓
Free-form requirements .txt file
↓
Requirements definition review
↓
Revise requirement.txt if needed
↓
Create the app directory
↓
Create pre-specification notes from the requirements .txt file
  ↓
Three-document set
  ↓
Implementation prompt
  ↓
App implementation
  ↓
Create tests and perform verification after code generation
  ↓
Review the implementation results
  ↓
Update the specifications if needed
  ↓
Implementation design contract
  ↓
Application design document
  ↓
Review the application design document
  ↓
Verify the specification updates
```

If the implementation differs from what was intended, check the upstream rationale. If a specification decision changes, apply the change in the following order.

```text
Identify the mismatch with the intended behavior
  ↓
Revise the pre-specification notes
  ↓
Revise the three-document set
  ↓
Revise the implementation prompt
  ↓
Revise the code
  ↓
Verify the specification updates
```

## Decide Whether to Advance or Return for Rework

Before passing a stage, check its entry criteria, have AI cross-check the work, obtain a human decision on what to adopt, make any necessary corrections, and verify the work again after changes.
Treat gaps that would require guesswork in the next stage, discrepancies with the source of truth, unapproved provisional decisions, and missing required checks as “major inconsistencies” that prevent the stage from passing.
Only wording or notation issues that affect neither meaning nor downstream decisions may be deferred. Record the reason and the planned correction.
For review-only requests, report the findings and where to return for rework, and leave the deliverables untouched.

Record the outcome for each scope and version as “Passed,” “Awaiting correction,” “Awaiting human decision,” “Unable to verify,” or “Stopped.”
You may use existing review reports or work logs. If you need a template, use `templates/review_record.md`.
For each finding, document the basis for the expected result, how the actual result differs, where to return for rework, and the conditions for resuming.

Use the following sections of `review_and_rework.md` for the criteria for each stage.

- G01–G03: Requirements verification, pre-specification notes, and the three-document set.
- G04–G06: Implementation approach and constraints, implementation prompt, and code generation.
- G07–G10: Build, test creation, verification, and review of implementation results and updates to the specifications.
- G11–G14: Implementation design contract, application design document, design review, and operational decisions and handoff.
- R01 and R02: Reconstruction from existing code, and splitting the pre-specification notes and switching the source of truth.

Before making corrections, determine where the discrepancy arose: in the requirements or decisions on what to adopt, the pre-specification notes, the three-document set, the implementation conditions, the prompt, or the code.
If a specification decision changes, update the pre-specification notes and propagate the change downstream. If the upstream material is correct and the error lies only in transferring or implementing it, record why the upstream material requires no change and correct the affected downstream deliverables.
Follow the current implementation prompt when correcting code. If its instructions are outdated, update them first.

Before rerunning a stage, record the changes to inputs, deliverables, and the environment, the findings the rerun will address, and the scope of reverification.
For downstream stages affected by an upstream change, reset any passing decisions to awaiting reverification. Do not carry forward a passing result from an older version to a new one.
If the same cause recurs and there is no basis for another correction, or if a human decision, required input, or necessary environment is unavailable, stop the affected work and report the conditions for resuming.

## 1. Understand the Pre-Specification Notes and the Three-Document Set

In this workflow, app development begins before implementation.
First gather the material in the pre-specification notes, then develop it into the three-document set.

The pre-specification notes are a place to collect requests, purpose, users, app type, inputs, information to display, rules, out-of-scope items, and open issues.
At this stage, there is no need to sort the material into use cases, UI, and business-layer concerns.

The three-document set consists of the following 3 specifications.

1. Use-case specification
   Organizes user goals, usage scenarios, success conditions, and exception conditions.

2. UI specification
   Organizes screens, input fields, displayed information, user actions, and error messages.

3. Business-layer specification
   Organizes UI-independent data, input validation, calculations, storage, updates, deletions, and state changes.

The pre-specification notes are preliminary material.
The three-document set expands that material into specifications that are easier to use for implementation, review, and testing.

Specify the implementation approach after completing the three-document set.
Choose Qt, Web, CLI, the storage method, libraries, and similar details in the implementation prompt prepared after the three-document set.

## 2. Receive the Requirements

First, confirm the purpose of the app to be built.
Accept user requirements as a free-form `.txt` file.

The requirements `.txt` file can use any format, including bullet points, notes, dialogue, or rough prose.
The requirements `.txt` file serves as raw input. It is not an implementation specification.
The pre-specification notes organized from the requirements `.txt` file or `requirement.txt` are the source of truth for implementation and for creating the three-document set and implementation prompt.
Implementation constraints that apply across the split specification workflow, such as build compatibility, code generation policy, and portability, may be kept in `implementation_constraints.md` in the app directory to avoid repeating them in individual pre-specification notes.
Use `implementation_constraints.md` as a shared input when creating implementation prompts. It is not an input to the three-document set.
In the input rules section of the pre-specification notes, record business constraints and input restrictions. Keep implementation constraints such as build compatibility and code generation policy out of that section.

To reduce the number of open issues, copy the following recommended template and use it as `requirement.txt`.

```text
templates/requirement.txt
```

Free-form requirements are also acceptable.
Using `requirement.txt` makes it easier to spot gaps before creating the pre-specification notes.

### 2.1 Requirements Definition Review

Before creating the pre-specification notes, AI reviews the requirements definition.
In this review, AI checks whether `requirement.txt` or the free-form requirements `.txt` file contains enough information to create the pre-specification notes.

What AI checks:

- Is the purpose clear?
- Are the intended users clear?
- Is the app type clear?
- Are the input fields clear?
- Is it clear what the app should display or output?
- Are the main actions clear?
- Are the rules the app must follow clear?
- Is it clear which features are out of scope?
- Is it clear how to handle errors, exceptions, and boundary values?
- Are there representative examples and expected results?
- Do any open issues prevent creation of the three-document set?
- Are there gaps AI might fill by guessing?

If information is missing, AI reports the following.

- Points to clarify with the user.
- Suggested additions to `requirement.txt`.
- Gaps AI might fill by guessing.
- Checks that must be completed before creating the three-document set.
- Points that can wait until just before implementation.
- Points that can be treated as out of scope for this project.

Treat AI's suggested additions as recommendations until the user adopts them as formal requirements.
If missing information affects implementation or creation of the three-document set, revise `requirement.txt` before proceeding to the pre-specification notes or the three-document set.
Stopping here is the correct behavior because it prevents ambiguous requirements from turning into plausible-looking specifications or code.

Once the requirements definition review passes, first create a new directory for the app.
Keep all pre-specification notes, the three-document set, implementation prompts, and source code under the app directory.
Treat the copied workflow as a template and keep app-specific specifications, implementation prompts, and source code out of it.

At this stage, avoid committing too early to screens, classes, storage methods, or frameworks.
First, gather information about what users want to do, what information the app will handle, and what is out of scope.

Main points to confirm:

- Purpose of the app
- Intended users
- App type
- What users want to do
- Information to enter
- Information to display
- Rules to follow
- Features to exclude
- Decisions still open

## 3. Organize the Requirements-Gathering Topics

Before creating the pre-specification notes, organize the following 9 items.

| Requirements-gathering topic | Where to record it in the pre-specification notes |
| --- | --- |
| Purpose of the app | Purpose |
| Intended users | Intended users |
| App type | App type |
| What users want to do | What users want to do |
| Information to enter | Input fields and data in scope |
| Information to display | Information to display |
| Rules to follow | Input rules and, as needed, business rules |
| Features to exclude | Out of scope |
| Decisions still open | Open issues |

These 9 items provide raw material for the pre-specification notes and do not constitute a finished specification.
If any items are missing, you may record them as open issues and proceed as long as they do not affect implementation or creation of the three-document set.
Address gaps that affect implementation or creation of the three-document set during the requirements definition review. Revise `requirement.txt` if needed before proceeding.

Use the app type to decide what to emphasize in the three-document set.
The app type itself does not define the implementation specification.
If the app fits several types, choose 1 primary purpose and record the other characteristics in the supplementary notes.

Common app types:

- Data entry, calculation, and results display app
- Data management app
- Viewer app
- Editor app
- Conversion tool
- Game / interactive app
- Other

## 4. Create the Pre-Specification Notes

Copy `templates/source_memo.md` to the app directory as `source_memo.md`.

The pre-specification notes are the first organized source of truth created from the requirements `.txt` file.
They also hold the material that will later be divided among the three documents.
At this stage, there is no need to draw strict boundaries between use cases, UI, and business-layer concerns.

Steps:

1. Create the app directory.
2. Copy `templates/source_memo.md` into the app directory.
3. Edit the copy of `source_memo.md`.
4. Incorporate the requirements `.txt` file and the 9 requirements-gathering items into the corresponding sections.
5. Keep app-specific content out of the copied workflow itself.

Main topics to cover in the pre-specification notes:

- Purpose
- Intended users
- App type
- What users want to do
- Input fields, data in scope, and information the app handles
- Input rules
- Information to display
- States and processing flow
- Representative examples and expected results
- Design guidelines
- Out of scope
- Open issues

When recording open issues, add 1 line at the end of each item identifying the section where the decision should go once the issue is resolved.

Example:

```text
- Open issue: Choose JSON, SQLite, or CSV for storage. Record the decision in: States and processing flow, input rules, and the implementation approach if applicable
```

If the initial pre-specification notes contain open issues, AI identifies what needs clarification.
If the user decides that there should be no open issues, enter `- None` in the open issues section.
If the user decides to keep open issues, AI presents recommendations.
When a recommendation is adopted or modified, remove the issue from the open issues section and move the decision to the appropriate section.
If the decision is deferred, leave the item open.

### 4.1 Pre-Specification Notes for Reviewing Reconstructed Specifications

When reconstructing the pre-specification notes from an existing implementation, a previously generated three-document set, or source code, use `templates/source_memo_reverse_review.md` in place of the standard `templates/source_memo.md`.

When reconstructing specifications, the behavior inferred from the implementation may differ from the intended specification.
When reconstructing the notes, do not immediately record behavior inferred from implementation as a formal specification in the sections on input rules or state and processing flow.

Use the following categories in the pre-specification notes for reviewing reconstructed specifications.

- Behavior inferred from the current implementation
- Behavior adopted as part of the specification
- Potential bugs and items to verify
- Boundary-value checks
- Open issues

Steps:

1. Copy `templates/source_memo_reverse_review.md` into the app directory as `source_memo.md`.
2. List the references, such as the existing implementation, the three-document set, and execution results.
3. List the behavior inferred from the implementation or the three-document set under “Behavior inferred from the current implementation.”
4. Move only behavior a person has approved to “Behavior adopted as part of the specification.”
5. Move boundary-value cases, conflicts with representative examples, and behavior that may be inconsistent with business requirements to “Potential bugs and items to verify.”
6. Move items that require a business decision to “Open issues” and record where each decision should go once it is made.
7. For representative examples and expected results, record the governing rule and the determination whenever possible.

Main checks when reviewing reconstructed specifications:

- Is behavior inferred from the current implementation kept distinct from behavior adopted as part of the specification?
- Can the expected results for representative examples be derived from the input and processing rules?
- Have relevant boundary cases been checked, including `>` and `>=`, `<` and `<=`, 0, 1, empty values, negative numbers, minimum and maximum values, dates, quantities, monetary amounts, and rounding?
- Are items that remain open presented as settled requirements anywhere in the main text?
- If a potential bug is adopted as part of the formal specification, is the human decision to adopt it documented?

## 5. Create the Three-Document Set

Use the pre-specification notes to create the following three specifications.

- `templates/01_usecase_spec.md`
- `templates/02_ui_spec.md`
- `templates/03_business_spec.md`

### Use-Case Specification

The use-case specification documents user goals and usage scenarios.
Carry over the app type chosen in the pre-specification notes and define the use cases needed for that type.

Main topics to cover:

- App type
- Scope
- Actors
- Goals
- Preconditions
- Start conditions
- Basic flow
- Alternative flows
- Exception flows
- Postconditions
- Data in scope
- States and processing flow
- Business rules
- Whether optional patterns are adopted
- Open issues

### UI Specification

The UI specification documents the screens, inputs, displayed information, and actions available to users.
Carry over the app type chosen in the pre-specification notes and define the behavior users will see.

Main topics to cover:

- Application type
- Shared UI elements
- Screen list
- Purpose of each screen
- Initial display
- Input fields
- Displayed information
- User actions
- Behavior when inputs change
- Success feedback
- Failure feedback
- Error messages
- Empty and unselected states
- Design guidelines
- Boundary between the UI and the business layer
- Whether to use optional UI patterns
- Open issues

### Business-layer specification

The business-layer specification documents UI-independent data, validation, calculations, storage, updates, deletions, and state changes.
It carries forward the application type chosen in the pre-specification notes and defines the core processing independently of the UI.

Main topics to cover:

- Application type
- Terminology
- List of operations
- Inputs
- Outputs
- Data model
- Initial values
- Validation rules
- Normalization rules
- Calculation rules
- State change rules
- Rules for saving, updating, and deleting data
- Error types
- Representative examples and expected results
- Test considerations
- Whether to use optional processing patterns
- Open issues

Use optional patterns in the three-document set only when needed.
Administration screens, adding and deleting records, state management, aggregation, and saving and loading data are optional across applications.
Explicitly mark unnecessary items as “Out of scope” or “None.”

## 6. Review the three-document set

Review the three-document set before proceeding to implementation.
Choose a lightweight, standard, or focused review based on the application's size and risk.
A focused review is necessary from the outset only for some applications.

### 6.1 Review levels

Lightweight review:

- Use for small applications, prototypes, and changes with limited impact.
- Check that all required sections are present and that no fields are blank.
- Check that each open issue is written on a single line.
- Check that `- None` does not appear alongside open issues.
- Check for obvious contradictions among the use-case specification, UI specification, and business-layer specification.

Standard review:

- Use for typical new applications, feature additions, and specification changes.
- Perform the lightweight review checks and verify that corresponding details align across the three-document set.
- Check that the content of the pre-specification notes or the five-part pre-specification notes is reflected in the three-document set.
- Check that out-of-scope items, open issues, representative examples, expected results, and test considerations are clear enough to evaluate before implementation.
- Check that UI considerations and business rules are kept separate.

Focused review:

- Use when deriving specifications from existing code, porting to another language, building applications with complex business rules, or implementing features with serious consequences if they fail.
- Perform the standard review checks and review storage, deletion, billing, personal information, permissions, external integrations, safety, and porting risks.
- Check whether any behavior inherited from the implementation, potential bugs, or incidental behavior has been adopted as a formal requirement.
- Review boundary values, exception conditions, state transitions, and how data corruption is handled.
- Have people review business decisions, decisions about what to adopt, and risk judgments that AI cannot make.

Checks well suited to AI assistance:

- Use AI-assisted checks to narrow the list of items that need review.
- Check for required sections and blank fields, and verify the format of open issues.
- Check that terminology, input fields, user actions, and error conditions align across the three-document set.
- Check consistency with what can be determined from the pre-specification notes or source code.
- List contradictions, omissions, assumptions, potential bugs, and open issues.

Checks that require human judgment:

- Should the behavior be adopted as a formal requirement?
- Should a potential bug be treated as specified behavior or fixed?
- What should be out of scope, which business rules and safety requirements should apply, and what should change during porting?
- Does the specification fit the users' goals and business context?

Review questions:

- Does the use-case specification describe the users' goals and success conditions?
- Does the UI specification describe inputs, displays, user actions, and how errors are shown?
- Does the business-layer specification describe validation, storage, updates, deletions, calculations, and state changes?
- Are any important considerations for this type of application missing?
- Can test cases be derived from the representative examples and expected results?
- Are any unnecessary optional patterns still presented as requirements?
- Does the UI specification include too many business decisions?
- Does the business-layer specification include too many screen interactions?
- Can tests be devised for normal, alternate, and exception paths?
- Do any open issues affect implementation?

## 7. Choose an implementation approach

Choose the implementation approach after creating the three-document set.

Examples:

- Qt desktop application
- Web application
- CLI tool
- Mobile application
- API server

What to consider when choosing an implementation approach:

- Programming language
- Framework
- Storage method
- Testing approach
- Build approach
- Features excluded from implementation

## 8. Create the implementation prompt

Copy `templates/implementation_prompt.md` to create an implementation prompt for the target application.

State explicitly in the implementation prompt that the three-document set governs the implementation.
Use the target application's directory as the working directory for implementation, and reference `source_memo.md`, `specs/`, and `implementation_constraints.md` from there.
If `implementation_constraints.md` exists in the target application's directory, reference it in the implementation prompt as the source of project-wide implementation constraints.
Do not duplicate the details of those constraints in each `source_memo.md` or in the three-document set.

What to include in the implementation prompt:

- The pre-specification notes and three-document set to reference
- The shared implementation constraints to reference, if any
- Implementation approach
- Implementation requirements
- UI requirements
- Storage and persistence requirements
- Testability requirements
- Out-of-scope items
- Open issues
- An instruction to implement only the features described in the specifications unless additional features are authorized

If the implementation prompt is not ready to use, issue a warning and pause before implementation.
If any of the following conditions apply, list what is missing.

- The target application has no `implementation_prompt.md`.
- The template still contains blank fields.
- The referenced pre-specification notes or three-document set are missing.
- The prompt references `implementation_constraints.md`, but the file is missing.
- The implementation, build, or testing approach is unspecified.
- Open issues that require review before implementation remain.

By default, the implementation prompt omits instructions to generate test code.
It directs the implementation to use a structure that allows automated tests to be added after code generation.
After generating the code, write test code and prepare manual checks with reference to the three-document set, the implementation prompt, and the implementation code.
Do not derive expected results solely from the code, since that could turn implementation bugs or provisional decisions into requirements.

## 9. Implement the application

Treat the three-document set and the implementation prompt as the governing specifications during implementation.

Implementation guidelines:

- Separate the UI from the business logic.
- Put input validation and business rules in the business layer.
- The UI handles input, user actions, display, and error feedback.
- Structure the code so tests can be added easily after code generation.
- Obtain approval before adding convenience features outside the specifications.
- Clarify any open issues that affect implementation before starting work on the code.
- If the implementation prompt is not ready to use, issue a warning and pause before implementation.
- If you proceed based on a provisional decision, record it as provisional.

The standard initial implementation deliverable is code that can be built.
Write test code during post-implementation verification using the three-document set, the implementation prompt, and the implementation code.

## 10. Create tests after code generation

After generating the code, use the three-document set, the implementation prompt, and the implementation code to create automated tests and prepare manual checks.
Do not derive expected test results solely from the implementation code.
If the code differs from the specifications, list the discrepancies and avoid encoding the divergent behavior as expected results in the tests.

Priorities for automated testing:

- Input validation
- Data normalization
- Key business rules
- Boundary values
- Exceptions or error cases
- State transitions
- Calculations, transformations, and decisions prone to regressions

Use manual checks for aspects that are hard to verify reliably with automated tests, including appearance, interaction feel, layout problems, differences across devices, external integrations, and fidelity to reference images.

After creating the tests, run the automated tests and perform the necessary manual checks.
Record the scope of automated testing, the items checked manually, any items still unchecked, and known discrepancies for the implementation review.

## 11. Review the implementation

Review the implementation after building the application, creating and running automated tests, and completing the manual checks. Do this before creating the implementation design contract or application design document.
Verify that the implementation follows the three-document set and implementation prompt to avoid documenting incorrect behavior as the intended design.

Review questions:

- Does the implementation cover the requirements in the three-document set?
- Were any convenience features outside the three-document set added without approval?
- Were any open issues provisionally decided without approval?
- Does screen behavior match the UI specification?
- Do validation, calculations, storage, and state changes match the business-layer specification?
- Do error displays and exception conditions match the specifications?
- Can the tests created after code generation be derived from the specifications?
- Are any sources or rationale for requirements, reference images, external reference assets, or items requiring manual checks that do not appear directly in the code at risk of being omitted from later documents?
- Have decisions made during implementation been incorporated into the specifications?

List discrepancies, omissions, changes that were never reflected in the specifications, and points to watch when creating `implementation_design_contract.md` and `app_design.md`.
At this stage, a review instruction alone does not authorize changes to the code or specifications.

Defer the implementation design contract and application design document if there are major discrepancies, changes missing from the specifications, or unresolved provisional decisions.
First, revisit and reconcile the relevant parts of `source_memo.md`, the three-document set, the implementation prompt, and the code.

## 12. Update the specifications

Record decisions made during implementation upstream so they are captured beyond the code itself.

If a decision is adopted as a formal requirement, record it in the appropriate document from the following list.

- `source_memo.md`
- Use-case specification
- UI specification
- Business-layer specification

What to incorporate into the specifications:

- Resolutions to open issues
- Storage method
- Display order
- Input method
- Error message wording
- Constraints added during implementation
- Features designated as out of scope

After updating the specifications, check for any remaining contradictions among the three-document set, the implementation prompt, and the code.
Defer the implementation design contract and application design document until all major discrepancies are resolved.

## 13. Create the implementation design contract

Once the implementation review confirms there are no major discrepancies, create `implementation_design_contract.md` using the three-document set and the reviewed implementation code.

Write the implementation design contract so readers can trace how the three-document set maps to the implementation code.
Include any sources or rationale for requirements, UI specifications, design guidelines, reference images, external reference assets, and items requiring manual checks that do not appear directly in the code.
If the UI specification includes reference images or paths to external assets, explicitly list them with their paths in the UI contract or among the items requiring manual checks.

What to include in the implementation design contract:

- Implementation approach
- Target structure
- Source code structure
- UI contract
- Business logic contract
- Test contract
- Scope of automated testing
- Items requiring manual checks
- Out-of-scope items
- Remaining risks

Include only requirements already present in the three-document set.
If the code conflicts with the three-document set, list the conflicts as discrepancies and defer finalizing the contract.
Treat `implementation_design_contract.md` as incomplete while any major discrepancies remain unresolved.

## 14. Create the application design document

After creating the implementation design contract, create `app_design.md` using the three-document set, the implementation design contract, and the reviewed implementation code.

The application design document records the overall application design as finalized after implementation.
Go beyond summarizing the three-document set by documenting the design so readers can trace the basis for its requirements.
Include any sources or rationale for requirements, UI specifications, design guidelines, reference images, external reference assets, and items requiring manual checks that do not appear directly in the code.
If the UI specification includes reference images or paths to external assets, explicitly list them with their paths under screen design or referenced specifications.

What to include in the application design document:

- Overview
- Referenced specifications
- Scope
- System structure
- Architectural approach
- Screen design
- Data design
- Business rules
- Class design
- Error handling design
- Test design
- Build and execution design
- Rules for making changes
- Remaining risks
- Operational guidelines

If the three-document set, the implementation design contract, and the code contradict one another, list the discrepancies in the design document and leave the conflicting requirements unsettled.
Treat `app_design.md` as incomplete while any major discrepancies remain unresolved.

## 15. Review the application design document

After creating `app_design.md`, review the application design document.
Check that it accurately reflects the three-document set, `implementation_design_contract.md`, and the reviewed implementation code.

Review questions:

- Does `app_design.md` reflect the contents of the three-document set?
- Does `app_design.md` reflect the contents of `implementation_design_contract.md`?
- Does `app_design.md` reflect the implementation code's structure, responsibilities, and key operations?
- Are reference images, external reference assets, design guidelines, and items requiring manual checks explicitly documented with their paths?
- Are known discrepancies kept distinct from confirmed requirements?
- Are all untested items recorded?
- Have any requirements outside the three-document set been added?
- Does the document conflict with `implementation_design_contract.md`?
- Does `app_design.md` contain conflicting descriptions of the same requirement?

If there are problems, list the files that need changes and how to correct them.
This review alone does not authorize changes to `app_design.md` or the code.

## 16. Correct mismatches with the intended behavior

If the implementation differs from the intended behavior, do not jump straight into code changes.
Do not start by editing only the three-document set either.

First, trace the cause of the mismatch back to the pre-specification notes and the decisions about what to adopt.
The pre-specification notes hold the upstream material and serve as the source of truth for corrections.
If a specification decision changes, propagate the change in the order below. If the upstream material is correct and the error occurred only when carrying it forward or implementing it,
follow Section 2 of `review_and_rework.md`, record the evidence that the upstream material is correct, and return to the affected step.

Order of corrections:

1. Confirm how the implementation differs from the intended behavior.
2. Decide which section of `source_memo.md` should reflect the correction.
3. Update `source_memo.md`.
4. Use the updated `source_memo.md` to correct the relevant parts of the three-document set.
5. Update the implementation prompt as needed.
6. Update the code last.
7. After making the corrections, check for contradictions among the pre-specification notes, the three-document set, the implementation prompt, and the code.

Prohibited approaches:

- Changing only the code as soon as someone reports a mismatch with the intended behavior.
- Changing only the three-document set without checking the basis for the requirements in the pre-specification notes.
- Changing only the code without checking that the implementation prompt is still valid.
- Adding a requirement directly to the code when it is absent from the three-document set.
- Leaving provisional decisions only in the code without recording them in the specifications.

Example:

```text
A user reports, “The list is sorted differently from what I intended.”
  ↓
Record the sort order in “What to Display” or the section covering input rules or business rules in source_memo.md
  ↓
Update the UI specification and business-layer specification
  ↓
Update the implementation prompt
  ↓
Correct the code
```

## Expected AI behavior

After reading this document, the AI should follow these guidelines when creating an application.

- Do not jump straight into implementation.
- Refer only to the workflow already copied into the user's workspace. Do not refer to workflows in other locations.
- Treat the copied workflow as a template and leave it unchanged.
- When you receive a requirements `.txt` file, first create a directory for the target app.
- Keep the pre-specification notes, three-document set, implementation prompt, source code, implementation design contract, and application design document under the target app directory.
- Start by understanding the roles of the pre-specification notes and the three-document set.
- As needed, organize the nine requirements interview topics before drafting the pre-specification notes.
- If there are no pre-specification notes, create them from the requirements `.txt` file.
- Create the three-document set from the pre-specification notes.
- Keep implementation approaches such as Qt, Web, and CLI out of the specifications until the three-document set is complete.
- Once the implementation approach is specified, create the implementation prompt using the three-document set as the governing specification.
- If `implementation_constraints.md` exists in the target app directory, reference it in the implementation prompt as a source of shared implementation constraints.
- By default, omit test code generation instructions from the implementation prompt and specify a code structure that makes tests easy to add after generation.
- After generating the code and before reviewing the implementation, use the three-document set, implementation prompt, and implementation code to create automated tests and manual verification items.
- When creating tests, do not derive expected results from the code alone.
- After implementation, run the automated tests, perform the manual checks, and review the implementation before creating the implementation design contract or application design document.
- If the implementation review reveals major inconsistencies, omissions in the specifications, or unresolved provisional decisions, go back to the specifications first and reconcile them.
- After confirming that no major inconsistencies remain unresolved, create `implementation_design_contract.md` from the three-document set and the reviewed implementation code.
- In `implementation_design_contract.md`, also record the rationale for specification decisions that is not directly evident in the code, along with reference images, external reference assets, and items that require manual verification.
- After creating `implementation_design_contract.md`, create `app_design.md` from the three-document set, the implementation design contract, and the reviewed implementation code.
- In `app_design.md`, record reference images, external reference assets, known discrepancies, and untested items separately from confirmed specifications.
- After creating `app_design.md`, review it for consistency with the three-document set, the implementation design contract, and the implementation code.
- When revising the three-document set, first check the rationale in the pre-specification notes. If a specification decision changes, update the notes first.
- Do not change only the code directly. First check whether the implementation prompt is ready to use.
- Do not add specifications absent from the three-document set without approval.
- If open issues affect the implementation, clarify them before implementing.
- If the user decides there should be no open issues, enter `- None`.
- If the user decides to keep open issues, present a recommended option.
- Record any provisional decisions made during implementation in the pre-specification notes or the three-document set afterward.
- If someone points out that the implementation differs from what was intended, do not start by changing the code.
- When correcting a mismatch with the intended behavior, first identify where the correction belongs in `source_memo.md`.
- Check the pre-specification notes before editing the three-document set. If anything was omitted when transferring information, restore it from the correct notes.
- Apply changes in this order: `source_memo.md`, the three-document set, the implementation prompt, and the code.
- Do not put app-specific content in `app-generation-workflow/templates/`.
