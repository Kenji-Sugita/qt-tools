# Post-Generation Workflow

This document defines a general procedure for verifying that the specifications, design, implementation, tests, and operating procedures agree after code generation for the target application, and for deciding whether the application is ready for operation.

Use G06–G14 in
[Review and Rework Decision Procedure](../app-generation-workflow/review_and_rework.en.md) to determine when to start, pass, return for rework, rerun, or stop each step.
Tie each review result to the scope and version reviewed. Treat any required check that was not performed as unverifiable and as a major inconsistency that blocks downstream steps.
If the required environment is unavailable, you can still review some of the materials, but do not record that execution was verified.

## 1. Prerequisites

Begin post-generation work once the following documents and code are present in the target application directory.

- `source_memo.md` or `five_source_memos/`
- `specs/01_usecase_spec.md`
- `specs/02_ui_spec.md`
- `specs/03_business_spec.md`
- `prompts/implementation_prompt.md`
- `include/`
- `src/`

Create `implementation_design_contract.md` and `app_design.md` after the implementation review confirms that there are no major inconsistencies.

## 2. Objectives

- Verify that the generated code matches the specifications.
- After code generation, create automated tests and manual checks based on the specifications.
- Use automated tests and manual checks to determine whether the application is ready for operation.
- If rework is needed, start with the pre-specification notes and reconcile the three-document set, implementation prompt, and code in that order.
- After reviewing the implementation, create the implementation design contract and application design document.
- Record operating procedures in `README.md`.
- Save the context needed to resume work in the target project's handoff notes.

## 3. Workflow Overview

1. Check the structure of the generated code.
2. Compare the specifications, implementation prompt, and code.
3. Build the application.
4. Create automated tests and manual checks.
5. Run the automated tests.
6. Manually check the UI or key operations.
7. Review the implementation.
8. If there are major inconsistencies, return to the specifications and correct them.
9. Verify that no major inconsistencies remain unresolved.
10. Create `implementation_design_contract.md`.
11. Create `app_design.md`.
12. Review `app_design.md`.
13. Record the operational readiness decision in the documentation.
14. Update `README.md`.
15. Save the context in the target project's handoff notes.
16. Perform the pre-commit checks.
17. Commit as needed.

## 4. Check the Generated Code Structure

Verify the following.

- The code follows the existing repository or project structure.
- The code follows existing coding conventions, design guidelines, and practices for organizing code into files.
- The UI, application control, business logic, and data processing have adequately separated responsibilities.
- Logic that should be tested has coverage beyond manual checks.
- All files needed to build and launch the application are present.
- The structure makes it clear where to add tests, which test framework to use, and how to run the tests.

## 5. Compare the Specifications and Implementation

Perform the checks in the following order.

1. The three-document set reflects the specification decisions in `source_memo.md` or `five_source_memos/`.
2. `prompts/implementation_prompt.md` reflects the contents of the three-document set.
3. The code in `include/` and `src/` reflects the instructions in `prompts/implementation_prompt.md`.
4. Information that is difficult to recover from the code alone, such as reference images, external reference assets, wording, and items to check manually, is still available.
5. Provisional implementation decisions, known deviations, and untested items have been addressed.

If you find an inconsistency, avoid making an isolated fix directly in the code.
For a specification change, start with the pre-specification notes and carry the change forward. If information was omitted when it was carried over, verify the rationale in the relevant source note and correct the three-document set. If the implementation omitted a requirement, follow the current implementation prompt to correct it.

## 6. Build

Run the project's build procedure from the target application directory.

Example:

```sh
cmake -S . -B build
cmake --build build
```

Document any project-specific environment variables, license workaround settings, toolchain requirements, or steps for obtaining dependencies in `README.md` or in the target application's operating procedures.

## 7. Create Tests and Run Automated Tests

After code generation, use the three-document set, implementation prompt, and implementation code to create automated tests and manual checks.
Do not derive expected results from the code alone.
If the implementation differs from the specifications, list each inconsistency and avoid encoding the deviations as expected behavior in the tests.

Automated tests primarily cover the following.

- Input validation
- Data normalization
- Key business rules
- Boundary values
- Exceptions or error cases
- State transitions
- Calculations, transformations, and decisions prone to regressions

Once the tests are in place, follow the target application's test procedure.

Example:

```sh
ctest --test-dir build --output-on-failure
```

## 8. Manual Checks

Automated tests provide limited coverage of appearance, how the application feels to use, external integrations, differences between devices, and layout issues.
Follow the manual checks created after code generation, as appropriate for the target application.
Verify the following manually.

- The application launches.
- The initial display or state matches the specifications.
- Key operations work as specified.
- Representative normal scenarios complete as specified.
- The application displays input errors, communication errors, missing selections, empty data, and other exceptional cases as specified.
- The application retains the previous result or state whenever required.
- If reference images or a UI specification are available, the screen structure, wording, and placement of key elements match them.
- If external reference assets are used, verify that they load and display correctly and that the application handles missing assets as expected.

## 9. Review the Implementation

After building the application, creating the tests, running the automated tests, and completing the manual checks, review the implementation before creating `implementation_design_contract.md` or `app_design.md`.

Review checklist:

- The pre-specification notes, three-document set, implementation prompt, and code agree.
- Any implementation decision that requires a specification update remains provisional until that update is made.
- Reference images, external reference assets, and items to check manually are still available.
- Unresolved provisional decisions, known deviations, and untested items are explicitly documented.

