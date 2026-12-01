---
genpdf:
  format: slides
  title: "The Evolution of Generative AI Use and the Role of Specifications"
  subtitle: |-
    From prompt engineering
    to Teacher-Worker engineering
  author: "Kenji Sugita"
  version: 1.0.0
  date: 2026-08-04
  font_size: 19px
  page_numbers: true
  background:
    image: company-footer-logo-seminar-band.svg
    target: all
    size: 100%
    position: bottom center
    repeat: no-repeat
    opacity: 1.00
  table:
    header_background: "#e8f1ff"
    header_color: "#1f2937"
    border_color: "#cbd5e1"
    border_width: "1px"
    stripe: true
    stripe_background: "#f8fafc"
    cell_padding: "0.29em 0.50em"
    font_size: "0.86em"
    compact: true
    align: left
    header_align: center
    cell_align: left
---

<style>
.page.cover .title { font-size: 48px; margin-top: 88px; }
.page.cover .subtitle { font-size: 34px; }
body > table { width: calc(100% - 40mm); table-layout: fixed; }
table th, table td { overflow-wrap: anywhere; white-space: normal; }
</style>

<h1 align="center">Introduction</h1>
<p class="slide-subtitle">Today's topic: From writing prompts to structuring the work</p>

We'll go beyond how to ask generative AI for something

and discuss how to design the workflow for working with it.

!dot{scale=0.82}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.05, nodesep=0.58, ranksep=0.7];
  node [shape=box, style="rounded,filled", fillcolor="#eef2ff", color="#4f46e5", fontname="Hiragino Sans", fontsize=18, margin="0.18,0.10"];
  edge [color="#374151", arrowsize=0.8];

  Prompt [label="Write effective\nprompts"];
  Workflow [label="Design the\nworkflow"];
  Loop [label="Feed results into\nthe improvement loop"];

  Prompt -> Workflow -> Loop;
}
```

<div class="page-break"></div>

<h1 align="center">Introduction</h1>
<p class="slide-subtitle">What we'll cover in 50 minutes</p>

We'll cover the following 4 points in 50 minutes.

| Topic | Today's takeaway |
| --- | --- |
| Evolution of AI use | Build on Prompt with Context, Harness, and Loop |
| Writing specifications | Define the scope of decisions AI can make |
| Workflow | Use documents, procedures, and review criteria as a harness |
| Division of roles | Assign separate roles to Worker AI and Teacher AI |

<div class="page-break"></div>

<h1 align="center">Introduction</h1>
<p class="slide-subtitle">From one-off prompts to structured workflows: Where one-off prompts fall short</p>

Even a one-off prompt can be effective.

When you use one-off prompts for recurring work, though, assumptions and decision criteria can easily drift.

That's why we design the workflow as well as the prompts.

| What happens with one-off prompts | What the workflow defines |
| --- | --- |
| The explanation changes each time | What context to provide |
| The output format varies | What form the deliverable should take |
| Review criteria get overlooked | What to check |
| Lessons from failures get lost | Where to feed back the results |

<div class="page-break"></div>

<h1 align="center">The Evolution of AI Use</h1>
<p class="slide-subtitle">4 stages of AI use: From Prompt to Loop</p>

!dot{scale=0.83}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.05, nodesep=0.52, ranksep=0.7];
  node [shape=box, style="rounded,filled", fillcolor="#f0f9ff", color="#0284c7", fontname="Hiragino Sans", fontsize=17, margin="0.16,0.10"];
  edge [color="#374151", arrowsize=0.8];

  P [label="Prompt\nengineering"];
  C [label="Context\nengineering"];
  H [label="Harness\nengineering"];
  L [label="Loop\nengineering"];

  P -> C -> H -> L;
}
```

Later stages build on earlier ones.

Context, a harness, and an improvement loop support the prompt.

<div class="page-break"></div>

<h1 align="center">The Evolution of AI Use</h1>
<p class="slide-subtitle">Prompt engineering: Refine a single input</p>

