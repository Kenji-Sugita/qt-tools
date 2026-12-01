---
genpdf:
  format: book
  title: Guide to Applying an AI Workflow Selectively in Waterfall Development
  subtitle: Make AI-assisted work reviewable without replacing existing phases
  author: SRA, Inc.
  version: 0.1.0
  date: 2026-06-18
  font_size: 12pt
  page_numbers: true
  copyright: 2026 SRA, Inc. All rights reserved.
  table:
    header_background: "#e8f1ff"
    header_color: "#1f2937"
    border_color: "#cbd5e1"
    border_width: "1px"
    stripe: true
    stripe_background: "#f8fafc"
    cell_padding: "0.45em 0.65em"
    font_size: "0.95em"
    compact: false
    align: left
    header_align: center
    cell_align: left
---

# Guide to Applying an AI Workflow Selectively in Waterfall Development

This document explains how to apply an AI-assisted app generation workflow to selected parts of an existing waterfall development process.

The goal is not to replace waterfall.
The goal is to retain the existing framework of requirements definition, design, implementation, testing, approval, and change control while breaking only the AI-assisted work into reviewable intermediate artifacts.

## Table of Contents

1. Introduction
2. Guiding Principle: Keep the Existing Waterfall Process
3. How to Apply the Workflow Selectively in Waterfall Development
4. The Role of This Workflow
5. Where the Workflow Fits
6. Basic Workflow
7. How the Artifacts Map to One Another
8. Selective Application by Phase
9. Review and Approval
10. Traceability
11. Applying the Workflow to Large-Scale Systems
12. What to Avoid
13. How to Introduce the Workflow
14. Summary

<div class="page-break"></div>

## 1. Introduction

AI can fill in ambiguities in requirements and designs with plausible details.
When using AI in waterfall development, therefore, do not adopt its output as an official deliverable as-is.

This guide takes the following approach to using AI.

- Keep the existing phases intact.
- Preserve the official deliverables.
- Define a small scope for the AI-assisted work.
- Break AI output into intermediate artifacts such as pre-specification notes, the three-specification set, and implementation prompts.
- Review the intermediate artifacts before incorporating their contents into existing deliverables.

This guide is for people involved in requirements definition, design, implementation, testing, review, or quality management in waterfall development.

<div class="page-break"></div>

## 2. Guiding Principle: Keep the Existing Waterfall Process

This workflow does not replace the waterfall process as a whole.
It supplements the existing process by putting only the AI-assisted work into a form that is easy to review.

| Principle | Details |
| --- | --- |
| Preserve official deliverables | Continue to manage requirements definition documents, high-level design documents, detailed design documents, and test specifications as usual |
| Follow the approval process | Have people review AI-generated artifacts before making them official, then put them through the existing approval process |
| Maintain change control | Follow the existing change control process for specification, design, and code changes |
| Apply the workflow in small units | Apply it to individual screens, features, or use cases, rather than to the whole system |
| Prevent AI from making provisional decisions | Keep open issues open and do not let AI resolve them on its own |

The basic approach is as follows.

```text
Keep the existing phases.
Break only the AI-assisted work into reviewable intermediate artifacts.
Require human review and approval before incorporating the results into official deliverables.
```

<div class="page-break"></div>

## 3. How to Apply the Workflow Selectively in Waterfall Development

Waterfall development has clearly defined phases and deliverables.
Use parts of existing deliverables as inputs and apply the AI workflow to a limited scope, rather than applying it to an entire phase at once.

