# From Teacher-Worker to External Coordination

## Role of External Coordination

External coordination is the next step in putting the separation of roles and the
 document-based handoffs defined in Teacher-Worker engineering into practice.

```text
Teacher-Worker engineering
        ↓ Formalize roles and handoffs
Coordination engineering
```

The external Coordinator does not replace the judgment of the Teacher or Worker.
It starts the Teacher and Worker in separate processes or work contexts and manages
handoffs of `worker_task.md` and `worker_report.md`, state transitions, and stopping.

## Stages of Development

```text
1. Role separation
   Give the Teacher and Worker separate work contexts

2. Document-based handoffs
   Use worker_task.md and worker_report.md

3. Manual coordination
   A person starts each AI agent and passes the documents between them

4. Semi-automated coordination
   An external tool starts the AI agents, and a person approves each stage

5. Automated coordination
   An external tool manages state transitions, reruns, and stopping
```

Full automation does not have to be the end goal.
Semi-automated coordination can be a stable operating model because it retains human approval
for significant specification changes, out-of-scope changes, risk acceptance, and decisions about completion.

## Basic Workflow

```text
A person provides the objective, background, constraints, and expected results
    ↓
The Coordinator starts the Teacher
    ↓
The Teacher creates worker_task.md
    ↓
The Coordinator starts the Worker
    ↓
The Worker performs the work and creates worker_report.md
    ↓
The Coordinator starts the Teacher again
    ↓
The Teacher decides whether to mark the work complete, assign the next task, or consult a person
```

The Teacher and Worker do not communicate directly. The external Coordinator connects them
through documents and workflow state.

## Coordinator Responsibilities

- Start the Teacher and Worker in separate processes or contexts.
- Verify that the task IDs in `worker_task.md` and `worker_report.md` match.
- Manage states such as running, awaiting a report, awaiting review, and complete.
- Detect timeouts, execution failures, and infinite loops, and stop execution when they occur.
- Pause automated execution when human approval is required.
- Record the execution history, the reasons for decisions, and the sources of truth consulted.
- Enforce file access boundaries so the Teacher and Worker can modify only files they are authorized to change.

The Coordinator does not decide which specifications to adopt or assess the content of deliverables.
Those decisions belong to the Teacher or a person.

## State Model

The model includes at least the following states.

```text
WAITING_FOR_REQUEST
    ↓
TEACHER_PLANNING
    ↓
WAITING_FOR_WORKER
    ↓
WORKER_RUNNING
    ↓
WAITING_FOR_TEACHER_REVIEW
    ↓
COMPLETED
```

The workflow must also be able to transition from the normal path to the following states.

- `WAITING_FOR_HUMAN`: Awaiting a human decision or approval.
- `FAILED`: A failure prevents the workflow from continuing.
- `STOPPED`: A person or a stop condition halted the workflow.

If the Teacher's review calls for another Worker task, create a new
`worker_task.md` with an updated task ID and return to `WAITING_FOR_WORKER`.

## Initial Implementation Approach

Defer a persistent file-watching process and fully automated execution.
Start with semi-automated commands that explicitly advance each stage.

```text
coordinator start <request>
coordinator run-worker
coordinator review
coordinator status
coordinator stop
```

At the end of each stage, a person checks the current state, task instructions, and completion report before moving on.
Expand the use of automatic transitions once the handoff format, completion criteria, and stop conditions have stabilized in practice.

## Implementation Options

### Launching AI CLIs

An external program launches the AI CLI for each role in a separate process.
This makes it easy to use the existing development environment, but the program must manage input and output formats,
determine when execution has finished, and handle recovery from process failures.

### Calling an AI API

An external program calls the API and manages the Teacher's and Worker's states separately.
This makes it easier to control structured output, retries, and timeouts, but the program must manage authentication,
costs, and API state.

Both approaches keep the Teacher's and Worker's contexts separate and use the handoff documents
as the source of truth.

## Related Approaches

Approaches related to the Teacher-Worker Coordinator include centrally managed multi-agent systems,
agent handoffs, workflows with persistent state, and workflows that pause for human approval and then resume.

| Approach | Similarities | Differences from the Teacher-Worker Coordinator |
|---|---|---|
| Magentic-One | The Orchestrator plans, assigns tasks, checks progress, and revises plans | The Orchestrator also makes decisions similar to the Teacher's |
| LangGraph Supervisor | A central Supervisor manages agent activation, communication, and task delegation | Separating the Supervisor's responsibilities from those of the runtime is optional |
| LangGraph Runtime | Handles state persistence, interruption, resumption, failure recovery, and human approval | Provides an implementation foundation for the Coordinator. Role design is separate |
| OpenAI Agents SDK | Supports a manager, handoffs, code-driven sequencing, and human approval | Handoffs center on the conversation or RunState |
| AutoGen Group Chat | The manager determines which agent acts next and manages termination conditions | Communication centers on a shared message thread |