This stage focuses on refining a single input.

| Technique | Example |
| --- | --- |
| Clarify the requirements | Build it with Qt Widgets |
| Specify the output format | Split the code into header and source files |
| Assign a role | Review it as a reviewer would |
| Provide examples | Provide sample inputs and expected results |
| State what to avoid | Do not implement saving yet |

It's an important starting point, but it can only do so much to make the overall workflow consistent.

<div class="page-break"></div>

<h1 align="center">The Evolution of AI Use</h1>
<p class="slide-subtitle">Context engineering: Organize the context you give AI</p>

Assemble and provide all the context needed for the task.

!dot{scale=0.80}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.05, nodesep=0.46, ranksep=0.6];
  node [shape=box, style="rounded,filled", fillcolor="#ecfdf5", color="#059669", fontname="Hiragino Sans", fontsize=16, margin="0.14,0.09"];
  edge [color="#374151", arrowsize=0.75];

  Req [label="Requirements"];
  Spec [label="Existing specifications"];
  Rule [label="Constraints"];
  Review [label="Review\ncriteria"];
  AI [label="AI task"];

  Req -> AI;
  Spec -> AI;
  Rule -> AI;
  Review -> AI;
}
```

Adding more information is only a start.

Organize the context so it's clear what the source of truth is, which decisions are old, and what can be changed.

<div class="page-break"></div>

<h1 align="center">The Evolution of AI Use</h1>
<p class="slide-subtitle">Harness engineering: Build a reusable framework for the work</p>

Build a framework teams can reuse in their day-to-day work.

| What the harness includes | Purpose |
| --- | --- |
| Documents | Distinguish the source of truth, constraints, and deliverables |
| Templates | Reduce omissions on each run |
| Procedures | Define the order of production and the order for revisiting earlier steps |
| Review criteria | Set the criteria for checking AI output |
| Completion criteria | Define when to stop working |

Turn prompts that depend on individual know-how into reusable procedures.

<div class="page-break"></div>

<h1 align="center">The Evolution of AI Use</h1>
<p class="slide-subtitle">Loop engineering: Design the execution and improvement loops</p>

Structure AI-assisted work so it can cycle through execution, verification, and correction until it meets the stopping condition.

!dot{scale=0.70}
```dot
digraph G {
  graph [rankdir=TB, bgcolor="transparent", margin=0.05, nodesep=0.40, ranksep=0.48];
  node [shape=box, style="rounded,filled", fontname="Hiragino Sans", fontsize=15, margin="0.14,0.08"];
  edge [color="#374151", arrowsize=0.75];

  Run [label="Execute", fillcolor="#eef2ff", color="#4f46e5"];
  Verify [label="Verify", fillcolor="#eef2ff", color="#4f46e5"];
  Fix [label="Correct", fillcolor="#eef2ff", color="#4f46e5"];
  Classify [label="Classify\nrecurring issues", fillcolor="#fff7ed", color="#ea580c"];
  Improve [label="Improve\nthe harness", fillcolor="#fff7ed", color="#ea580c"];
  Next [label="Next run", fillcolor="#fff7ed", color="#ea580c"];

  { rank=same; Run; Verify; Fix; }
  { rank=same; Classify; Improve; Next; }
  Run -> Verify;
  Verify -> Fix;
  Fix -> Run [label="  Inner loop: Until complete", fontname="Hiragino Sans", fontsize=12];
  Verify -> Classify [label="  Results", fontname="Hiragino Sans", fontsize=12];
  Classify -> Improve;
  Improve -> Next;
  Next -> Run [label="  Outer loop: Into the next run", fontname="Hiragino Sans", fontsize=12];
}
```

This seminar focuses on the **outer improvement loop**,
which uses the results to improve the harness for the next run.

<div class="page-break"></div>

<h1 align="center">Writing Specifications</h1>
<p class="slide-subtitle">Missing specifications weaken the context AI relies on</p>

When specifications or design intent aren't documented,
AI infers the purpose from nearby code, comments, naming, and conversation history.

| What happens | Result |
| --- | --- |
| Specifications are missing | AI infers the intended purpose |
| Comments are ambiguous | AI treats comments as fragments of the specification |
| Experts' tacit knowledge is lost | Errors can't be corrected using that knowledge |
| Bugs are introduced during conversion | The bugs surface only during post-implementation checks |

A mistaken inference can carry an incorrect specification into the implementation.

Related research and concepts

| Concept | Relevance |
| --- | --- |
| Context Rot | Documents supplied as context to AI become outdated |
| Requirement Ambiguity | Ambiguous requirements reduce the quality of generated code |
| Tacit Knowledge Loss | Experts' tacit knowledge is lost |
| Spec-Driven Development | The specification serves as a primary deliverable |

<div class="page-break"></div>

<h1 align="center">Writing Specifications</h1>
<p class="slide-subtitle">Why write specifications? To reduce the risk of AI filling in the gaps</p>

AI can take missing information
and fill in the gaps with plausible assumptions.

Those assumptions become a risk when specifications are missing.

| What happens | Risk |
| --- | --- |
| AI makes provisional decisions on open issues | Decisions that should be made by people go unnoticed |
| AI adds out-of-scope features | Convenience features outside the specification creep in |
| AI ignores constraints | Implementation convenience drives decisions |
| AI reproduces existing bugs | Bugs become fixed as specified behavior |
| Code becomes the sole source of truth | The reasoning behind decisions becomes impossible to trace later |

<div class="page-break"></div>

<h1 align="center">Writing Specifications</h1>
<p class="slide-subtitle">Keep documentation alongside code as a source of truth so there's somewhere to turn when problems arise</p>

When code becomes the sole source of truth, the reasoning behind decisions becomes impossible to trace later.

| Problem | Where to look |
| --- | --- |
| The user's goal was misunderstood | Requirements, pre-specification notes |
| Screens or interactions differ from expectations | UI specification |
| Calculations or validation differ from expectations | Business-layer specification |
| The implementation approach differs from what was intended | Implementation prompt |
| Expected test results are derived from the code | Specifications, three-document set |
| Comments are ambiguous | Design intent, prohibitions, migration rules |

Writing specifications gives you somewhere to turn when problems arise.

<div class="page-break"></div>

<h1 align="center">Writing Specifications</h1>
<p class="slide-subtitle">The purpose of specifications: Define what people decide and what they delegate to AI</p>

Giving AI something to build is only one purpose of writing specifications.

Specifications also control the scope of decisions AI can make.

!dot{scale=0.80}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.05, nodesep=0.55, ranksep=0.75];
  node [shape=box, style="rounded,filled", fillcolor="#f8fafc", color="#64748b", fontname="Hiragino Sans", fontsize=17, margin="0.16,0.10"];
  edge [color="#374151", arrowsize=0.75];

  Human [label="People\ndecide"];
  Spec [label="Make decisions explicit\nin the specification"];
  AI [label="AI does\nthe work"];
  Review [label="People review\nthe work"];

  Human -> Spec -> AI -> Review;
}
```