!dot{scale=0.85}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.05, nodesep=0.45, ranksep=0.65];
  node [shape=box, style="rounded,filled", fillcolor="#eef2ff", color="#4f46e5", fontname="Hiragino Sans", fontsize=15, margin="0.16,0.10"];
  edge [color="#333333", arrowsize=0.7, fontname="Hiragino Sans", fontsize=12];

  Wf [label="Existing waterfall\ndeliverables"];
  Pick [label="Isolate the\ntarget feature"];
  Ai [label="Apply the AI\nworkflow selectively"];
  Review [label="Review"];
  Formal [label="Incorporate into\nofficial deliverables"];

  Wf -> Pick -> Ai -> Review -> Formal;
}
```

Smaller units are easier to work with.

| Unit of application | Examples | Best suited to |
| --- | --- | --- |
| Screen | Registration screen, search screen, confirmation dialog | Organizing UI specifications, interaction flows, and display conditions |
| Feature | Fee calculation, input validation, save operation | Organizing business rules, boundary values, and exception conditions |
| Use case | Submit a request, approve a request, cancel a request | Clarifying user goals and scenarios |
| Change | Modifying an existing feature, addressing an incident | Checking the scope of impact, existing behavior, and how changes are reflected in the specifications |

<div class="page-break"></div>

## 4. The Role of This Workflow

This workflow does not give AI free rein to write code.
It is a document-driven AI harness that organizes AI inputs and outputs into stages so people can review them.

The main intermediate artifacts are as follows.

| Intermediate artifact | Role | How it is used in waterfall development |
| --- | --- | --- |
| Pre-specification notes | Organize requirements, assumptions, open issues, and points to verify | Working notes prepared before the specification is formalized |
| Three-specification set | Divide the specification into a use case (UC) specification, UI specification, and business-layer specification | Supporting material for design documents and for identifying what to test |
| Implementation prompt | Give AI the implementation scope, constraints, and reference specifications | Input for AI generation or implementation assistance |
| Review results | Identify inconsistencies, open issues, assumptions, and implementation outside the specification | A record of checks performed before incorporating the results into official deliverables |

Making these roles clear helps prevent AI-generated artifacts from being mistaken for official deliverables.

<div class="page-break"></div>

## 5. Where the Workflow Fits

The following situations lend themselves to selective application in waterfall development.

| Situation | How to use the workflow |
| --- | --- |
| Organizing specifications after requirements definition | Use the requirements definition document to create pre-specification notes for the target feature, then review them |
| Drafting a UI specification for review | Draft a UI specification for an individual screen and check for gaps in inputs, display behavior, interactions, and states |
| Supporting detailed design | Draft a business-layer specification and organize validation, calculations, state changes, and exception conditions |
| Understanding existing code | Use the source code to create pre-specification notes for reviewing the behavior inferred from the code, and separate current behavior from potential bugs |
| Porting or reimplementing | Use existing specifications or code to create pre-specification notes for porting or reimplementation, and distinguish specifications to retain from constraints to change |

Start with an area that has clear deliverables, a limited scope of impact, and an available reviewer.

### 5.1 Organizing Specifications After Requirements Definition

Requirements definition documents, meeting minutes, and requirements notes describe goals, users, inputs, outputs, and constraints.
They often also contain implicit assumptions, open issues, and explanations that depend on the author's understanding.
Pre-specification notes help separate these elements into a form AI can process and people can review.

This is a good point to apply the workflow because much of the source material is already available, and any gaps or ambiguities can still be addressed before detailed design and implementation begin.
Limit this stage to creating and reviewing pre-specification notes.
The deliverable at this stage is the pre-specification notes. The three-specification set and implementation prompts are outside its scope.

Follow these steps.

1. Select the target feature from the requirements definition document or meeting minutes.
2. Extract the target feature's goals, users, inputs, outputs, and constraints.
3. Create the pre-specification notes.
4. Separate open issues, points that AI may have inferred, and questions that need answers.
5. Have the people responsible for requirements definition, business operations, and design review the notes.
6. Decide whether to accept the pre-specification notes or send the work back to requirements definition.
7. Incorporate only approved content into the official requirements definition document or the inputs for the next phase.

In the existing process, accept the pre-specification notes as supporting material for requirements review, not as official requirements.
Treat AI-suggested additions as proposals until the requirements review approves them as official requirements.
Use only pre-specification notes accepted in review as input to the next phase.

The benefits below are expected rather than measured on actual projects. When applying the workflow, record and evaluate preparation time, review effort, gaps found, and the impact on later phases.

- Identify ambiguous requirements early.
- Identify gaps that AI might fill in on its own before that happens.
- Make it easier to reduce rework in later phases.
- Make it easier to organize points that need confirmation in the requirements definition document.
- Make it easier to organize the checks needed before moving to the next phase.

If many issues remain open, return to requirements definition review before proceeding to the next phase.
Stopping here is the right course of action because it keeps ambiguous requirements from reaching the next phase.

### 5.2 Drafting a UI Specification for Review

Of the three specifications, the UI specification is particularly well suited to describing screens and interactions.
It lets you organize input fields, buttons, displayed information, error messages, and state changes by screen.

This is a good fit because reviewers can inspect the UI readily, and individual screens provide a natural way to define the scope.
In UI implementations using Qt or similar frameworks, screen specifications also directly inform the implementation structure and tests.
Limit this stage to drafting and reviewing the UI specification.
There is no need to complete the full three-specification set.
Instruct AI to draft only the UI specification.
If a UC specification or business-layer specification is needed, record that as a point to confirm and leave its creation for a later stage.

Follow these steps.

1. Select the target screen.
2. Use the screen design document, mockups, existing screens, and operating instructions as inputs.
3. Instruct AI to draft only the UI specification.
4. If a UC specification already exists, check that the draft matches the user's interaction flow.
5. If a business-layer specification already exists, check whether any business logic has been embedded in the screen.
6. Record any points that need to be checked against the UC specification or the business-layer specification.
7. Incorporate the results into the screen design document or screen review materials.

In the existing process, accept the UI specification as a draft of the screen design document or as supporting material for the screen review.
Finalize screen transitions, input constraints, display conditions, and error messages in the usual screen design review.
The deliverable at this stage is a draft UI specification. Do not treat it as the completed three-specification set.

The benefits below are expected rather than measured on actual projects. When applying the workflow, record and evaluate preparation time, review effort, gaps found, and the impact on later phases.

- Make it easier to distinguish screen components from business rules where the two are mixed.
- Make it easier to spot missing input error handling, initial states, button states, and display conditions.
- Make it easier to use the specification as input for later UI implementation and UI testing.
- Make it easier to identify additional checks for the screen design review.

Avoid finalizing the specification based solely on what is visible on the screen.
Verify conditions that the screen alone cannot reveal, such as permissions, initial values, when controls are disabled, what appears when an error occurs, and what state the screen enters during communication or after a save fails.

### 5.3 Supporting Detailed Design

Detailed design involves calculations, validation, state changes, save conditions, and exception handling.
A business-layer specification lets you describe these processing rules independently of the screen.

This is a good fit because AI can readily turn the processing conditions needed for detailed design into tables or lists that people can review.
Boundary values and failure cases in particular are easier to use in implementation and testing when the specification states them explicitly.
Limit this stage to drafting and reviewing the business-layer specification.
Do not create implementation prompts or test specifications at this stage.
Instruct AI to draft only the business-layer specification.
Record any points that need to be checked against the UC or UI specification.

Follow these steps.

1. Select the target operation.
2. Organize its inputs, outputs, preconditions, and postconditions.
3. Instruct AI to draft only the business-layer specification.
4. Review normal cases, failure cases, boundary values, and state changes.
5. Record any points that need to be checked against the UC or UI specification.
6. Incorporate only the content accepted in review into the detailed design document or processing specification.

In the existing process, accept the business-layer specification as supporting material for the detailed design document.
Obtain approval in the design review before incorporating the material into the official processing specification.
The deliverable at this stage is a draft business-layer specification. Do not treat it as a completed implementation prompt or test specification.

The benefits below are expected rather than measured on actual projects. When applying the workflow, record and evaluate preparation time, review effort, gaps found, and the impact on later phases.

- Make it easier to separate UI responsibilities from business logic.
- Make it easier to organize the points to verify when preparing later implementation instructions.
- Make it easier to identify what to cover when designing unit tests later.
- Make it easier to spot gaps and inconsistencies in the detailed design document.

Pay particular attention to rounding, negative numbers, zero records, empty values, upper and lower limits, date boundaries, currencies, unit conversions, and permission conditions.
AI may fill in these details with plausible assumptions, so check whether the specification states them explicitly.

### 5.4 Understanding Existing Code

You can create pre-specification notes from existing code to review the behavior inferred from it. These notes document the current implementation for review and do not serve as an official specification.
They help people understand the current implementation.
Keep in mind that the current implementation may contain bugs, workarounds, incidental behavior, and outdated specifications.

This workflow treats existing code as another kind of requirements input.
The input consists of facts recorded in the implementation rather than requirements written by people.
Just as you create pre-specification notes before turning a requirements `.txt` file into the three-specification set, first use the existing code to create notes on the current implementation for review.

This is a good fit because existing code provides concrete examples of how the software works, making it easier for AI to summarize its structure.
However, what the code shows and what is correct according to the specification are separate questions.
Limit this stage to creating and reviewing pre-specification notes that document the current implementation based on the code.
Incorporate the results into existing specifications or change design documents in a later phase, after this review.
Instruct AI to create only the pre-specification notes for reviewing the behavior inferred from the code.
Do not generate the three-specification set directly from the existing code.
First create the pre-specification notes and distinguish current behavior, behavior to consider adopting, potential bugs, and points to verify.
AI cannot determine the intended specification from code alone, so identify any inferences as such.

!dot{scale=0.78}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.05, nodesep=0.45, ranksep=0.65];
  node [shape=box, style="rounded,filled", fillcolor="#f8fafc", color="#64748b", fontname="Hiragino Sans", fontsize=13, margin="0.13,0.08"];
  edge [color="#333333", arrowsize=0.7, fontname="Hiragino Sans", fontsize=11];

  Code [label="Existing code\nScreens and tests\nDesign documents and incident reports"];
  Memo [label="Pre-specification notes\nfor reviewing inferred behavior"];
  Review [label="Review"];
  Survey [label="Decide whether to accept\nas findings on the current system"];
  Next [label="Pass points to verify\nto later phases"];

  Code -> Memo -> Review -> Survey -> Next;
}
```

