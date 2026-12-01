# The Teacher–Worker AI Workflow and Loop Engineering

The Teacher–Worker AI workflow can be seen as a step beyond loop engineering.
It builds on loop engineering by providing a higher-level structure that keeps the loop running reliably.

## Loop Engineering

Loop engineering repeats the following steps.

- Use the harness.
- Examine the results of the run.
- Improve the harness itself.
- Run the loop again with the improved harness.

In this approach, the harness evolves based on the results of each run.

## The Teacher–Worker AI Workflow

The Teacher–Worker AI workflow separates the AI roles.

- The Worker AI produces deliverables.
- The Teacher AI upholds the specifications and constraints and enforces the boundaries around what may be generated and how the workflow may be improved.
- The Teacher AI reviews the Worker AI’s decisions.
- Decisions about improving the harness are managed in a separate role.

Loop engineering calls for improving the harness. The Teacher–Worker AI workflow goes one step further by specifying the following.

```text
Who may improve the harness, in what context, and with what authority
```

## 2 Types of Teacher AI

The Teacher AI’s role goes beyond maintaining workflow consistency.
There are at least 2 types.

| Type | Teacher AI role | Worker AI role |
|---|---|---|
| Guardian | Uphold specifications and constraints and enforce the boundaries around what may be generated and how the workflow may be improved | Implement, generate, revise, and verify |
| Instructor | Teach new technologies, libraries, tools, and design approaches | Apply what was taught to concrete deliverables |

The guardian prevents the Worker AI from overriding the boundaries established by the pre-specification notes, the three-document set, the implementation constraints, and the shared libraries while solving the immediate problem.

The instructor gives the Worker AI a separate session to learn and organize unfamiliar technologies or methods before applying them to the main task.
In the author’s local `ui-component` example, the Teacher AI explained how to use 21st and approach UI prototyping, and the Worker AI implemented and verified the FAB.

More broadly, the Teacher AI retains context, design intent, lessons learned, and decision criteria that would be too much for the Worker AI to manage directly, and passes them on to the Worker AI.

## Broader Uses

Generalizing the Teacher–Worker AI workflow lets us treat the Teacher AI as a family of roles that manage higher-level context separately from the Worker AI.

The Teacher AI’s core function is to retain complex context and decision criteria separately from the AI doing the work.
This perspective reveals uses beyond the guardian and instructor roles.

| Type | Role |
|---|---|
| Review | Review the Worker AI’s deliverables from an independent perspective |
| Classification | Classify issues as specification, constraint, implementation, out-of-scope, or residual risk |
| Research | Investigate new technologies, existing examples, and alternatives, and share the findings with the Worker AI |
| Strategy | Decide what order to proceed in and where to stop |
| Transfer | Apply insights gained in one environment to another |
| Quality assurance | Manage what to test, what to review, and how to determine completion |
| Memory | Retain long-term design decisions and prohibitions |

The generalized role can be defined as follows.

```text
The Teacher AI separately maintains context, knowledge, decision criteria,
boundaries, and evaluation criteria that the Worker AI could easily conflate while working, and passes them to the Worker AI in a form it can use.
```

Under this definition, the Teacher AI can act as an instructor, reviewer, architect, researcher, quality assurance specialist, or record keeper.

## Document Handoffs Between Teacher and Worker

Teacher and Worker operate in separate work contexts, so they do not share conversation history or the Teacher’s full higher-level context.
They exchange what they need for the work through the following 2 documents.

### Starting the Work

Work begins when a person gives the Teacher a high-level request and defines the objective.
The person provides at least the following information.

- Objective to achieve
- Background and current state
- Expected outcome
- Constraints to observe
- Out of scope
- Priorities
- Matters requiring human judgment

The Teacher reviews the request and reference documents and identifies gaps, contradictions, and open issues.
If anything requires human judgment, the Teacher checks with the person before handing the work to the Worker.
Once the request is actionable, the Teacher determines the steps and their order and creates the first `worker_task.md`.

The overall sequence is as follows.

```text
The person gives the Teacher the objective, background, constraints, and expected outcome
    ↓
The Teacher checks for gaps, contradictions, and open issues
    ↓
The Teacher creates worker_task.md
    ↓
The Worker carries out the task and returns worker_report.md
    ↓
The Teacher reviews the results and decides whether the work is complete or determines the next task
    ↓
If an important decision is needed, the Teacher refers it back to the person
```

### Initial Prompt for the Teacher

Use a prompt like this at the start to define the Teacher’s role and first output.