Distinguish the work delegated to AI from the decisions reserved for people.

<div class="page-break"></div>

<h1 align="center">Writing Specifications</h1>
<p class="slide-subtitle">Keeping requirements, specifications, constraints, implementation, testing, and review distinct</p>

| Area | Purpose |
| --- | --- |
| Requirements | What users want to do |
| Specifications | What must be satisfied |
| Constraints | What limits or conditions the implementation must respect |
| Implementation | How the specifications are translated into code |
| Testing | How to verify that the implementation meets the specifications |
| Review | What criteria to use when evaluating AI output |

Keeping these areas distinct makes it clear where to look when problems arise.

<div class="page-break"></div>

<h1 align="center">Application Generation Workflow</h1>
<p class="slide-subtitle">Workflow overview: Specifications before implementation, followed by testing, review, and design</p>

!dot{scale=0.66}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.03, nodesep=0.18, ranksep=0.45];
  node [shape=box, style="rounded,filled", fillcolor="#eef2ff", color="#4f46e5", fontname="Hiragino Sans", fontsize=12, margin="0.09,0.06"];
  edge [color="#374151", arrowsize=0.55];

  Req [label="Requirements"];
  ReviewReq [label="Requirements Definition\nReview"];
  Memo [label="Pre-specification\nNotes"];
  Three [label="Three-document\nSet"];
  Prompt [label="Implementation\nPrompt"];
  Code [label="Application\nImplementation"];
  Test [label="Test\nVerification"];
  Review [label="Implementation\nReview"];
  Contract [label="Implementation\nDesign Contract"];
  Design [label="Application\nDesign Document"];
  DesignReview [label="Design Document\nReview"];
  Back [label="Revisit the\nSpecifications if Needed"];

  Req -> ReviewReq -> Memo -> Three -> Prompt -> Code -> Test -> Review -> Contract -> Design -> DesignReview -> Back;
}
```

Implementation comes after requirements review and specification.

The workflow connects specification, implementation, testing, review, and design.

The implementation design contract tracks how the specifications map to the code.

The application design document records the overall design based on the reviewed implementation.

<div class="page-break"></div>

<h1 align="center">Application Generation Workflow</h1>
<p class="slide-subtitle">Adding AI to selected steps in an existing process</p>

Each part of the workflow can be used independently.

| Step to use on its own | When to use it |
| --- | --- |
| Requirements definition review | Check for ambiguous requirements |
| Pre-specification notes | Organize requirements and identify open issues |
| Three-document set | Organize the specifications and identify what to test for an application with a UI |
| Review after code generation | Decide whether to accept AI-generated code |
| Implementation design contract and application design document | Connect previously generated code to existing design artifacts |

You can use individual steps to strengthen weak points in an existing process.

<div class="page-break"></div>

<h1 align="center">Application Generation Workflow</h1>
<p class="slide-subtitle">Using pre-specification notes as the source of truth for decisions before drafting detailed specifications</p>

Before drafting detailed specifications, create a concise source of truth for decisions. The pre-specification notes and the three-document set are logically equivalent and can be converted from either format to the other.
The notes have about 17% fewer lines and 30% fewer characters than the three-document set, making them easier to review.

| What to record | What it clarifies |
| --- | --- |
| Purpose | What the application is for |
| Users | Who will use it |
| Input | What it accepts |
| Display | What it shows |
| Rules | Which decisions must be followed |
| Out of scope | What to leave out |
| Open issues | Which decisions the AI must leave open |

<div class="page-break"></div>

<h1 align="center">Application Generation Workflow</h1>
<p class="slide-subtitle">The three-document set divides the specification for an application with a UI into 3 parts</p>

Divide the specification for an application with a UI into 3 parts.

| Document | What it covers |
| --- | --- |
| Use-case specification | User goals, interaction scenarios, and success criteria |
| UI specification | Screens, inputs, displayed information, user actions, and error messages |
| Business-layer specification | Validation, calculations, persistence, and state changes |

Keep UI concerns separate from business rules.

This also makes it easier to identify what to test.

<div class="page-break"></div>

<h1 align="center">Application Generation Workflow</h1>
<p class="slide-subtitle">Protecting critical logic outside the UI with separate specifications</p>

Decide which logic needs its own specification when reviewing the business-layer specification.

Keep the three-document set and give only the critical logic its own specification.

| Examples of critical logic | Where to specify it |
| --- | --- |
| Monetary calculations | Header definitions, VDM-SL |
| State transitions | Header definitions, VDM-SL |
| Input validation and normalization | Header definitions, VDM-SL |
| Authorization decisions | Header definitions, VDM-SL |
| Operations with many boundary values | Header definitions, VDM-SL |

Record decisions about which logic to specify separately in the pre-specification notes.

<div class="page-break"></div>

<h1 align="center">Application Generation Workflow</h1>
<p class="slide-subtitle">Using the implementation prompt to pass reviewed specifications to code generation</p>

The implementation prompt goes beyond a simple request to “write the code.”

Convert the reviewed specifications into a form the AI can use to generate code. This improves the accuracy and quality of the generated code.

| What to specify | Why |
| --- | --- |
| Implementation approach | Guide the AI’s implementation decisions |
| Build approach | Produce a runnable application |
| Testability | Structure the code so it can be verified later |
| Out of scope | Prevent the addition of convenience features |
| Open issues | Prevent premature decisions |

<div class="page-break"></div>

<h1 align="center">Application Generation Workflow</h1>
<p class="slide-subtitle">When the implementation departs from the intent, correct the mismatch upstream</p>

Avoid fixing the problem solely in the code.

Classify each issue by the stage you need to revisit.

!dot{scale=0.82}
```dot
digraph G {
  graph [rankdir=TB, bgcolor="transparent", margin=0.05, nodesep=0.34, ranksep=0.45];
  node [shape=box, style="rounded,filled", fillcolor="#fef2f2", color="#dc2626", fontname="Hiragino Sans", fontsize=16, margin="0.16,0.09"];
  edge [color="#374151", arrowsize=0.7];

  Issue [label="Implementation Departs from Intent"];
  Memo [label="Revisit the Pre-specification Notes"];
  Three [label="Revisit the Three-document Set"];
  Prompt [label="Revisit the Implementation Prompt"];
  Code [label="Fix the Code"];

  Issue -> Memo -> Three -> Prompt -> Code;
}
```

Start with the upstream correction and carry it through to the code.

<div class="page-break"></div>

<h1 align="center">Teacher-Worker engineering</h1>
<p class="slide-subtitle">Related approaches and how their roles fit together</p>

Teacher-Worker engineering overlaps with several existing approaches.

| Related approach | Similarity |
| --- | --- |
| Navigator / Driver | Separates oversight of the approach from implementation |
| Planner / Executor | Separates planning from execution |
| Supervisor / Worker | Separates supervision from execution |
| Critic / Reviewer | Assigns output evaluation to a separate role |

Teacher-Worker engineering brings these roles together under the Teacher.

<div class="page-break"></div>

<h1 align="center">Teacher-Worker engineering</h1>
<p class="slide-subtitle">Separating roles with 2 documents for task instructions and completion reports</p>

Separate the AI roles to keep Loop engineering running reliably.

!dot{scale=0.82}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.05, nodesep=0.58, ranksep=0.7];
  node [shape=box, style="rounded,filled", fontname="Hiragino Sans", fontsize=17, margin="0.18,0.12"];
  edge [color="#374151", arrowsize=0.75];

  Human [label="Human\nSets goals and makes final decisions", fillcolor="#dbeafe", color="#2563eb"];
  Teacher [label="Teacher AI\nManages the broader work context", fillcolor="#fef3c7", color="#d97706"];
  Worker [label="Worker AI\nCreates and verifies deliverables", fillcolor="#dcfce7", color="#16a34a"];

  Human -> Teacher [label="Request\nGoal, background, and constraints", fontname="Hiragino Sans", fontsize=12];
  Teacher -> Human [label="Items to confirm or decide", fontname="Hiragino Sans", fontsize=12];
  Teacher -> Worker [label="worker_task.md\nGoal, source of truth, boundaries, and completion criteria", fontname="Hiragino Sans", fontsize=13];
  Worker -> Teacher [label="worker_report.md\nResults, verification, changes, and open issues", fontname="Hiragino Sans", fontsize=13];
}
```