Follow these steps.

1. Define the scope of the code to examine.
2. Gather the relevant screens, tests, design documents, and incident reports.
3. Instruct AI to create only the pre-specification notes for reviewing the behavior inferred from the code.
4. Separate behavior evident in the current implementation, behavior worth considering for adoption, potential bugs, points to verify, and AI inferences.
5. Have subject matter experts, maintainers, and designers review the notes.
6. Decide whether to accept the notes as findings on the current system or send them back for further investigation.

In the existing process, accept the results as findings on the current system, not as an official specification.
Distinguish behavior to consider adopting, behavior to consider correcting, and behavior that needs further investigation, then pass the findings to the subsequent review or change control process.

The benefits below are expected rather than measured on actual projects. When applying the workflow, record and evaluate preparation time, review effort, gaps found, and the impact on later phases.

- Make it easier to understand existing code that only a few people know well.
- Make it easier to spot discrepancies between specifications and implementation.
- Help clarify assumptions before maintenance or modifications.
- Make it easier to organize input materials for later porting or reimplementation.

Always distinguish between “this is how the current implementation behaves” and “this is correct according to the specification.”
To avoid turning bugs into requirements, explicitly flag potential bugs and points to verify in the results.

### 5.5 Porting and Reimplementation

When porting or reimplementing software, it is important to distill the original code and screens into specifications instead of copying them as they are.
Even if the three-specification set will eventually serve as an intermediate representation, first use pre-specification notes for porting and reimplementation to distinguish the specifications to retain, the constraints to change, and the behaviors to retire.

