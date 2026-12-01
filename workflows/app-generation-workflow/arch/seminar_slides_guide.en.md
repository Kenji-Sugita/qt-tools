---
genpdf:
  format: book
  title: The Evolution of Generative AI Use and the Role of Specifications
  subtitle: Slide Guide
  author: Kenji Sugita
  version: 1.0.0
  date: 2026-08-04
  font_size: 11pt
  page_numbers: true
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

<style>
@media print { h1, h2, h3 { break-after: avoid; } }
</style>

# About This Guide

This guide accompanies the slides for the seminar “The Evolution of Generative AI Use and the Role of Specifications”
and serves as a reference when you revisit them. It provides background omitted from the slides, explains how to read
the figures and tables, and shows how the slides connect.

References to “PDF Page N” in this guide refer to page numbers in the [English slide deck](seminar_slides.en.pdf).
Page 1 of the PDF is the cover, and the main content begins on page 2.

This guide is intended to help readers understand the presentation. It does not serve as the official instructions for
the application generation workflow. When using the workflow, refer to the [user guide](../app-generation-workflow/USER_GUIDE.en.md) and
the [three-document workflow](../app-generation-workflow/three_key_documents_workflow.en.md).

## Overview

The seminar describes the use of generative AI as a progression through the following steps.

1. Refine the instructions for a single request.
2. Structure the context needed for the work.
3. Combine documents, procedures, and reviews into a reusable framework.
4. Verify the results and use the findings to improve how the work is done.
5. Use specifications to define which decisions people make and which they delegate to AI.
6. Assign the AI that produces deliverables and the AI that manages the boundaries of the work separate roles.

# Slide-by-Slide Guide

## PDF Page 1: Cover

In the title, “The Evolution of Generative AI Use” refers to how people design work involving AI, rather than to
improvements in AI performance itself. The subtitle signals that the seminar traces this evolution from Prompt engineering
through Teacher-Worker engineering.

## PDF Page 2: From How You Ask to How You Structure the Work

This page introduces the problem that the seminar addresses. For a one-off request, the main concern is how to ask effectively.
To use AI repeatedly at work, you need to design a workflow that accounts for context, deliverables, verification methods,
and which step to revisit when something goes wrong.

“Feed Back into the Improvement Loop,” at the end of the diagram, means taking the problems found during the current task
and using them to improve the templates or procedures for the next one, beyond fixing the immediate issue.

## PDF Page 3: What We’ll Cover in 50 Minutes

The four topics build on one another, with later topics supporting earlier ones. The seminar lays out the stages of AI use,
uses specifications to clarify who makes which decisions, and turns that approach into a reusable workflow.
It then separates the role that produces the work from the role that enforces its boundaries.

The seminar’s central claim is that the more work people delegate to AI, the more clearly they need to define the
sources of truth, boundaries, and completion criteria they manage.

## PDF Page 4: From One-Off Use to a Structured Workflow

The left column lists problems that commonly arise when people make adjustments on the fly for each request. The right column
shows what to decide in advance so the work can be repeated consistently without relying solely on individual experience.

An especially important pairing is “Failures Are Addressed Only in the Moment” and “Decide Which Step to Revisit.”
If you fix only the output, the problem will recur when you regenerate it from the same assumptions. Revisiting the requirement,
specification, constraint, or procedure that caused the problem carries the correction forward to future work.

## PDF Page 5: Four Stages of AI Use

Prompt, Context, Harness, and Loop do not form a simple maturity ranking. Clear prompts remain necessary at later stages.
What changes is the scope of the design work. It expands from a single input to include context, the framework for the work,
and finally iteration and improvement.

Use the four stages to identify what is missing in your workflow. If answers are vague, look at Prompt. If assumptions are missing,
look at Context. If the procedure changes every time, look at Harness. If the same mistakes keep happening,
look at Loop.

## PDF Page 6: Prompt engineering

Prompt engineering makes AI output more consistent for a single input. Explicitly stating conditions, the required format, roles,
examples, and prohibited actions reduces how much the AI has to infer.

Packing existing specifications, past decisions, and areas that must remain unchanged into a single prompt every time can lead
to omissions and missed updates. Prompt engineering is an important starting point, but it cannot manage the state of ongoing
work on its own.

## PDF Page 7: Context engineering

Context engineering involves selecting and structuring the information the AI needs for the work, such as requirements,
existing specifications, constraints, and review criteria, then providing it to the AI.