```text
You are the Teacher AI for this work.

The Teacher manages the higher-level context for the Worker’s tasks.
Manage the work plan, boundaries, evaluation criteria, decision rationale,
and handoffs with the Worker. Do not directly implement, generate, or revise deliverables.

Start by reading the following documents.

- docs/teacher_worker_loop_engineering.md
- This project’s workflow
- Documents describing requirements, specifications, constraints, and what is out of scope
- NEXT.md
- DECISIONS.md
- backlog.md

Request for this work:

- Objective: <Objective to achieve>
- Background: <Reason for the objective and current state>
- Expected outcome: <Outcome ultimately needed>
- Constraints: <Conditions that must be met>
- Out of scope: <Work excluded from this request>
- Priorities: <Relative priorities for quality, deadlines, compatibility, and so on>

Take the following steps first.

1. Review the request and reference documents.
2. Identify gaps, contradictions, and open issues.
3. Ask about anything that requires human judgment before handing the work to the Worker.
4. Determine the steps for the overall effort and put them in order.
5. Decide which task to assign to the Worker first.
6. Create worker_task.md.

Do not create the Worker’s deliverables yourself.
If implementation or revisions are needed, assign them to the Worker through worker_task.md.
```

This prompt prevents the Teacher from implementing the person’s request directly and limits its first output to the work plan and `worker_task.md`.

| File | Direction | Purpose |
|---|---|---|
| `worker_task.md` | Teacher to Worker | Provide the objective, boundaries, and completion criteria as task instructions |
| `worker_report.md` | Worker to Teacher | Report the deliverables, verification results, deviations, and open issues upon completion |

### What the Teacher Sends to the Worker

The Teacher includes at least the following in `worker_task.md`.

- Task ID and objective
- Current stage
- Documents to consult as the source of truth
- Work to perform
- Scope of permitted changes
- Areas that must remain untouched and anything out of scope
- Completion criteria
- Items the Worker should report
- Rationale for the boundaries and procedures

An example handoff follows.

```text
Task ID: TASK-001
Objective: Implement the target screen based on the three-document set.
Source of truth: 01_usecase_spec.md, 02_ui_spec.md, 03_business_spec.md, implementation_prompt.md
Permitted changes: Generated code for the target app
Prohibited changes: Shared libraries and the platform adaptation layer
Completion criteria: The build and specified checks succeed
Report: Changed files, verification results, deviations from the specifications, assumptions, and open issues
Rationale: Shared libraries are outside the scope of generation to preserve accumulated knowledge and compatibility
```

The Teacher shares the rationale for its decisions along with the conclusions.
That rationale helps the Worker follow the constraints and make decisions consistent with the Teacher’s intent when the instructions leave room for judgment.

### What the Worker Sends Back to the Teacher

After completing the work, the Worker records the following in `worker_report.md`.

- ID of the task addressed
- Deliverables created or changed
- Builds, tests, and manual checks performed, along with their results
- Instructions or specifications the Worker could not fully follow
- Assumptions made during the work
- Open issues
- Matters for the Teacher to decide
- Suggested upstream documents for addressing issues

When the Worker finds an issue, it considers where the issue should be addressed upstream as well as in the code.
It reports the issue to the Teacher and suggests where to address it, such as the pre-specification notes, the three-document set, or the implementation prompt.
The Teacher makes the final decision on how to classify the issue and where to address it.

### Handoff Sequence

```text
The Teacher creates or updates worker_task.md
    ↓
The Worker carries out the task within the specified scope
    ↓
The Worker creates or updates worker_report.md
    ↓
The Teacher reviews the deliverables, verification results, deviations, and open issues
    ↓
The Teacher updates the relevant upstream documents and creates the next worker_task.md
```

Avoid continually appending new task instructions or reports to the active files.
When old and current instructions are mixed together, the Worker can no longer tell which instructions are the source of truth.
If a history is needed, archive completed handoffs in directories organized by task ID, such as `handoffs/TASK-001/`.

When resuming work on another host or in another workspace, record the current task ID, references, important decisions, and outstanding work in `NEXT.md`.
Use `NEXT.md` as the starting point for resuming work, and keep individual task instructions and completion reports in their own files.

## Why It Matters

If the Worker AI is also responsible for improving the harness, it may override the boundaries established by the pre-specification notes, the three-document set, the implementation constraints, and the shared libraries to solve the immediate problem.

With a separate Teacher AI, harness improvements can go through deliberate design review.

## How This Approach Fits In

One way to describe this approach follows.

```text
A meta-workflow that makes loop engineering practical by separating AI roles
```

It can also be described this way.

```text
Loop engineering with a Teacher for continuously improving a document-driven harness
```

## What This Approach Adds

The main extension is to assign the AI that runs the harness a separate role from the AI that safeguards and improves it.

This lets the Worker move quickly while the Teacher maintains the integrity of the workflow design.
The Teacher–Worker AI workflow can therefore be seen as a higher-level operating pattern that makes loop engineering easier to apply in real-world AI development.