Start with the human’s goal and use the documents to pass along the information needed for the work.

<div class="page-break"></div>

<h1 align="center">Teacher-Worker engineering</h1>
<p class="slide-subtitle">Generalizing the Teacher role to manage the broader work context</p>

The Teacher manages the direction and boundaries of the work, the evaluation criteria, and the reasoning behind decisions.

| Role the Teacher takes | How it supports the Worker |
| --- | --- |
| Planner | Defines the steps and their order from the three-document set through implementation |
| Navigator | Helps determine where to apply a correction when the answer is unclear |
| Guardian | Enforces specifications, constraints, and boundaries on what may be generated |
| Reviewer | Checks the implementation results and the steps used to produce them |
| Mentor | Explains decisions and the reasons behind them |

The Teacher generalizes these roles by combining them as the situation calls for.

<div class="page-break"></div>

<h1 align="center">Teacher-Worker engineering</h1>
<p class="slide-subtitle">Why the AI that creates deliverables also needs independent oversight of its boundaries</p>

When the AI that creates the deliverables also improves the harness, the boundaries are easier to erode.

| Common failure | How the Teacher AI handles it |
| --- | --- |
| Rewriting specifications to make implementation easier | Keep specifications separate from implementation |
| Relaxing constraints | Enforce the applicable constraints |
| Implementing out-of-scope features | Protect items excluded from generation |
| Addressing the issue solely in code | Take the issue back to the specifications |
| Mixing individual fixes with process improvements | Make decisions about process improvements separately |