Providing more information alone is insufficient. Unless you specify which documents are the sources of truth, which decisions
still apply, and what may change, the AI may base its decisions on outdated or conflicting information.
Context quality depends on how the information is selected and structured and how current it is, as well as on its volume.

## PDF Page 8: Harness engineering

Here, a harness is the framework around the AI that lets it work under consistent conditions. It combines a set of documents,
templates, workflow steps, review criteria, and completion criteria.

The application generation workflow is a concrete example of a harness. Anyone running it can follow the same sequence and
criteria, and everyone can see which step to revisit when a problem arises. Its purpose is to give prompts a place within
a reusable workflow while retaining their role.

## PDF Page 9: Loop engineering

The blue cycle at the top is the inner execution loop for completing the current deliverable. Repeat execution, verification,
and correction until the defined completion criteria are met.

The orange flow at the bottom is the outer loop that improves the harness across multiple tasks. Categorize recurring problems
found during verification, then use the findings to update procedures, templates, review criteria,
and completion criteria.

The current application generation workflow provides a way to revisit earlier steps. It does not yet fully specify start conditions,
stop conditions, state management, or automated iteration. At this stage, the aim is to make the manual process reliable first
and later automate the parts that can be standardized.

## PDF Page 10: How Missing Specifications Degrade AI Context

When specifications or design intent are missing, the AI infers the purpose from code, comments, naming, and conversation history.
Even a plausible inference may differ from the intended specification.

The four concepts in the table offer different ways to understand this problem. The emphasis is on how stale context, ambiguous
requirements, loss of tacit knowledge, and the need to treat specifications as primary deliverables are connected in AI-assisted
development as well. The terms themselves need not be exact equivalents.

## PDF Page 11: The Risks of Letting AI Fill in Gaps

Generative AI can fill in missing information to keep work moving. This is useful, but if it fills in decisions that people
should make, provisional judgments can be implemented as if they were requirements.

Documenting open issues, out-of-scope items, and implementation constraints sets no limits on what the AI is capable of.
It defines what the AI may decide, where filling in gaps is useful, and where it should ask a person for confirmation.

## PDF Page 12: The Source of Truth Extends Beyond Code

The table shows where to make corrections for each type of problem. For example, when a screen interaction differs from
what was intended, revisit the UI specification first and then bring the code into alignment with it.

Recording where a correction belongs lets you trace both what went wrong and which decision changed.
This makes it easier to carry the same decision forward when regenerating the output, handing off the work, or using a different AI.

## PDF Page 13: What People Decide and What AI Decides

The diagram shows how people define the goal and make key decisions, record them in a specification, and have the AI work
according to that specification. People then review the results.

Human review goes beyond checking form. Reviewers examine the AI’s assumptions, any work that went out of scope, business
judgments, and safety, and decide whether to accept the result. Specifications make the boundary between human and AI
decision-making explicit and keep human decisions with people.

## PDF Page 14: Distinct Roles from Requirements Through Review

Requirements, specifications, constraints, implementation, tests, and reviews are related, but each serves a distinct purpose.
Mixing them can turn implementation conveniences into specifications or make the code’s current behavior the expected test result.

Separate documents distinguish the types of decisions and make clear where to return for rework, without requiring more content.
For small tasks, each document can be brief while still serving its distinct purpose.

## PDF Page 15: Application Generation Workflow Overview

This workflow primarily targets applications with a UI. It takes requirements through a requirements review, pre-specification
notes, the three-document set, and an implementation prompt before moving on to code. After implementation, the workflow includes
testing, a review of the implementation results, and design documentation.

The implementation design contract traces the relationship between the specifications and the code. The application design document
records the overall design based on the reviewed implementation. If major inconsistencies remain, return to the specifications before treating the downstream documents as complete.

## PDF Page 16: Applying Parts of the Workflow to an Existing Process

You can adopt the workflow incrementally by adding only the parts that address current problems
to your existing process.

For example, if requirements are ambiguous, start with a review of the requirements definition. If UI and business rules are
getting mixed together, use the three-document set. To integrate generated code into an existing design process, use the review
of implementation results, the implementation design contract, and the application design document.

## PDF Page 17: Pre-Specification Notes

Pre-specification notes serve as a lightweight source of truth for organizing the information needed to make decisions before
writing detailed specifications. They spell out the purpose, users, inputs, what is displayed, rules, out-of-scope items, and open issues.

