# Application Generation Workflow Seminar Plan

## Seminar Approach

Plan to run this seminar multiple times for each project.
Keep the presentation structure and demo procedure consistent across projects. Change only the
feature being demonstrated, its requirements, and the build method.

## Duration

- Total: 60 minutes
- Workflow overview: 15 minutes
- Demo from requirements through code generation, build, and execution: 30 minutes
- Q&A: 15 minutes

## Learning Objectives

By the end of the seminar, participants should be able to explain the following.

- Why the workflow uses pre-specification notes and a three-document set before generating code from requirements
- The roles of the use-case specification, UI specification, and business-layer specification
- The steps from requirements to an implementation prompt
- Why a mismatch with the intended behavior calls for revisiting upstream documents as well as correcting the code
- A small part of their own project where they can first apply the workflow

## Audience

- Developers who use or plan to use generative AI in development
- Developers who want to reduce inconsistencies among requirements, specifications, and implementation
- People who want to introduce generative AI into selected parts of an existing development process

## 60-Minute Agenda

| Elapsed time | Duration | Topic |
| --- | ---: | --- |
| 0:00-0:03 | 3 minutes | Purpose and scope of the seminar |
| 0:03-0:08 | 5 minutes | Application generation workflow overview |
| 0:08-0:38 | 30 minutes | Demo from requirements through code generation, build, and execution |
| 0:38-0:45 | 7 minutes | Later stages omitted from the demo and other ways to apply the workflow |
| 0:45-1:00 | 15 minutes | Q&A |

Split the 15 minutes of explanation into 8 minutes before the demo and 7 minutes after it.

## Pre-Demo Explanation (8 Minutes)

### Purpose and Scope (3 Minutes)

When generating code directly from requirements, AI is likely to fill in ambiguous details with guesses.
If the result differs from the intended behavior, correcting only the code leaves no record of the decision
for the next generation run.

The demo shows how refining requirements in stages narrows the range of decisions
AI can make when generating code.

Limit the demo to the following steps.

```text
Requirements
  ↓
Requirements definition review
  ↓
Pre-specification notes
  ↓
Three-document set
  ↓
Implementation prompt
  ↓
Code generation
  ↓
Build and run
```

### Workflow Overview (3 Minutes)

Use the workflow diagram to show the stages that follow the demo: test creation, implementation review,
updates to the specifications, the implementation design contract, the application design document, and review of that document.

To leave enough time to show the application running, skip the later stages during the demo
and explain where they fit afterward.

### Role of the Three-Document Set (2 Minutes)

| Document | Main topics |
| --- | --- |
| Use-case specification | User goals, actions, normal flows, and exception flows |
| UI specification | Screens, input, display, states, and transitions |
| Business-layer specification | Calculations, constraints, input validation, and processing rules |

Review one passage relevant to the demo from each document in the three-document set.

## Selecting a Feature for the Demo

Choose a small feature from each project that meets the following criteria.

- It has one screen.
- It has one primary action.
- The audience can see the input and verify the result on the spot.
- It has at least one business rule or input validation check.
- It requires no external services, authentication, or database.
- Code generation, build, and execution can all be completed within 30 minutes.

Prefer a small feature from the project that participants can readily understand over a new fictional application.
Generate the code in a separate seminar working directory to keep it out of the production codebase.

## 30-Minute Demo Procedure

### 1. Present the Requirements (2 Minutes)

Present the requirements file prepared in advance.
Verify that it covers the purpose, users, inputs, displayed information, actions, business rules,
out-of-scope items, and open issues.

Finalize the requirements with the project lead before the seminar so the live session starts with an agreed set of requirements.

### 2. Review the Requirements Definition (3 Minutes)

Ask AI to check for the following.

- Missing information
- Contradictions
- Places where assumptions are needed
- Open issues
- Decisions needed before generating the three-document set

Have a person review the findings and incorporate the answers prepared in advance into the requirements.

### 3. Create the Pre-Specification Notes (4 Minutes)

Generate the pre-specification notes from the finalized requirements.
Verify that the notes distinguish the purpose, out-of-scope items, open issues, and where to record decisions once they are made.
Ask AI to check for discrepancies with the requirements, omissions, and internal contradictions, then have a person decide which corrections to accept.
If generation or AI review is still in progress after 3 minutes, switch to a recovery point
with reviewed and verified artifacts.

### 4. Create the Three-Document Set (5 Minutes)

Generate the three-document set from the pre-specification notes.
Review only the sections of each document that relate to the demo's primary action.

- Use-case specification: user action and outcome
- UI specification: input state and what the interface displays
- Business-layer specification: the business rule or input validation

Ask AI to check for contradictions within each document and across the three documents, as well as any omissions from the pre-specification notes.
Have a person review the findings. If generation or AI review is still in progress after 4 minutes, switch to a recovery point
with reviewed and verified artifacts.