<div class="page-break"></div>

<h1 align="center">Teacher-Worker engineering</h1>
<p class="slide-subtitle">Defining what generation may overwrite and what it must protect</p>

Distinguish between items that can be overwritten repeatedly and items that must be protected.

| Category | Examples |
| --- | --- |
| In scope for generation | Core application, UI code, sample implementations |
| Excluded from generation | Shared libraries, platform adaptation layer |
| Protected by separate specifications | Header definitions and VDM-SL for critical logic |

Preserve knowledge outside the generation boundary so it survives each round of generation.

<div class="page-break"></div>

<h1 align="center">Teacher-Worker engineering</h1>
<p class="slide-subtitle">Using Consultant AI for one-off checks outside the active work context</p>

Use a separate context for checks you want to keep outside the active work context.

| Role | What it does | What it does not do |
| --- | --- | --- |
| Teacher AI | Manages the workflow, boundaries, and evaluation criteria | Directly creates deliverables |
| Worker AI | Creates deliverables within the defined process | Changes the workflow |
| Consultant AI | Conducts one-off research, checks facts, and provides expert advice | Directly changes deliverables or the workflow |

The Consultant AI sends its answers back to the human, who incorporates only what the main task needs.

**Related Research**

| Research | Similarity | Difference from this approach |
| --- | --- | --- |
| Consultant Agent / TB-CSPN | Separates interpretation, organization, and advice from the Worker | Uses a standing intermediary |
| KAMAC | Adds specialist agents as needed | Specialists collaborate within a team |
| AutoGen | Defines roles and conversation patterns separately | Does not give the consultant a dedicated role name |

