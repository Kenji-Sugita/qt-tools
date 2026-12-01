# Existing Concepts Related to the Workflow with Separate Teacher and Worker AIs

The research reviewed identified existing approaches similar to the workflow with separate Teacher and Worker AIs.
However, its combination of a document-driven harness, separate Teacher and Worker AIs, and oversight of harness improvements is fairly distinctive.

## 1. Loop Engineering

Loop engineering focuses on designing a process for the AI to run, replacing the need to give it instructions at each step.
Recent descriptions characterize a loop as a reusable specification with elements such as the following.

- trigger
- goal
- verification
- stopping rule
- memory

The approach shifts the focus from writing prompts directly for the AI to designing loops in which the AI can carry out work autonomously.

References:

- [Stop Hand-Holding Your Coding Agent: Engineering the Loops that Replace Step-by-Step Prompting](https://arxiv.org/abs/2607.00038)

## 2. Multiple AIs / Subagents

There are already setups in which one AI does the work and another reviews it.
Discussions of loop design also describe a division of labor in which one agent writes code and another checks it.

References:

- [Business Insider: Forget prompt engineering: 'Loop engineering' is all the rage now](https://www.businessinsider.com/what-are-loops-ai-engineering-tips-2026-6)

## 3. Actor-Critic / Reviewer-Coder Patterns

In LLM research, some approaches separate the Actor that generates outputs from the Critic that provides oversight.
This resembles the separation between the Worker AI and the Teacher AI.

The Actor produces deliverables, and the Critic oversees its outputs and actions.
This division of labor parallels a setup in which the Worker AI does the work and the Teacher AI reviews its structure and decisions.

References:

- [Asymmetric Actor-Critic for Multi-turn LLM Agents](https://arxiv.org/abs/2604.00304)

## 4. Self-Reflection and Iterative Revision

There are also mechanisms such as Reflexion, in which the AI reflects on the results of a run and uses what it learns in the next attempt.
This resembles the idea of improving within the loop.

Reflexion, however, focuses primarily on the agent's own reflection and improvement.
The workflow with separate Teacher and Worker AIs uses distinct roles to preserve the boundaries of the harness and the workflow.

References:

- [Reflexion: Language Agents with Verbal Reinforcement Learning](https://arxiv.org/abs/2303.11366)

## 5. Defining Levels of Human Oversight

Research in regulated fields also explores how to define levels of human oversight for AI-generated output.
The approaches are similar in that both make explicit who makes decisions and how much oversight each decision requires.

References:

- [Governed AI-Assisted Engineering](https://arxiv.org/abs/2606.22484)

## 6. Features of This Approach

The workflow with separate Teacher and Worker AIs has the following features.

- The Worker AI and the Teacher AI have separate roles.
- The Worker AI produces deliverables.
- The Teacher AI enforces the boundaries set by the workflow, specifications, and constraints, including what is in and out of scope for generation and what changes may be made to the harness.
- Harness improvements undergo deliberate design review, so they do not occur as a side effect of the work.
- A set of documents governs how the workflow operates.

The set includes the following documents.

- Pre-specification notes
- Three-document set
- Implementation prompt
- Implementation constraints
- Tests after code generation
- Review of implementation results
- Implementation design contract
- Application design document

## 7. Assessment

This approach overlaps with the following existing concepts.

- Loop engineering
- Multi-agent systems
- Actor-Critic
- AI reviewers
- Self-reflective agents
- Design of oversight levels

What distinguishes this approach is that it explicitly defines a pattern for separating roles to support continuous improvement of a document-driven harness.

## 8. How This Approach Fits

A precise description is as follows.

```text
A practical pattern that draws on existing concepts from loop engineering, multi-agent systems, Actor-Critic, and AI review
and applies them to the continuous improvement of a document-driven harness.
```

There are precedents for aspects of this approach.
However, the research reviewed did not identify a widely established, named method in which a Teacher AI, separate from the Worker AI, safeguards the harness's design intent and controls who has authority to improve it.
