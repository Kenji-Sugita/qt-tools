# Example Prompts for Instructing AI

This document provides example prompts to paste into an AI assistant when using `app-generation-workflow`.

The example prompts include both the Japanese task name and the filename.
The Japanese task name conveys the intent, and the filename identifies the file to work on.

Include the following common review instructions with the request for each stage.

```text
Also read review_and_rework.md in the copied workflow and identify the stage and version under review.
Report the prerequisites for starting, the source materials and expected results, the evidence you actually checked, the findings, the stage to return to, and the conditions for resuming.
Choose one outcome from Pass, Awaiting Corrections, Awaiting Human Decision, Unable to Verify, or Stopped, and state the scope explicitly.
If the request is for review only, do not modify the deliverables.
If corrections are requested, verify that the upstream materials are correct and propagate any revised decisions from the earliest affected stage through the downstream stages.
When rerunning a stage, state what changed since the previous run and what you checked. Do not carry over a previous pass to the new version.
```

## 1. Have the AI Read the Workflow First

```text
Read app-generation-workflow/three_key_documents_workflow.md.
Follow this workflow in order: requirements, pre-specification notes, three-document set, implementation prompt, and implementation.
```

## 2. Create requirement.txt

```text
Create a directory for the target application based on the free-form requirements .txt file.

Create the requirements definition (requirement.txt).
Use app-generation-workflow/templates/requirement.txt as the template to reduce the number of open issues.
Save the file as requirement.txt in the target application directory.

Use the requirements .txt file to organize the purpose, users, application type, desired capabilities, inputs, displays and outputs, main operations, rules to follow, errors, exceptions, boundary values, representative examples and expected results, out-of-scope items, and open issues.
List missing information separately as items to clarify, without filling in the gaps with guesses.
```

## 3. Review the Requirements Definition

```text
Review the requirements definition (requirement.txt).

Check the following before creating the pre-specification notes.
- Are the purpose, users, and application type clear?
- Are the inputs, displays and outputs, and main operations clear?
- Are the rules to follow, errors, exceptions, and boundary values clear?
- Are representative examples and expected results provided?
- Is it clear which features are out of scope?
- Would any open issues prevent generation of the three-document set?
- Are there any gaps the AI might fill with guesses?

If anything is missing, report it under the following categories.
- Points to clarify with the user
- Proposed additions to requirement.txt
- Items that must be clarified before generating the three-document set
- Items that can be resolved any time before implementation
- Items that can be left out of scope for this iteration

Treat additions proposed by the AI as recommendations. They become formal requirements only if the user adopts them.
If any gaps affect implementation or generation of the three-document set, issue a warning and stop before creating the pre-specification notes.
```

## 4. Create the Pre-Specification Notes

```text
Create pre-specification notes based on the reviewed requirements definition (requirement.txt).

Create the pre-specification notes (source_memo.md).
Use app-generation-workflow/templates/source_memo.md as the template.
Save the file as source_memo.md in the target application directory.

Use requirement.txt to organize the purpose, users, application type, desired capabilities, inputs, displays, rules, out-of-scope items, and open issues.
Choose 1 application type and include representative examples and expected results.

Record each open issue using the following 1-line format.
- Open issue: <decision to make>. Section to update once decided: <section name>
```

## 5. Review the Pre-Specification Notes

```text
Review the pre-specification notes (source_memo.md).

Check the following.
- Is all the content from the requirements .txt file reflected in the notes?
- Are the purpose, users, inputs, displays, operations, and out-of-scope items clearly organized?
- Is each open issue written in the 1-line format?
- Do any open issues conflict with requirements stated as settled in the body of the document?
- Are the notes ready for creation of the three-document set?

List the contradictions, omissions, assumptions, and open issues the AI can identify.
List items that require human judgment separately as decisions on what to adopt or as items requiring confirmation.
```

## 6. Create Pre-Specification Notes for Reverse-Generation Review

```text
Create pre-specification notes for reverse-generation review based on an existing implementation, a previously generated three-document set, or source code.

Use the pre-specification notes for reverse-generation review (source_memo_reverse_review.md) to create the pre-specification notes (source_memo.md) for the target application.
Use app-generation-workflow/templates/source_memo_reverse_review.md as the template.
Save the file as source_memo.md in the target application directory.

Document separately the behavior evident in the current implementation, the behavior to adopt as part of the specification, and potential bugs or items requiring confirmation.
Do not treat behavior derived from the implementation as part of the formal specification without review.

Organize the boundary values, representative examples, expected results, rules that support those results, and decisions on what to adopt.
```

## 7. Use the 5-Part Pre-Specification Notes

```text
Because the target application is large, create 5-part pre-specification notes.

Create the separate notes under five_source_memos/ instead of creating a single pre-specification notes file (source_memo.md).

Use the following structure.
- five_source_memos/index.md
- five_source_memos/shared.md
- five_source_memos/01_purpose_scope.md
- five_source_memos/02_input.md
- five_source_memos/03_business_logic.md
- five_source_memos/04_ui_operation.md
- five_source_memos/05_test_examples.md

Organize the contents of the requirements .txt file by purpose, inputs, business rules, UI and operations, representative examples, and shared items.
Record open issues in the relevant notes file or in index.md.
```

