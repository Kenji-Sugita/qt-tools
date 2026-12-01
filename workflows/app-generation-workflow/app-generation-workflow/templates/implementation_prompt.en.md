# App Name Implementation Prompt

Implement the target app using the following as the governing specifications.

Use the target app’s directory as the working directory for implementation.

- `source_memo.md` or `five_source_memos/` (specify which one the target app uses as its source of truth)
- `specs/01_usecase_spec.md`
- `specs/02_ui_spec.md`
- `specs/03_business_spec.md`
- `implementation_constraints.md` (if present)

## Specification Summary

- App type as defined in the specifications:

## Implementation Approach

- Language:
- Framework:
- Build method:
- Test method:

## Implementation Requirements

- Separate the UI from the business logic.
- Implement the business logic so that it runs independently of the UI.
- Follow the business-layer specification for input validation.
- Use the wording in the UI specification when displaying errors.
- Do not implement features listed as out of scope.
- If `implementation_constraints.md` exists, follow its project-wide implementation constraints.

## UI Requirements

- Follow the UI specification.
- Follow the design guidelines.

## Storage and Persistence Requirements

- Is persistence required?
- Storage method if persistence is required:
- If persistence is unnecessary, omit the code that saves data.
- Do not add external integrations or cloud sync unless the specifications call for them.

## Testability Requirements

- Do not generate test code during implementation.
- Implement the business logic independently of the UI so automated tests can be added after code generation.
- Separate input validation, calculations, state changes, persistence, and similar operations into functions or classes that are easy to test later.
- After code generation, use the three-document set, the implementation prompt, and the implementation code to create automated tests and a list of manual checks.

## Cautions

- Do not add requirements beyond those in the three-document set without approval.
- Flag any open issues that affect implementation before starting.
- List ambiguities in the specifications as items to clarify before proceeding.
- If this implementation prompt is incomplete or otherwise unusable, issue a warning and pause before implementation.
- List any remaining gaps, including blank fields, missing referenced specifications, unspecified implementation methods, and open issues that need review before implementation.

## Open Issues to Review Before Implementation

- None

## Review and Rework

- Follow G05–G10 in `review_and_rework.md` in the copied workflow. Record the version under review, the evidence used for verification, the findings, the step to return to, and the conditions for resuming in the target app’s work log.
- If a specification decision changes, update the pre-specification notes first and carry the change forward. If the issue is limited to an omission when carrying information forward or an implementation defect, verify the correct upstream evidence and return to the relevant step.
- Before rerunning the work, state what was corrected and what will be checked. Do not reuse previous pass results affected by upstream changes.
- Pause the affected work and report the issue if a human decision on whether to accept a result is missing, a required input or verification environment is unavailable, or the same cause recurs and there is no basis for another correction.