<div class="page-break"></div>

<h1 align="center">Summary</h1>
<p class="slide-subtitle">Today’s progression on one slide</p>

Here are today’s main takeaways.

| Topic | In brief |
| --- | --- |
| Prompt | Refine how you frame 1 request |
| Context | Provide the context needed for the task |
| Harness | Create a reusable framework for the work |
| Loop | Repeat the process and use each run’s results to improve the next one |
| Specification | Define which decisions the AI can make |
| Teacher-Worker | Separate creating deliverables from enforcing boundaries |

<div class="page-break"></div>

<h1 align="center">References</h1>
<p class="slide-subtitle">Stages of AI use and related concepts</p>

These established concepts are closely related to the framework presented today.

| Concept | Focus |
| --- | --- |
| Prompt engineering | Design 1 input or instruction |
| Context engineering | Design the context, constraints, and source of truth supplied to the AI |
| Harness engineering | Design the framework in which the AI operates |
| Loop engineering | Design an iterative process with goals, verification, stopping criteria, and improvement |

Harness and Loop engineering are relatively recent, practice-oriented concepts.

<div class="page-break"></div>

<h1 align="center">References</h1>
<p class="slide-subtitle">Research concepts related to AI context degradation when specifications are missing</p>

These concepts are related to the degradation of AI context when specifications are missing.