Out-of-scope items prevent overimplementation, and open issues prevent the AI from making provisional decisions. If the requirements
are extensive, split them across multiple sets of pre-specification notes and treat those notes collectively as the source of truth.

The proportions shown on the slide compare the amount of writing in sample documents used in this workflow.
The ratios may vary from project to project.

## PDF Page 18: Three-Document Set

The three-document set divides the specification for an application with a UI into user goals, screens and interactions,
and business processing that is independent of the screens.

The use-case specification covers the user’s perspective, the UI specification covers screens and interactions, and the
business-layer specification covers processing rules. Because the three documents describe the same behavior from different perspectives,
have the AI review them for consistency first, then have a person review them before implementation begins.

## PDF Page 19: Specifying Critical Logic Separately

The three-document set can be supplemented with separate specifications. Operations such as monetary calculations, state transitions,
and authorization decisions need strict boundaries because errors can have significant consequences. Specify them separately using approaches such as header definitions or VDM-SL.

For traceability, record in the pre-specification notes what is being specified separately, why, the original business specification,
where the separate specification is stored, and which downstream documents need to reflect it. Keep the details in the separate specification and have a person review it before implementation.

This is a proposal for combining separate specifications for critical logic with the Teacher-Worker approach in the future.
The current workflow only partially incorporates the procedure.

## PDF Page 20: Implementation Prompt

The implementation prompt is the document that carries reviewed specifications into code generation. It identifies the sources
of truth to consult, the working directory, implementation scope, constraints, out-of-scope items, and build conditions.

The specifications define what the implementation must satisfy. The implementation prompt defines which materials and conditions
to follow during implementation. Have the AI raise any remaining open issues as questions or report them as unresolved items,
leaving the decisions open.

<div style="height: 1em;"></div>

## PDF Page 21: Where to Return When the Output Differs from the Intent

If the generated result differs from the intent, carry the correction through to the code, the final deliverable. Start by checking
the pre-specification notes where the intent was first recorded, then bring the three-document set, implementation prompt, and code into alignment in that order.

How far back you go depends on the problem. If the issue concerns only the implementation approach, return to the implementation
prompt. Identify the type of problem and begin the correction at the earliest source of truth that records
the decision in question.

## PDF Page 22: Roles Combined in the Teacher

Teacher-Worker engineering overlaps with established approaches that separate planning from execution, guidance from implementation,
supervision from task execution, and evaluation from creation.

The proposal makes no claim to having invented new individual roles. It brings these functions together in the Teacher, who manages
the broader work context within which the Worker operates and applies each function as the situation calls for.

## PDF Page 23: Handoffs Between the Person, the Teacher, and the Worker

The work starts with a person giving the Teacher the goal, background, expected results, constraints, and out-of-scope items.
The person sets the goal.

In `worker_task.md`, the Teacher records the current goal, sources of truth to consult, permitted changes, out-of-scope items,
completion criteria, and what to report. In `worker_report.md`, the Worker returns the deliverables, verification results,
deviations from the specifications, assumptions, unresolved items, and matters that require a decision.

The Teacher documents only the context the Worker needs for the task, keeping the Teacher’s full conversation history separate.
This gives each role its own context. People retain authority to accept important items and make final decisions.

## PDF Page 24: The Teacher as a General Role

The Teacher manages the broader work context within which the Worker operates and takes on different functions as needed.
The Teacher acts as Planner when defining workflow steps, Navigator when indicating which step to revisit,
Guardian when enforcing boundaries, Reviewer when evaluating results, and Mentor when explaining the rationale for decisions.

As Mentor, the Teacher explains the rationale for decisions so it can carry forward into future work and help prevent
the same mistakes from recurring.

<div style="height: 1em;"></div>

## PDF Page 25: Why Deliverable Creation and Boundary Management Are Separate

If the AI that produces the deliverable can also modify the specifications or harness, it may shift the boundaries to finish
the task at hand. It might change a specification to make implementation easier, relax a constraint, or declare more items
out of scope.

The Teacher identifies the problem, the step to revisit, the constraints to follow, and the rationale for the decision.
The Teacher sends the work back to the Worker to make the correction. This keeps creation distinct from evaluation and
individual fixes distinct from improvements to the harness.

## PDF Page 26: What Is In and Out of Scope for Generation