This workflow is easy to apply because porting and reimplementation often aim to implement the same specification in a different form, making it particularly valuable to separate the specification from the implementation technology.
This stage ends with drafting and reviewing the pre-specification notes for porting and reimplementation.
Do not create the three-specification set or implementation prompts at this stage.

Follow these steps.

1. Select the functionality to port.
2. Gather the existing specifications, code, screens, and tests.
3. Instruct the AI to draft only the pre-specification notes for porting and reimplementation.
4. Distinguish the specifications to retain, the constraints to change, the candidates for retirement, and the items to verify in the target environment.
5. Distinguish constraints inherited from the original implementation from those to be established in the target environment.
6. Decide whether to accept the pre-specification notes for porting and reimplementation or send them back for further investigation.

In the existing process, accept the pre-specification notes for porting and reimplementation as supporting material for porting design or reimplementation planning.
If a later stage produces a three-specification set or design documents for the target environment, use the results of this review as input.

The following are expected benefits. They are not measurements from actual projects. When applying the workflow, record and evaluate preparation time, review effort, gaps identified, and effects on later stages.

- The structure of the original implementation is less likely to dictate the new design.
- It is easier to organize the items that need verification when designing for the target environment.
- It is easier to preserve the specification even when the language or UI technology changes.
- It is easier to distinguish what to port from what to leave behind.