### Magentic-One

In Magentic-One, the Lead Orchestrator manages the Task Ledger and Progress Ledger and assigns work
to specialist agents. If progress stalls, it updates the plan and continues working.
Its centralized handling of planning, task assignment, progress checks, and replanning makes it
the closest match to the Teacher-Worker Coordinator in those respects.

Magentic-One's Orchestrator also handles planning and evaluation.
In the proposed design, the Teacher handles planning, defines boundaries, and evaluates results. The Coordinator
starts the agents, passes documents between them, manages state, and stops execution.

References:

- [Magentic-One: A Generalist Multi-Agent System for Solving Complex Tasks](https://www.microsoft.com/en-us/research/articles/magentic-one-a-generalist-multi-agent-system-for-solving-complex-tasks/)
- [Magentic-One paper](https://arxiv.org/abs/2411.04468)

### LangGraph

In the LangGraph Supervisor pattern, a central Supervisor coordinates specialist agents and manages communication
and task delegation. LangGraph Runtime supports state persistence through checkpoints, as well as interruption,
resumption, failure recovery, and human approval.

LangGraph can provide the state machine, persistence, and human-in-the-loop support for an implementation
of the Teacher-Worker Coordinator. In the proposed design, the Teacher's decisions and the Coordinator's execution control
remain separate responsibilities, with no single Supervisor handling both.

References:

- [LangGraph Multi-Agent Supervisor](https://github.com/langchain-ai/langgraph-supervisor-py)
- [LangGraph persistence](https://docs.langchain.com/oss/python/langgraph/persistence)
- [LangChain human-in-the-loop](https://docs.langchain.com/oss/python/langchain/human-in-the-loop)

### OpenAI Agents SDK

The OpenAI Agents SDK supports a central manager calling specialist agents as tools, handoffs that transfer control
between agents, and code-driven orchestration.
It can also save RunState and resume processing after human approval.

In the proposed design, the handoff is limited to the information needed in `worker_task.md` and `worker_report.md`.
The conversation history and internal RunState are excluded as sources of truth for the handoff.

References:

- [OpenAI Agents SDK: Agent orchestration](https://openai.github.io/openai-agents-python/multi_agent/)
- [OpenAI Agents SDK: Handoffs](https://openai.github.io/openai-agents-python/handoffs/)
- [OpenAI Agents SDK: Human-in-the-loop](https://openai.github.io/openai-agents-python/human_in_the_loop/)

### AutoGen

In AutoGen's Group Chat pattern, the Group Chat Manager selects the next agent to speak and manages turn-taking
until a termination condition is met. Agents publish messages to a shared topic.

The proposed design uses 2 documents keyed to the task ID to make the boundary between the Teacher and Worker explicit.
The documents serve as the source of truth for communication in place of a shared conversation thread.

References:

- [AutoGen: Group Chat](https://microsoft.github.io/autogen/stable/user-guide/core-user-guide/design-patterns/group-chat.html)
- [AutoGen: Message and Communication](https://microsoft.github.io/autogen/stable/user-guide/core-user-guide/framework/message-and-communication.html)

## How the Proposed Design Fits

The Teacher-Worker Coordinator makes no claim to being an entirely new kind of multi-agent architecture.
It applies existing supervisor patterns, durable workflows, and human-in-the-loop practices through the following
operating principles.

- Separate the responsibilities of the Teacher and the Coordinator.
- Use `worker_task.md` and `worker_report.md` as the source of truth for handoffs.
- Keep the Teacher's broader context and full conversation history out of the Worker's context.
- Leave decisions about adopting specifications or accepting deliverables to the Teacher or a person.
- Pause execution for important decisions and hand them back to a person.

## Safety Principles

- Keep each AI agent in its assigned Teacher or Worker role throughout the task.
- The Worker may make changes only within the scope specified in `worker_task.md`.
- The Teacher must leave direct edits to deliverables to others.
- Keep important open issues unresolved until there is a basis for a decision beyond AI inference.
- Pause for human approval before changing the specification, making out-of-scope changes, or accepting risk.
- If the same failure recurs, stop automatic retries and hand the issue back to a person.
- Mark work complete only when there is evidence that it meets the completion criteria.

## Open Issues

- The specific AI CLI or API to use to start the Teacher and Worker
- The formal schema for `worker_task.md` and `worker_report.md`
- The file format for persisting state
- The number of tasks that can run concurrently
- Timeouts and retry counts
- Conditions that require human approval
- The retention period for execution logs and completed handoffs

Resolve these issues before implementation. If any decision changes the boundary between the Teacher and Worker roles,
update the main document first.