| Concept | Relevance |
| --- | --- |
| Context Rot | The problem of context documents for AI becoming outdated |
| Requirement Ambiguity | The problem of ambiguous requirements reducing the quality of generated code |
| Tacit Knowledge Loss | The problem of losing the tacit knowledge of experienced practitioners |
| Spec-Driven Development | An approach that treats specifications as primary deliverables |

Here, Context Rot refers primarily to context documents becoming outdated.

<div class="page-break"></div>

<h1 align="center">Reference</h1>
<p class="slide-subtitle">How the generalized Teacher role combines functions from existing role divisions</p>

The Teacher takes on functions from existing role divisions as the situation calls for.

| Existing role division or function | Role the Teacher takes on |
| --- | --- |
| Planner / Executor | The Planner defines the steps and their order |
| Navigator / Driver | The Navigator guides the work and identifies where changes belong |
| Supervisor / Worker | The Guardian upholds the specification and keeps out-of-scope material outside the generation process |
| Critic / Reviewer | The Reviewer evaluates deliverables and work procedures |
| Knowledge transfer and guidance | The Mentor explains the reasoning behind decisions |

The Teacher combines only the functions associated with each method’s division of roles.

<div class="page-break"></div>

<h1 align="center">Reference Links</h1>
<p class="slide-subtitle">AI use and specifications (prompts, context, harnesses, loops, and missing specifications)</p>

| Concept | Source |
| --- | --- |
| Prompt engineering | [OpenAI Prompt engineering](https://developers.openai.com/api/docs/guides/prompt-engineering) |
| Context engineering | [Context Engineering](https://arxiv.org/abs/2604.04258) |
| Harness engineering | [AI Harness Engineering](https://arxiv.org/abs/2605.13357) |
| Loop engineering | [Engineering the Loops](https://arxiv.org/abs/2607.00038) |
| Context Rot | [Context Rot in AI-Assisted Software Development](https://arxiv.org/abs/2606.09090) |
| Requirement Ambiguity | [Requirement Ambiguity and LLM Code Generation](https://arxiv.org/abs/2604.21505) |

<div class="page-break"></div>

<h1 align="center">Reference Links</h1>
<p class="slide-subtitle">Knowledge, specifications, and role separation (tacit knowledge, specifications, formal methods, and role separation)</p>

| Concept | Source |
| --- | --- |
| Tacit Knowledge Loss | [Knowledge Lever Risk Management](https://arxiv.org/abs/2604.23257) |
| Spec-Driven Development | [Spec-Driven Development](https://arxiv.org/abs/2602.00180) |
| VDM-SL / VDM | [Vienna Development Method](https://en.wikipedia.org/wiki/Vienna_Development_Method) |
| Navigator / Driver | [Pair programming](https://en.wikipedia.org/wiki/Pair_programming) |
| Planner / Executor | [Plan-then-Execute LLM Agents](https://arxiv.org/abs/2509.08646) |
| Supervisor / Worker | [Autonoma](https://arxiv.org/abs/2603.19270) |
| Critic / Reviewer | [CRITIC](https://arxiv.org/abs/2305.11738) |
| Consultant Agent | [An organizational theory for multi-agent interactions](https://link.springer.com/article/10.1007/s10791-025-09667-2) |
| Dynamic Expert Recruitment | [KAMAC](https://aclanthology.org/2025.emnlp-main.1699/) |
| Multi-Agent Framework | [AutoGen](https://www.microsoft.com/en-us/research/publication/autogen-enabling-next-gen-llm-applications-via-multi-agent-conversation-framework/) |

<div class="page-break"></div>

<h1 align="center">Q/A</h1>
<p class="slide-subtitle">Questions and Answers</p>

Here are some topics for questions.

| Topic | Example |
| --- | --- |
| Getting started | Where should I start applying this in my own work? |
| Scope of delegation | How much should I delegate to AI? |
| Existing code | How can I reconstruct the specification from existing code? |
| Review | What should people decide during review? |
| Operations | How granular should the workflow steps be? |