Define which parts the AI may regenerate and which parts it must never overwrite. The main application and its UI code
can be in scope for generation. Manage shared libraries, platform adaptation layers, and specifications for critical logic
outside that boundary.

If a separate Worker implements critical logic, the Worker building the main application uses that logic through the public
headers and has no authority to change its internals. Generating these components separately protects knowledge accumulated for
other purposes and precise specifications from being overwritten when the application is regenerated to meet its own needs.

## PDF Page 27: Consultant AI

Consultant AI is not a permanent third role in the Teacher-Worker arrangement. It serves as an advisor in a separate, temporary context for technical research, fact-checking, and expert advice that you want to keep out of the current working context.

The Consultant does not directly change deliverables or workflows. It sends its findings back to a person, who decides what is needed and incorporates only the relevant information into the Teacher or Worker context.

The research examples in the table illustrate similarities in naming, the dynamic addition of experts, and the configuration of roles and conversation patterns. They do not imply that these approaches work exactly like the Consultant AI defined here.

## PDF Page 28: Summary

Prompt focuses on designing inputs. Context focuses on designing the working context. Harness focuses on designing the framework for the work. Loop focuses on designing how the work is repeated and improved.
Specification defines which decisions people make and which decisions AI can make. Teacher-Worker separates the role that produces deliverables from the role that keeps the work aligned with its intended direction, boundaries, and evaluation criteria.

These terms describe successive stages in designing for repeated use of AI at work. They are not standalone buzzwords.

## PDF Page 29: How the Stages of AI Use Relate to Existing Concepts

This page revisits the 4 stages covered in the main presentation and shows how they relate to existing concepts. Harness engineering and Loop engineering are relatively new, practice-oriented concepts, and their scope may vary across organizations and publications.

Adopting the terminology is only a first step. For your own work, define what serves as the source of truth, what to verify, when to stop, and what to improve for the next iteration.

## PDF Page 30: Research Concepts Related to Missing Specifications

This page is a starting point for exploring how AI context degrades when specifications are missing. The definitions of these research concepts may differ from the definitions used in the seminar.

Context Rot concerns stale context, Requirement Ambiguity concerns unclear requirements, and Tacit Knowledge Loss concerns the loss of uncodified knowledge. Spec-Driven Development treats specifications as a primary work product. Taken together, these concepts help explain missing specifications as both a technical and an operational problem.

## PDF Page 31: How the Generalized Teacher Role Relates to Existing Approaches

The table does not propose replacing existing methods wholesale with Teacher-Worker. It examines how existing approaches to separating roles handle process design, work guidance, boundary management, evaluation, and knowledge transfer from the perspective of the Teacher role.

In practice, one person can make the Teacher’s decisions, with AI assisting with format checks and classification. The Teacher is the role responsible for managing the higher-level context, independent of any particular product or model.

## PDF Page 32: Reference Links on AI Use and Specifications

These links are a starting point for exploring Prompt, Context, Harness, and Loop, as well as research related to missing specifications.
The main presentation focuses on how the concepts relate and leaves the details of individual studies to the linked sources.

When following the links, keep in mind that the content or versions may have changed since the presentation. Distinguish the definitions used in the papers and articles from the way the seminar uses the terms in practice.

## PDF Page 33: Reference Links on Knowledge, Specifications, and Role Separation

These links cover tacit knowledge, specification-driven approaches, formal methods, ways to separate roles, and research related to Consultant AI.

VDM-SL is one example of a method for specifying critical logic precisely. Apply formal methods selectively based on the impact of the logic and the need for verification.

<div style="height: 1em;"></div>

## PDF Page 34: Q&A

The final page offers ways to apply the material to your own work. You can start with a single part of the workflow.

First, identify whether inconsistent AI output stems from the instructions, context, procedures, reviews, or how you make improvements. Then try the part of the workflow that addresses your current problem, such as a requirements definition review, the pre-specification notes, the three-document set, or a review of the implementation results.

# Questions to Consider After Reading

After reading the slides and this guide, consider the following questions in the context of your own work.

- Which document serves as the source of truth for the current work?
- Which decisions can AI make, and which require human judgment?
- What can AI change, and what is off-limits?
- How will you verify that a deliverable is complete, and what criteria will you use?
- When you find a problem, which requirement, specification, constraint, or procedure will you revisit?
- How will you address recurring problems in the templates or review criteria for the next iteration?