### 5. Create the Implementation Prompt (3 Minutes)

Generate the implementation prompt using the reviewed three-document set as the governing specifications.
Verify that the prompt specifies the working directory, reference documents, implementation scope, out-of-scope items,
and build requirements.

### 6. Generate the Code (6 Minutes)

Generate the code using the implementation prompt.
While generation is in progress, check the directory structure generated so far and verify that the UI and business logic
are separate.

If generation exceeds the allotted time, switch to the recovery point prepared in advance with the generated code.

### 7. Build and Run (7 Minutes)

Configure, build, and run the application using the project's usual procedure.
Check the following three cases.

- Valid input or a normal action
- Invalid input or an exception condition
- Input or an action that demonstrates the business rule

Prioritize showing how the requirements, specifications, and observed behavior connect over walking through the code in detail.

At the start of each stage, spend no more than 10 seconds on the corresponding progress slide. Show where you are,
what to check, and when to proceed, then return to the demo screen. Count this time toward the stage's time limit.
If switching screens takes 10 seconds or more during rehearsal, keep the progress slides visible on a separate screen throughout the demo.

## Post-Demo Explanation (7 Minutes)

### Stages After Code Generation (4 Minutes)

Explain that the workflow continues beyond the demo with the following steps.

- Create tests using the three-document set, implementation prompt, and implementation code as references.
- Separate automated tests from manual checks.
- Review the implementation results.
- Check the requirements and correct mismatches with the intended behavior at the source of the decision.
- Create the implementation design contract and application design document.
- Review the application design document and update the specifications based on that review.

The workflow continues after code generation and a successful build.

### Other Ways to Apply the Workflow (3 Minutes)

- Keep the documents short for small tasks.
- Split the pre-specification notes for large applications.
- For existing code, start by generating the three-document set from the code.
- For libraries without a UI, also use header definitions or VDM-SL.
- To adopt only part of the workflow, incorporate requirements refinement or review into the existing development process.

For ongoing use, assign separate roles to the Teacher, who creates and maintains the workflow, and the Worker,
who follows it to produce deliverables. The roles require different context and evaluation criteria. Keeping them separate
also prevents the Worker from judging its own output using the same assumptions it made during generation.
Briefly explain that people track and evaluate individual issues and pass along to the Teacher only those that require a shared fix.

## Demo Recovery Points

Save the following states in advance in case of slow AI responses or build failures.

```text
00_requirement/
01_reviewed_requirement/
02_source_memo/
03_three_key_documents/
04_implementation_prompt/
05_generated_source/
06_built_application/
```

For each state, save the command or prompt needed to resume from that point.
In `02_source_memo/` and `03_three_key_documents/`, save the deliverables that a person has verified
after AI review. For later recovery points, save the deliverables after completing the checks specified for that stage.
If live generation stalls, switch to the most recent recovery point and leave troubleshooting for later.

## Advance Preparation

### Preparation for All Seminars

- Copy the complete workflow into the seminar working directory.
- Save the instructions for AI in files.
- Verify that the project builds from an empty build directory.
- Verify that the required versions of Qt, CMake, and the compiler are available.
- Prepare recovery points that can be used during the demo without network access.
- Run through the full 30-minute demo at least 2 times on the same computer.
- Use a font size that participants can read from the back of the room.

### Project-Specific Preparation

Record the following before the seminar.

| Item | Details |
| --- | --- |
| Project name |  |
| Seminar date |  |
| Audience |  |
| Demo feature |  |
| AI tool |  |
| Working directory |  |
| Configure command |  |
| Build command |  |
| Run command |  |
| How to display progress slides | Switch views on the same PC or keep the slides visible on a separate screen |
| Recovery points |  |
| Project-specific out-of-scope items |  |

## Anticipated Q&A Questions

- Do small applications also need the three-document set?
- Which stage should we return to if requirements change midway through the workflow?
- Is human review necessary after AI review?
- Where should we start when applying the workflow to existing code?
- Why create tests separately from code generation?
- Can we apply the workflow to a library without a UI?
- Can we introduce only parts of the workflow into an existing development process?
- Do the Teacher and Worker need different types of AI?
- What happens if code generation runs past the time allotted for the demo?
- How do we verify the quality of generated code?
- Which stages can we delegate to AI?
- How do we measure the benefits of adopting the workflow?

If no one asks a question, identify small features in participants' projects where they could first try the workflow.

## After the Seminar

- Record the questions and answers.
- Record which stages exceeded their time limits.
- Record when you switched to a recovery point and why.
- Keep project-specific decisions out of the shared workflow.
- Consider changes to the shared workflow only for problems that recur across multiple projects.
