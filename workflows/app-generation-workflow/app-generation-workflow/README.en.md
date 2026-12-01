# Application Creation Workflow

This directory provides a general workflow for organizing application creation
before implementation, using pre-specification notes and a three-document set.

Human users should start with:

- [User guide](USER_GUIDE.en.md) · [English PDF](USER_GUIDE.en.pdf)

To give an AI the working context, have it read:

- [Procedure for the three-document set](three_key_documents_workflow.en.md)

Also consult the companion procedure for each stage's entry conditions,
checks, rework, rerun criteria, and stopping conditions:

- [Review and rework procedure](review_and_rework.en.md)
- [Review record template](templates/review_record.en.md) (optional if an existing report records the same information)

For post-generation checks, design documentation, and operational decisions, use:

- [Post-generation workflow](../docs/post_generation_workflow.en.md)

Then use the templates in `templates/` in the following order. Refer only to the
workflow copied into the user's workspace, not to workflow copies elsewhere.
Place application-specific specifications, implementation prompts, and source code
under a newly created directory for the target application.

```text
Understand pre-specification notes and the three-document set
  ↓
Request .txt in any format
  ↓
Requirements review
  ↓
Revise requirement.txt if needed
  ↓
Create the target application's directory
  ↓
Create pre-specification notes from the request .txt
  ↓
Three-document set
  ↓
Shared implementation constraints, if needed
  ↓
Implementation prompt
  ↓
Application implementation
  ↓
Create and check tests after code generation
  ↓
Implementation review
  ↓
Reflect changes in specifications if needed
  ↓
Implementation design contract
  ↓
Application design document
  ↓
Review the design document
  ↓
Check that changes are reflected in specifications
```

If the implementation needs correction, return upstream rather than starting
with downstream code changes.
If the upstream source is correct and only transcription or implementation is
wrong, verify that source and return to the relevant generation stage.
When a specification decision changes, apply corrections in this order:

```text
Report a mismatch with intent
  ↓
Revise pre-specification notes
  ↓
Revise the three-document set
  ↓
Revise the implementation prompt
  ↓
Revise code
```

## Prepare an English working copy

The distribution keeps English files alongside their Japanese originals. The
workflow's prompts and examples use standard names such as `requirement.txt`
and `three_key_documents_workflow.md`. To use them in English, run the following
from this README's directory. Set `workspace` to a **new** directory on your
machine. The commands create a separate copy with the English procedures and
templates available under their standard names.

```sh
workspace="$HOME/my-app-workspace"
mkdir "$workspace" && (
  cp -R ../app-generation-workflow ../docs ../seminars ../arch "$workspace/" || exit 1
  cp ../description.en.md "$workspace/" || exit 1
  cd "$workspace" || exit 1
  for source in app-generation-workflow/*.en.md \
                app-generation-workflow/templates/*.en.md \
                app-generation-workflow/templates/*.en.txt docs/*.en.md; do
    [ -f "$source" ] || continue
    extension=${source##*.}
    cp "$source" "${source%.en.*}.$extension" || exit 1
  done
)
```

In this working copy, follow the file names shown below. Keep your application's
own inputs and outputs in a separate application directory alongside the workflow.

## File Structure

```text
app-generation-workflow/
├─ README.md
├─ USER_GUIDE.md
├─ three_key_documents_workflow.md
├─ review_and_rework.md
└─ templates/
   ├─ requirement.txt
   ├─ source_memo.md
   ├─ source_memo_reverse_review.md
   ├─ 01_usecase_spec.md
   ├─ 02_ui_spec.md
   ├─ 03_business_spec.md
   ├─ implementation_constraints.md
   ├─ review_record.md
   └─ implementation_prompt.md
```

English template files:

- Requirements and notes: [request template](templates/requirement.en.txt), [pre-specification notes](templates/source_memo.en.md), [reverse-generation review notes](templates/source_memo_reverse_review.en.md)
- Three-document set: [use cases](templates/01_usecase_spec.en.md), [UI](templates/02_ui_spec.en.md), [business layer](templates/03_business_spec.en.md)
- Implementation: [shared constraints](templates/implementation_constraints.en.md), [implementation prompt](templates/implementation_prompt.en.md)
- Review: [stage review record](templates/review_record.en.md)

`requirement.txt` is a recommended template for organizing requests before
writing pre-specification notes. Requests may use any format, but this template
helps reduce unresolved questions.

Use `source_memo.md` when creating new pre-specification notes from a request `.txt`.
Use `source_memo_reverse_review.md` to reconstruct notes from an existing
implementation, a generated three-document set, or code. During reverse generation,
do not automatically make observed implementation behavior the official
specification. Separate observed behavior, behavior adopted as specification,
and possible bugs or items requiring confirmation.

`implementation_constraints.md` is an optional template for implementation
constraints shared across a split specification workflow. Keep it separate from
the three-document set and refer to it when creating implementation prompts.
Prompts must explicitly identify the target application's directory as the working directory.

`implementation_design_contract.md` records the correspondence between the
three-document set and implementation code after implementation review.
Do not establish this contract while major inconsistencies remain unresolved.

`app_design.md` records the overall application design after the implementation
design contract is created. Review consistency among the three-document set,
the contract, and the code before using it for subsequent decisions.

## Usage

For human users:

```text
Read USER_GUIDE.en.md.
```

To give an AI the working context:

```text
Read app-generation-workflow/three_key_documents_workflow.md.
```

`three_key_documents_workflow.md` is the authoritative procedure.


## Supporting material

| Topic | English material |
| --- | --- |
| Workflow in practice | [Background](../description.en.md), [AI usage guidance](../docs/ai_usage_guidance.en.md), [prompt examples](../docs/prompt_examples.en.md), [applications](../docs/workflow_applications.en.md), [review case studies](../docs/workflow_review_case_studies.en.md) |
| Implementation and testing | [Post-generation workflow](../docs/post_generation_workflow.en.md), [Copilot completion guide](../docs/copilot_completion_guide.en.pdf), [Qt development slides](../docs/qt_ai_workflow_slides.en.pdf), [Qt testing slides](../docs/qt_ai_test_workflow_slides.en.pdf) |
| Coordinating multiple AIs | [Teacher–Worker coordination](../docs/teacher_worker_coordination.en.md), [related concepts](../docs/related_concepts_for_teacher_worker_workflow.en.md), [loop engineering](../docs/teacher_worker_loop_engineering.en.md), [Coordinator diagram](../docs/teacher_worker_coordinator_concept.en.pdf), [rework loop diagram](../docs/app_generation_loop_engineering_concept.en.pdf) |
| Running the seminar | [Slides](../seminars/app-generation-workflow/seminar_slides.en.pdf), [outline](../seminars/app-generation-workflow/seminar.en.txt), [detailed agenda](../seminars/app-generation-workflow/seminar_detail.en.txt), [seminar plan](../seminars/app-generation-workflow/seminar_plan.en.md), [presenter notes](../seminars/app-generation-workflow/seminar_presenter_notes.en.txt) |
| Earlier seminar on AI and specifications | [Slides](../arch/seminar_slides.en.pdf), [companion guide](../arch/seminar_slides_guide.en.pdf) |