Also check that bugs, incompatible specifications, and retired specifications from the original implementation are not carried over.
In later stages, distinguish between the parts of the target system with a UI and those without one. Use the three-specification set for the parts with a UI and a separate specification method for libraries without a UI.

<div class="page-break"></div>

## 6. Basic Workflow

Use existing waterfall deliverables as inputs and apply the workflow selectively as shown below.
This workflow is common to all the scenarios in Chapter 5.
It does not assume that work will proceed to creating implementation prompts or generating code.
Decide which intermediate artifact to produce for each scenario.

!dot{scale=0.78}
```dot
digraph G {
  graph [rankdir=TB, bgcolor="transparent", margin=0.05, nodesep=0.35, ranksep=0.45];
  node [shape=box, style="rounded,filled", fillcolor="#f8fafc", color="#64748b", fontname="Hiragino Sans", fontsize=15, margin="0.15,0.09"];
  edge [color="#333333", arrowsize=0.7, fontname="Hiragino Sans", fontsize=12];

  Input [label="Existing deliverables"];
  Pick [label="Select the\nscope"];
  Decide [label="Decide which intermediate\nartifact to produce"];
  Draft [label="Ask the AI only\nto prepare a draft"];
  Split [label="Separate open issues, inferences,\nand items to verify"];
  Review [label="Review"];
  Accept [label="Decide whether\nto accept"];
  Next [label="Use as input for\nlater stages"];

  Input -> Pick -> Decide -> Draft -> Split -> Review -> Accept -> Next;
}
```

The table shows examples of intermediate artifacts to produce.

| Scenario | Intermediate artifact produced at this stage |
| --- | --- |
| Organizing specifications after requirements definition | Pre-specification notes |
| Preparing an initial UI specification | Draft UI specification |
| Supporting detailed design | Draft business layer specification |
| Understanding existing code | Pre-specification notes for reverse-generation review |
| Porting and reimplementation | Pre-specification notes for porting and reimplementation |

If the review uncovers gaps or inconsistencies, return to the existing input deliverables or the intermediate artifact before proceeding.
Use intermediate artifacts accepted in review as inputs to later stages that produce requirements documents, design documents, three-specification sets, implementation prompts, or test specifications.
The workflow in this chapter does not necessarily produce those deliverables directly.

<div class="page-break"></div>

## 7. How the Deliverables Correspond

The outputs of the AI workflow do not replace formal deliverables.
Each intermediate artifact is supporting material that makes existing waterfall deliverables easier to review. Treat it as an intermediate artifact until its contents are incorporated into a formal deliverable.
The table covers only the intermediate artifacts produced through the selective application described in Chapter 5.
Implementation prompts, code generation, and test specification development belong to later stages and are outside the scope of the table.

| Scenario | Existing deliverables used as input | Intermediate artifact produced | Role in the existing process |
| --- | --- | --- | --- |
| Organizing specifications after requirements definition | Requirements document, meeting minutes, requirements notes | Pre-specification notes | Supporting material for requirements review |
| Preparing an initial UI specification | Screen design documents, screen mockups, existing screens | Draft UI specification | Supporting material for screen design review |
| Supporting detailed design | Detailed design documents, processing specifications, business rules | Draft business layer specification | Supporting material for detailed design review |
| Understanding existing code | Existing code, screens, tests, design documents | Pre-specification notes for reverse-generation review | Material for assessing the current system |
| Porting and reimplementation | Existing specifications, code, screens, tests | Pre-specification notes for porting and reimplementation | Supporting material for porting design and reimplementation planning |

After the review, a person decides whether to incorporate the contents into formal deliverables.

<div class="page-break"></div>

## 8. Selective Application by Stage

The table shows how to apply the workflow selectively at each stage.
This chapter covers only the scenarios that produce the intermediate artifacts described in Chapter 5.