## 8. Create the Three-Document Set

```text
Create the three-document set based on the pre-specification notes (source_memo.md).

Save the set in the following 3 files.
- specs/01_usecase_spec.md
- specs/02_ui_spec.md
- specs/03_business_spec.md

Use the following templates.
- app-generation-workflow/templates/01_usecase_spec.md
- app-generation-workflow/templates/02_ui_spec.md
- app-generation-workflow/templates/03_business_spec.md

Carry the application type from the pre-specification notes into the three-document set.
Mark any unneeded optional patterns as out of scope or none, as appropriate.
Treat the three-document set as a draft and review it before creating the implementation prompt.
```

## 9. Review the Three-Document Set

```text
Review the three-document set.

Review the following 3 files.
- specs/01_usecase_spec.md
- specs/02_ui_spec.md
- specs/03_business_spec.md

List any formatting issues, blank fields, contradictions, omissions, assumptions, open issues, and potential bugs the AI can identify.
Check whether the three-document set reflects the contents of the pre-specification notes (source_memo.md) or the 5-part pre-specification notes.

Flag decisions on what to adopt, business decisions, safety, scope exclusions, and porting strategy separately as items requiring confirmation when they need human judgment.
Do not create an implementation prompt or source code from a three-document set that has yet to be reviewed.
```

## 10. Create the Implementation Prompt

```text
Create the implementation prompt using the reviewed three-document set as the governing specification.

Create the implementation prompt (implementation_prompt.md).
Use app-generation-workflow/templates/implementation_prompt.md as the template.
Save the file as prompts/implementation_prompt.md in the target application directory.

Document the implementation, build, and testing approaches, the UI and persistence requirements, out-of-scope items, and open issues to clarify before implementation.
Use the target application directory as the working directory during implementation.
If implementation_constraints.md exists in the target application directory, reference it in the implementation prompt as the source of project-wide implementation constraints.
Do not duplicate the details of the implementation constraints in source_memo.md or the three-document set.
By default, do not instruct the AI to generate test code in the implementation prompt.
Instruct the AI to keep business logic independent of the UI so automated tests can be added after code generation.
If the implementation prompt is not ready to use, issue a warning and stop before implementation.
```

## 11. Review the Implementation Prompt

```text
Review the implementation prompt (prompts/implementation_prompt.md).

Check the following.
- Does it reference the reviewed three-document set?
- Is the target application directory specified as the working directory for implementation?
- If implementation_constraints.md exists, does the implementation prompt reference it?
- Are implementation constraints kept out of source_memo.md and the three-document set?
- Does it describe the implementation, build, and testing approaches?
- Does it call for a structure that makes tests easy to add after code generation rather than asking for test code during generation?
- Are out-of-scope items stated explicitly?
- Have all open issues been resolved or listed as items to clarify before implementation?
- Is every specification in the prompt supported by the three-document set?

If anything is missing, issue a warning and stop before implementation.
```

## 12. Create Tests After Code Generation

```text
Create tests after the code has been generated.

Consult the following.
- source_memo.md
- specs/01_usecase_spec.md
- specs/02_ui_spec.md
- specs/03_business_spec.md
- prompts/implementation_prompt.md
- include/
- src/

Cross-check the three-document set, the implementation prompt, and the implementation code. Create automated tests and a separate list of manual checks.
Do not derive expected values from the code alone.
If the implementation differs from the specification, list the differences as discrepancies and avoid locking the implementation behavior in through tests.

For automated tests, prioritize input validation, data normalization, key business rules, boundary values, exception or error cases, state transitions, and calculations or decisions that are prone to regressions.
List the UI appearance, interaction feel, layout issues, differences across devices, external integrations, and correspondence with reference images as manual checks.

Report the tests created, tests still to be written, items requiring manual verification, and discrepancies with the specification.
```

## 13. Review the Implementation

```text
Review the implementation.

Check whether the implementation follows the implementation prompt (prompts/implementation_prompt.md) and the three-document set.

Consult the following.
- source_memo.md
- specs/01_usecase_spec.md
- specs/02_ui_spec.md
- specs/03_business_spec.md
- prompts/implementation_prompt.md
- include/
- src/
- tests/

Check the following.
- Have the specifications in the three-document set been implemented?
- Were any convenience features added without authorization beyond those specified in the three-document set?
- Were any open issues provisionally decided without authorization?
- Does the on-screen behavior match the UI specification?
- Do validation, calculations, persistence, and state changes match the business-layer specification?
- Do error messages and exception conditions match the specifications?
- Can the tests created after code generation be derived from the specifications?
- Could later documents easily omit specification rationale, reference images, external reference assets, or manual checks that are not directly visible in the code?
- Have decisions made during implementation been incorporated into the specifications?

List discrepancies, gaps, missing specification updates, and points to keep in mind when later creating implementation_design_contract.md and app_design.md.
If there are major discrepancies, missing specification updates, or unresolved provisional decisions, do not create implementation_design_contract.md or app_design.md.
Do not modify code or specifications based solely on this review request.
```

