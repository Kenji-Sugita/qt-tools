---
genpdf:
  format: book
  title: |-
    Resolve Open Questions
    Before Execution
  subtitle: A Specification-First Approach to Using AI
  author: Human-in-the-loop
  date: 2026-08-27
  page_numbers: true
  font_size: 10.5
  table:
    header_background: "#163a5f"
    header_color: "#ffffff"
    border_color: "#b8c7d6"
---

<!-- page -->
!toc

<div class="page-break"></div>

<!-- page -->
# 1. Introduction

When you ask AI to do work and let it start immediately, it fills in missing conditions by making assumptions. This is convenient, but if those assumptions differ from your goals or constraints, the result may look plausible while failing to meet your expectations.

This guide describes how to **identify open questions before execution, settle the specifications through human judgment, and only then let AI act**. It is more than a guide to writing prompts. It is a work process for using AI as a partner that helps organize specifications, compare options, execute tasks, and verify results.

## Intended Readers and Applications

This approach is particularly useful in the following situations.

| Situation | Why this approach helps |
| --- | --- |
| The request is ambiguous or has many assumptions | AI's assumptions can be identified before execution |
| Work includes research, design, implementation, or documentation | Decisions can be carried from one stage to the next |
| Errors would require substantial rework | Early clarification reduces divergence in direction |
| Multiple stakeholders are involved | Decisions can be shared as specifications |

For simple summaries, short rewrites, and low-risk experiments, however, the entire process is unnecessary. Adapt it to the scale of the task and the cost of failure.

!callout{type=important title=Main conclusion}
  Instead of asking AI to guess the right answer, ask it to identify open questions, then make the necessary decisions yourself before execution. This is the basis for reducing variation in results.

<div class="page-break"></div>

<!-- page -->
# 2. Why Clarification Before Execution Matters

## AI fills gaps with assumptions

A request such as "Create a user guide" leaves the intended readers, depth of explanation, output format, reference materials, publication scope, and verification methods undecided. AI makes assumptions about these factors and proceeds.

Assumptions are not always bad. But the more important assumptions you leave to AI, the later corrections will occur and the harder it will be to trace their causes.

## Roles of Humans and AI

| Responsibility | Main role |
| --- | --- |
| Human | Goals, priorities, unacceptable conditions, and final decisions |
| AI | Organizing issues, identifying open questions, presenting options and impacts, drafting, and supporting reviews |
| Objective verification | Tests, comparison with source material, numerical checks, visual inspection, and so on |

AI is good at expanding the range of options and reducing overlooked considerations. However, people who understand the user or organization should decide what to prioritize and which risks to accept.

!callout{type=note title=An important distinction}
  The aim is not to prevent AI from making assumptions. It is to clarify what AI may assume and what humans must decide.

<div class="page-break"></div>

<!-- page -->
# 3. Overview of the Approach

Repeat the following cycle at each stage as needed.

!mermaid{scale=0.65}
```mermaid
flowchart TD
  A([Goals and materials]) --> B[Draft a prompt]
  B --> C[Identify open questions]
  C --> D[Present options, recommendations and impacts]
  D --> E[Human decides and answers]
  E --> F[Review answers and prompt]
  F --> G[Execute]
  G --> H[Verify deliverables]
  H -->|Revise or next stage| B
  H -->|Completion criteria met| I([Done])
```

<div class="page-break"></div>

<!-- page -->
## Deliverables at Each Stage

| Stage | Tangible deliverable | Criteria for proceeding |
| --- | --- | --- |
| Requirements | Draft goals, assumptions, constraints, and deliverables | Scope of the request can be explained |
| Identify open questions | List of issues requiring decisions | Their importance is understood |
| Decision | Answers, reasons for choices, assumptions | Important issues have been decided |
| Review | Identified gaps, contradictions, and risks | Agreement that execution can proceed |
| Execution and verification | Deliverables and verification results | Completion criteria are met |

In this process, the prompt itself is a deliverable. Treating it as a specification that can be reviewed before execution makes it easier to trace why a particular result was produced.

<div class="page-break"></div>

<!-- page -->
# 4. Practical Steps

## 4.1 Draft a Prompt

You need not write complete instructions from the outset. First give AI the request and materials and ask it to draft the execution prompt. Have it organize the goals, assumptions, constraints, deliverables, and verification methods separately.

## 4.2 Identify Open Questions

Next, ask AI to list matters that affect execution but have not yet been decided. Rather than simply listing questions, have it indicate their importance and the assumptions it would make if they remained unanswered.

## 4.3 Examine Options and Impacts

For each open question, ask for two or three options, their advantages and disadvantages, suitable conditions, a recommendation, and its rationale. This helps the decision-maker evaluate the choices and preserves the basis for comparison.

## 4.4 Have Humans Answer and Review

Humans may accept the recommendation or provide their own answer. After answering, ask AI to review the answers against goals and constraints for gaps and contradictions. Add answers if needed and finalize the execution prompt.

## 4.5 Execute and Verify Deliverables

Execute the finalized prompt. Do not rely solely on AI's self-assessment. Verify the deliverable with suitable methods such as testing, comparison with source material, calculation, or visual inspection.

<div class="page-break"></div>

<!-- page -->
# 5. Designing Open Questions and Decisions

Treating all open questions as equally important increases the burden of clarification. Classify them according to the need for a decision and how easily it can be changed.

| Category | Examples | Treatment |
| --- | --- | --- |
| Humans must decide | Budget, publication scope, legal compliance and safety, priorities | Obtain explicit answers before execution |
| AI defaults are acceptable | Common formatting, minor wording | Record recommended defaults and assumptions, then proceed |
| Easy to change later | Heading order, colors, details of wording | Decide provisionally and adjust in review |
| Additional information needed | Actual user circumstances, consistency with existing specifications | Identify the information source or reviewer |