Create `implementation_design_contract.md` and `app_design.md` only after resolving any major inconsistencies, omissions in the specifications, and outstanding provisional decisions.

## 10. Return to the Specifications for Rework

Identify where the problem surfaced and which source of truth should be corrected first.
Check the requirements and decisions about what to adopt, the notes, the three-document set, the constraints and prompt, and the implementation, in that order. Return to the first step where a discrepancy appears.

| Inconsistency | What to check and where to resume |
| --- | --- |
| A specification decision is missing or has changed | Check the requirements and decisions about what to adopt. Return to the notes that serve as the source of truth, then carry the change through the three-document set and subsequent steps |
| Information was carried over incorrectly into the use-case specification, UI specification, or business-layer specification | Check the relevant entry in the notes that serve as the source of truth, then return to generation and review of the three-document set |
| Implementation instructions are outdated or constraints are missing | Check the chosen implementation approach and shared implementation constraints, then return to the prompt |
| The code fails to meet the specifications or implementation instructions | Document why the upstream materials are correct, then use the current prompt to fix the code |
| A test's expected result is incorrect | Derive the expected result again from the rules in the specifications and return to test creation. If the specification is still undecided, return to the notes first |
| The build or runtime environment is incomplete | Use the error to identify the cause, restore the required environment or execution procedure, and rerun the affected check |
| Information is missing only from the implementation design contract or application design document | Compare the source specifications, code, and verification results, then return to drafting and reviewing the affected document |
| The operating procedures are outdated | `README.md` |
| The handoff notes are outdated | `NEXT.md` |

After making corrections, record what changed and which items depend on those changes, then mark the affected downstream steps as pending re-verification.
If the code changes, rebuild, rerun the relevant automated tests and manual checks, and review the implementation again.
If the correction only fills a gap in the documentation, review the source materials and related text again. Record why the previous execution results still apply given that the code and other relevant inputs are unchanged.
If the same cause recurs and there is no basis for another correction, stop iterating and refer the decision to a human reviewer.
Consider downstream design documents complete only after resolving all major inconsistencies.

## 11. Create the Implementation Design Contract

After the implementation review confirms that there are no major inconsistencies, use the three-document set and reviewed implementation code to create `implementation_design_contract.md`.

Include at least the following in the implementation design contract.

- The specification documents and code consulted.
- A mapping from specification items to their locations in the implementation.
- The responsibilities of classes, modules, functions, and tests.
- How the code implements input validation, state transitions, business rules, and error handling.
- The rationale for specifications that is difficult to recover from the code alone.
- Reference images, external reference assets, and items to check manually.
- Known deviations, untested items, and remaining risks.

## 12. Create the Application Design Document

After creating `implementation_design_contract.md`, use the three-document set, the implementation design contract, and the reviewed implementation code to create `app_design.md`.

Include at least the following in the application design document.

- The application's purpose and scope.
- The specification documents, implementation design contract, code, and reference assets consulted.
- The design of screens, operations, data, and business rules.
- The module structure and responsibilities.
- Error handling.
- The testing approach and verification status.
- Build, runtime, and operational considerations.
- Known deviations, untested items, and remaining risks.

If the three-document set, implementation design contract, and code disagree, list the inconsistencies in the application design document and leave the disputed points open.

## 13. Review the Application Design Document

After creating `app_design.md`, verify that it accurately reflects the three-document set, `implementation_design_contract.md`, and the reviewed implementation code.

Review checklist:

- `app_design.md` reflects the contents of the three-document set.
- `app_design.md` reflects the contents of `implementation_design_contract.md`.
- `app_design.md` reflects the structure, responsibilities, and key operations of the implementation code.
- The document includes reference images, external reference assets, known deviations, and untested items.
- The document clearly distinguishes finalized specifications, known implementation deviations, and remaining risks.

This review alone is insufficient grounds for changing `app_design.md` or the code.
If you find a problem, return to the upstream document or implementation where the problem originated.

## 14. Decide Whether the Application Is Ready for Operation

If the following conditions are met, proceed to the operational stage authorized for the target project.

- The build succeeds.
- The automated tests pass.
- The required manual checks are complete.
- `README.md` includes procedures for building, testing, launching, and manually checking the application.
- `implementation_design_contract.md` and `app_design.md` document the operational stage and remaining risks.

Begin production operation that involves distribution to users only after finalizing the following.

- Distribution format
- Target OS or runtime environment
- Required runtimes, dependencies, and license terms
- Launch procedure
- Manual check results

## 15. Save Context

When you finish working, save the following in the target project's handoff notes.
If the target application directory contains `NEXT.md`, use that file.
Otherwise, create or update the handoff notes according to the target project's practices.

- Current operational stage
- Main deliverables
- Implementation overview
- Verification status
- Order for applying specification changes
- Open items

Keep the handoff notes limited to what is needed to resume work next time.
Record lengthy remaining tasks, detailed issues, and deferred items separately in a file such as `backlog.md`.

## 16. Pre-Commit Checks

Verify the following before committing.

- The staged changes exclude build directories for generated artifacts, caches, logs, and temporary files.
- The staged changes exclude untracked files outside the scope of this work.
- You verified the staged files with `git diff --cached --name-status`.
- `NEXT.md` contains the information needed to resume work next time.

## 17. Commit

Write a commit message that identifies the deliverables you added or changed and describes the work performed.

Example:

```sh
git add NEXT.md docs/post_generation_workflow.md <target-app-dir>
git commit -m "Add post-generation deliverables"
```

If you need to exclude generated artifacts, explicitly verify which files are staged before committing.