## 14. Feed Changes Back Into the Specifications

```text
Review the discrepancies, missing specification updates, and unresolved provisional decisions identified during the implementation review.

Before changing the code directly, identify which of the following should be updated.
- source_memo.md
- specs/01_usecase_spec.md
- specs/02_ui_spec.md
- specs/03_business_spec.md
- prompts/implementation_prompt.md
- include/
- src/
- tests/

List separately what should be adopted as part of the formal specification, what requires code changes, and what should be recorded as residual risk.
If any major discrepancies remain unresolved, do not create implementation_design_contract.md or app_design.md.
```

## 15. Create the Implementation Design Contract

```text
After the implementation review confirms that there are no major inconsistencies, use the three-document set and the reviewed implementation code to create the implementation design contract.

Create the implementation design contract (implementation_design_contract.md).
Save it as implementation_design_contract.md in the target application's directory.

Refer to the following:
- source_memo.md
- specs/01_usecase_spec.md
- specs/02_ui_spec.md
- specs/03_business_spec.md
- prompts/implementation_prompt.md
- Findings from the implementation review
- include/
- src/
- tests/

In implementation_design_contract.md, document the relationship between the three-document set and the implementation code so that it can be traced.
Include any specification rationale, UI requirements, design guidelines, reference images, external reference assets, and items that require manual verification, even when they are not directly evident in the code.
In particular, if specs/02_ui_spec.md lists reference images or paths to external assets, explicitly identify them and include their paths in the UI contract or the list of items for manual verification.

Include the following:
- Implementation approach
- Target configuration
- Source code organization
- UI contract
- Business logic contract
- Test contract
- Items covered by automated tests
- Items for manual verification
- Out-of-scope items
- Remaining risks

Do not add requirements that are absent from the three-document set.
If the code conflicts with the three-document set, list the conflicts as inconsistencies and leave the affected contract terms unresolved.
If any major inconsistencies remain unresolved, do not treat implementation_design_contract.md as complete.
```

## 16. Create the application design document

```text
Use the three-document set, the implementation design contract, and the reviewed implementation code to create the application design document.

Create the application design document (app_design.md).
Save it as app_design.md in the target application's directory.

Refer to the following:
- source_memo.md
- specs/01_usecase_spec.md
- specs/02_ui_spec.md
- specs/03_business_spec.md
- prompts/implementation_prompt.md
- implementation_design_contract.md
- Findings from the implementation review
- include/
- src/
- tests/

In app_design.md, document the overall application design as finalized after implementation.
Go beyond summarizing the three-document set by documenting its requirements in a way that preserves traceability to their rationale.
Include any specification rationale, UI requirements, design guidelines, reference images, external reference assets, and items that require manual verification, even when they are not directly evident in the code.
In particular, if specs/02_ui_spec.md lists reference images or paths to external assets, explicitly identify them and include their paths in the screen design or referenced specifications section.

Include the following:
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

If there are conflicts among the three-document set, the implementation design contract, and the code, list them as inconsistencies and leave the affected design decisions unresolved.
If any major inconsistencies remain unresolved, do not treat app_design.md as complete.
```

## 17. Review the application design document

```text
Review the application design document (app_design.md).

Verify that app_design.md accurately reflects the three-document set, implementation_design_contract.md, and the reviewed implementation code.

Refer to the following:
- source_memo.md
- specs/01_usecase_spec.md
- specs/02_ui_spec.md
- specs/03_business_spec.md
- prompts/implementation_prompt.md
- implementation_design_contract.md
- app_design.md
- include/
- src/
- tests/

Check the following:
- Does app_design.md reflect the contents of the three-document set?
- Does app_design.md reflect the contents of implementation_design_contract.md?
- Does app_design.md reflect the structure, responsibilities, and key operations of the implementation code?
- Does app_design.md explicitly identify the reference images, external reference assets, design guidelines, and items for manual verification, with their paths?
- Are known discrepancies kept distinct from finalized requirements?
- Are all untested items accounted for?
- Is every requirement in app_design.md supported by the three-document set?
- Is app_design.md consistent with implementation_design_contract.md?
- Are descriptions of each requirement consistent throughout app_design.md?

If you find any issues, list the files that need revisions and describe how to revise them.
Limit this review to reporting findings. Leave app_design.md and the code unchanged.
```

## 18. Correct deviations from the intended behavior

This prompt is for occasional use in the standard workflow.
Use it when an implementation review, testing, manual verification, or another check reveals a problem or a discrepancy with the specification.

```text
The implementation differs from the intended behavior.

Before editing the code, determine what needs to change in the pre-specification notes (source_memo.md).
If the pre-specification notes are split into 5 parts, check the relevant part.

Make the revisions in the following order:
1. Revise the pre-specification notes.
2. Revise the three-document set.
3. Revise the implementation prompt.
4. Revise the code.
5. Verify that the specifications reflect all necessary changes.

Review the work at each stage before proceeding to the next.
```