## A Format for Comparing Options

| Item | Option A | Option B | Recommendation and reason |
| --- | --- | --- | --- |
| Intended readers | Mainly beginners | Mainly experienced users | Beginners, allowing explanations of terminology |
| Depth | Overview only | Include steps and templates | Latter, for greater reusability |
| Verification | AI review only | AI review plus objective checks | Latter, to reduce oversights |

!callout{type=important title=Beware of anchoring}
  Presenting AI's recommendation first may bias human judgment. Show multiple options and trade-offs, not just the recommendation, and allow a free-form answer that rejects all the proposed options.

<div class="page-break"></div>

<!-- page -->
# 6. Repeat at Each Stage

This approach is not intended for one-time use. Open questions change as work progresses. Carry conditions established during research into design, then reconfirm the specifications decided in design during implementation, testing, and documentation.

!mermaid{scale=0.62}
```mermaid
flowchart LR
  R[Research] --> S[Design]
  S --> I[Implementation]
  I --> T[Testing]
  T --> D[Documentation]
  R -.Check specifications.-> R
  S -.Check specifications.-> S
  I -.Check specifications.-> I
  T -.Check specifications.-> T
  D -.Check specifications.-> D
```

## Examples of Checks by Stage

| Stage | Main open questions | Objective verification |
| --- | --- | --- |
| Research | Sources, scope, freshness | Verify sources and coverage |
| Design | Goals, users, constraints, priorities | Requirements traceability, review |
| Implementation | Scope of change, compatibility, exception handling | Build, tests, diff review |
| Testing | Acceptance criteria, boundary values, target environments | Automated tests, reproduction steps |
| Documentation | Readers, terminology, publication scope, maintenance responsibilities | Source comparison, visual check, user review |

The key is to carry the answers from the previous stage forward as assumptions while identifying what must be decided anew in the current stage.

<div class="page-break"></div>

<!-- page -->
# 7. Bring Deliverables to Completion

Simply asking AI to review something is not enough. When the creator and reviewer are the same AI, they may share assumptions and blind spots. Combine AI review with independent checks appropriate to the deliverable.

## Examples of Verification Methods

| Deliverable | What AI review checks | Objective verification |
| --- | --- | --- |
| Research report | Logical leaps, missing issues | Verify sources, dates, and quoted passages |
| Design document | Inconsistency with requirements, missing exceptions | Requirements traceability, stakeholder review |
| Program | Readability, unexpected effects | Build, static analysis, tests |
| User guide | Readability, structure, terminology | Source comparison, visual checks on screen or in print |

## Decide Completion Criteria in Advance

Iteration needs completion criteria. Examples include satisfying mandatory requirements, having no major open questions, passing defined tests, and being understandable to the intended readers.

!callout{type=note title=Agreement rather than perfection}
  To avoid endless revisions, agree on acceptable quality and who will judge completion before execution.

<div class="page-break"></div>

<!-- page -->
# 8. Adapt the Approach to the Task

Applying the full cycle to every request can make work slower. Use the following guidelines to lighten or deepen the process.

| Task characteristics | Recommended approach |
| --- | --- |
| Short and easy to redo if it fails | Execute directly and check the result |
| Goal is clear but format is undecided | Identify and answer open questions |
| Multiple constraints or stakeholders | Use the full cycle and record decisions |
| Involves safety, cost, legal matters, or external publication | Require explicit human approval and objective verification |

## A Lightweight Cycle

For simple tasks, three steps are sufficient.

1. Briefly state the request and expected deliverable.
2. Have AI clarify only major open questions.
3. Check the result against the goal.

What matters is not the number of steps, but ensuring that decisions with a major effect on the result do not remain mere assumptions.

<div class="page-break"></div>

<!-- page -->
# 9. Ready-to-Use Prompt Templates

## Identify Open Questions

```text
Draft an execution prompt based on the following request and materials.
Before doing so, organize the goals, assumptions, constraints,
deliverables, and verification methods. Identify open questions that
could substantially affect the result.

Classify them as "human answer required," "safe to assume,"
or "easy to change later."
```

## Present Options and Recommendations

```text
For each open question, present the following:
- What needs to be decided
- Two or three options
- Advantages, disadvantages, and suitable conditions for each option
- Your recommendation and its rationale
- Additional information needed to make the decision
- A free-form answer if none of the options is acceptable

For low-priority matters that can safely be assumed, state defaults
and assumptions.
```

## Review Answers and Deliverables

```text
Review the following answers and execution prompt against the goals,
constraints, deliverables, and verification methods.
List gaps, contradictions, ambiguities, and risks in order of importance
and suggest corrections.
Do not change decisions that have already been made without permission.
Clearly ask about issues that require additional decisions.
```

<div class="page-break"></div>

<!-- page -->
# 10. Summary

A specification-first approach to AI avoids overreliance on AI's capabilities while reducing the burden on humans of organizing everything alone.

There are five key points.

1. Organize goals, assumptions, constraints, deliverables, and verification methods before execution.
2. Identify open questions and distinguish what humans must decide.
3. Compare options, impacts, and reasons for recommendations before deciding.
4. Review the answers and prompt before execution.
5. Bring deliverables to completion through objective checks and completion criteria.

Repeating this cycle at the stages where it is needed transforms AI use from one-off instructions into a reproducible, explainable work process.

!callout{type=important title=Next step}
  The next time you ask AI to do important work, first ask it to identify open questions before execution and present options and recommendations.