| Stage | How to apply the workflow selectively | Output at this stage | Points to watch |
| --- | --- | --- | --- |
| After requirements definition | Identify gaps in requirements, open issues, and items to verify from the requirements document and meeting minutes | Pre-specification notes | Review the contents before treating them as formal requirements |
| Basic design | Use screen designs and mockups to document inputs, displays, actions, and states | Draft UI specification | Do not produce the full three-specification set at this stage |
| Detailed design | Use processing specifications and business rules to document validation, calculations, state changes, and exception conditions | Draft business layer specification | Do not create implementation prompts or test specifications |
| Maintenance and investigation | Use the existing code to distinguish current behavior, candidates for adoption, potential bugs, and items to verify | Pre-specification notes for reverse-generation review | Do not codify bugs as specifications |
| Preparation for porting and reimplementation | Use existing specifications and code to distinguish specifications to retain, constraints to change, and candidates for retirement | Pre-specification notes for porting and reimplementation | Do not carry over bugs or retired specifications from the original implementation |

The application varies by stage, but the same principle applies throughout.
AI outputs require review, and formal adoption requires human judgment.
This chapter does not cover direct application to implementation, unit testing, or integration testing.
Those later stages proceed using reviewed intermediate artifacts as inputs.

<div class="page-break"></div>

## 9. Review and Approval

When incorporating an AI workflow into waterfall development, define how review and approval work.
The review covers the intermediate artifacts produced in Chapter 5.
Approval determines whether an artifact can be used as input for a later stage. It does not directly promote the artifact to a formal deliverable.

Check the following during review.

- Is the artifact consistent with the original requirements and design?
- Has the AI filled any gaps with inferred specifications?
- Are there any outstanding issues?
- Are there any changes that should go through the existing change management process?
- Is the level of detail appropriate for use as input to a later stage?
- Has the AI produced any artifacts outside the requested scope?
- Have any bugs or incidental behaviors been codified as specifications?

The table shows how to treat each artifact before and after approval.

| Artifact | Before approval | After approval |
| --- | --- | --- |
| Pre-specification notes | Working notes for requirements review | Potential input to the requirements document or the next stage |
| Draft UI specification | Draft for screen design review | Potential input to screen design documents or the next stage |
| Draft business layer specification | Draft for detailed design review | Potential input to detailed design documents or processing specifications |
| Pre-specification notes for reverse-generation review | Notes for understanding the current system | Material for assessing the current system and potential input to further investigation or evaluation of changes |
| Pre-specification notes for porting and reimplementation | Working notes for porting preparation | Potential input to porting design, reimplementation planning, or later development of a three-specification set |

Approved intermediate artifacts are still distinct from formal deliverables.
To incorporate their contents into formal deliverables, follow the established requirements review, design review, and change management procedures.

<div class="page-break"></div>

## 10. Traceability

In waterfall development, it is important to trace how requirements, design, implementation, and testing correspond.
When applying the AI workflow selectively, make it possible to trace the sources and review results of intermediate artifacts.
This chapter does not assume traceability through to implementation prompts, code, or test cases.
If those artifacts are created in later stages, establish traceability for them separately.

!dot{scale=0.82}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.05, nodesep=0.42, ranksep=0.55];
  node [shape=box, style="rounded,filled", fillcolor="#ecfeff", color="#0891b2", fontname="Hiragino Sans", fontsize=14, margin="0.14,0.09"];
  edge [color="#333333", arrowsize=0.7, fontname="Hiragino Sans", fontsize=11];

  Input [label="Existing deliverables"];
  Scope [label="Scope"];
  Artifact [label="Intermediate artifact"];
  Review [label="Review results"];
  Next [label="Potential input for\nlater stages"];

  Input -> Scope -> Artifact -> Review -> Next;
}
```

At a minimum, make it possible to trace the following.

- Which existing deliverables served as inputs?
- What scope did the workflow cover?
- Which intermediate artifact was produced?
- What did the AI infer, what remains open, and what needs verification?
- Which items were accepted in review, and which were sent back?
- What are the potential inputs to pass to later stages?
- If the contents are incorporated into formal deliverables, which established review or change management process applies?

Without this traceability, it becomes unclear which existing deliverables and scope underlie each intermediate artifact.

<div class="page-break"></div>

## 11. Applying the Workflow to Large Systems

For large systems, do not apply the workflow to the entire system at once.
Divide the system into units such as subsystems, groups of screens, features, or areas of existing code, and decide which intermediate artifacts to produce for each unit.
The purpose of defining these units is to keep AI outputs small enough to review.
If a unit is too large, divide it further.

| Basis for division | Examples | Example intermediate artifacts | Points to watch |
| --- | --- | --- | --- |
| Subsystem | Requests, approvals, aggregation, administration | Pre-specification notes | Clarify boundaries and responsibilities |
| Group of screens | Registration, search, administration | Draft UI specification | Check state transitions between screens |
| Use case | Submit a request, approve, cancel | Pre-specification notes, with a draft UI specification if needed | Include exception flows |
| Business function | Calculation, validation, authorization checks | Draft business layer specification | Check boundary values and error cases |
| Area of existing code | Existing modules, existing screens | Pre-specification notes for reverse-generation review | Do not codify bugs as specifications |
| Functionality without a UI | Libraries, APIs, batch processing | Outside the scope of this workflow. Use a separate method. | Consider header definitions, VDM-SL, or similar approaches |

For parts of the system with a UI, a later stage may produce a three-specification set.
In the selective application covered here, first produce and review the intermediate artifacts for each defined scope.
Libraries and APIs without a UI fall outside the main scope of this workflow. Consider separate methods such as header definitions, preconditions, postconditions, invariants, or VDM-SL.

<div class="page-break"></div>

## 12. What to Avoid

Avoid the following when using the AI workflow in waterfall development.

| What to avoid | Problem |
| --- | --- |
| Turning an AI-generated intermediate artifact directly into a formal deliverable | Errors, inferences, and open issues become formalized |
| Having the AI settle open issues | Provisional decisions enter intermediate artifacts or formal deliverables |
| Having the AI produce artifacts outside the requested scope | The review scope breaks down and the application is no longer selective |
| Incorporating an intermediate artifact into a formal deliverable without review | AI inferences and open issues enter the formal deliverable |
| Bypassing existing change management | Requirements, design, implementation, and testing fall out of alignment |
| Producing a single intermediate artifact for an overly broad scope | The resulting artifact is too large to review |
| Codifying bugs identified in existing code as specifications | Incorrect current behavior is passed to later stages |

The more you use AI, the more important it becomes to divide the work into units that are easy to review.

<div class="page-break"></div>

## 13. Rolling Out the Workflow

Start with a small scope.
Choose a small area and expand gradually as you assess benefits and problems.

The recommended approach is as follows.

1. Choose one scenario for selective application.
2. Define a small scope.
3. Gather the existing deliverables to use as inputs.
4. Choose one intermediate artifact to produce.
5. Instruct the AI to draft only that intermediate artifact.
6. Distinguish open issues, AI inferences, and items to verify.
7. Decide through review whether to accept the artifact.
8. Check whether it can serve as input to a later stage.
9. Record successes, failures, and points to check in review.
10. Expand the scope gradually.

Early in the rollout, give more weight to whether review became easier, whether specification gaps surfaced, and whether the links to existing deliverables became easier to trace than to generation speed.
Also check whether the AI produced any artifacts outside the requested scope, whether the result is suitable as input to a later stage, and whether the review effort is manageable.

<div class="page-break"></div>

## 14. Summary

The AI workflow can be applied selectively in waterfall development.

Preserving the existing process is essential.
Keep the requirements documents, design documents, test specifications, approvals, and change management in place, and organize only the work that uses AI into intermediate artifacts that people can review.

Use this workflow for the following purposes.

- Organize existing deliverables into intermediate artifacts that AI can process and people can review easily.
- Make AI inferences, open issues, and items to verify visible.
- Keep the AI from producing artifacts outside the requested scope.
- Decide through review whether to accept intermediate artifacts.
- Identify potential inputs to later stages.
- For large systems, divide the scope into units small enough to review.

The conclusion is as follows.

```text
Keep the waterfall process in place.
Apply the harness only to the parts that use AI.
Review the intermediate artifacts the AI produces. Follow the established procedures when incorporating their contents into formal deliverables.
```
