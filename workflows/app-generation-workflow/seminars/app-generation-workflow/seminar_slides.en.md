---
genpdf:
  format: slides
  title: |-
    Application Generation Workflow
    (General-Purpose Draft)
  subtitle: |-
    From Requirements to a Working Qt App
  author: Kenji Sugita
  version: 0.1.0
  date: 2026-07-17
  font_size: 20px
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
    cell_padding: "0.35em 0.55em"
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

<h1 align="center">Today's Agenda</h1>
<p class="slide-subtitle">A 60-minute session with separate presentation and demo segments</p>

| Segment | Time | Topics |
| --- | ---: | --- |
| Before the demo | 8 minutes | Purpose, workflow overview, and the three-document set |
| Demo | 30 minutes | From requirements through code generation, build, and execution |
| After the demo | 7 minutes | Later stages, how to revisit earlier decisions, and other ways to apply the workflow |
| Q/A | 15 minutes | Discuss how to apply the workflow to your project |

In the demo, we'll trace how decisions captured in the requirements show up in the running app.

<div class="page-break"></div>

<h1 align="center">Today's Goal</h1>
<p class="slide-subtitle">Trace the decisions that turn requirements into a working app</p>

Today we'll look beyond how quickly AI can generate code.

We'll refine the requirements in stages to narrow the scope of the decisions AI can make.

| Topic | Takeaway |
| --- | --- |
| Document roles | Know when to use the pre-specification notes and the three-document set |
| Demo | Follow the workflow from requirements through code generation, build, and execution |
| Revisiting decisions | Take mismatches with the intended behavior back to the appropriate upstream document |
| Application | Decide where to start in your own project |

<div class="page-break"></div>

<h1 align="center">Generating Code Directly Turns Assumptions into Specifications</h1>
<p class="slide-subtitle">Keep decisions the requirements leave unspecified in human hands</p>

When the requirements leave gaps, AI fills them in to move forward with implementation.

| Situation | Result |
| --- | --- |
| Input conditions are ambiguous | AI decides on the boundary values |
| Nothing is explicitly out of scope | AI builds more functionality than necessary |
| UI details and business rules are mixed together | It becomes unclear where to make corrections |
| Corrections are made only in the code | The decisions don't carry over to the next generation run |

A longer prompt is no substitute for documenting decisions separately.

<div class="page-break"></div>

<h1 align="center">Move from Requirements to Implementation in Stages</h1>
<p class="slide-subtitle">Each stage sets the scope of decisions for the next</p>

!dot{scale=0.74}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.04, nodesep=0.34, ranksep=0.55];
  node [shape=box, style="rounded,filled", fontname="Hiragino Sans", fontsize=15, margin="0.12,0.08"];
  edge [color="#374151", arrowsize=0.7];

  Req [label="Requirements", fillcolor="#fff7ed", color="#ea580c"];
  Review [label="Requirements\nDefinition Review", fillcolor="#fff7ed", color="#ea580c"];
  Memo [label="Pre-specification\nnotes", fillcolor="#eff6ff", color="#2563eb"];
  Specs [label="Three-document set", fillcolor="#ecfdf5", color="#059669"];
  Prompt [label="Implementation\nprompt", fillcolor="#f5f3ff", color="#7c3aed"];
  Code [label="Code generation", fillcolor="#f8fafc", color="#64748b"];
  Run [label="Build\nand run", fillcolor="#f8fafc", color="#64748b"];

  Req -> Review -> Memo -> Specs -> Prompt -> Code -> Run;
}
```

The more upstream stages you skip, the more decisions AI has to make on the spot.

<div class="page-break"></div>

<h1 align="center">The Three-Document Set Separates Three Perspectives</h1>
<p class="slide-subtitle">Keep user actions, screens, and business rules separate</p>

| Document | Main focus | What to look for in the demo |
| --- | --- | --- |
| Use-case specification | Goals, user actions, normal flows, and exception flows | Key actions and their outcomes |
| UI specification | Screens, inputs, displayed information, states, and transitions | Input states and error messages |
| Business-layer specification | Calculations, constraints, input validation, and processing | Business rules and boundary values |

Using three documents makes it possible to check for omissions and inconsistencies across them.

<div class="page-break"></div>

<h1 align="center">From Requirements to a Working App</h1>
<p class="slide-subtitle">The demo covers everything from requirements through building and running the app</p>

| Step | Demo activity | Main focus |
| ---: | --- | --- |
| 1 | Examine the requirements | `requirement.txt` |
| 2 | Review the requirements definition | Gaps, contradictions, assumptions, and open issues |
| 3 | Create the pre-specification notes | `source_memo.md` |
| 4 | Create the three-document set | Use-case specification, UI specification, and business-layer specification |
| 5 | Create the implementation prompt | `implementation_prompt.md` |
| 6 | Generate code | `include/`, `src/` |
| 7 | Build and run the app | Screens, user actions, and results |

The demo focuses on how decisions carry through the documents into the implementation, regardless of how much code is generated.

<div class="page-break"></div>

<h1 align="center">Demo 1/7　Examine the Requirements</h1>
<p class="slide-subtitle">【Requirements】 → Review → Pre-specification notes → Three-document set → Implementation instructions → Code → Execution</p>

| Checkpoint | Details |
| --- | --- |
| What to do now | Open `requirement.txt` and get an overview of the requirements |
| What to look for | Purpose, inputs, displayed information, business rules, what's out of scope, and open issues |
| When to proceed | One business rule has been selected to trace through to the app's runtime behavior |

Skim the document and choose one decision to trace in the demo.

<div class="page-break"></div>

<h1 align="center">Demo 2/7　Review the Requirements Definition</h1>
<p class="slide-subtitle">Requirements → 【Review】 → Pre-specification notes → Three-document set → Implementation instructions → Code → Execution</p>

During the requirements definition review, ask AI to list the following.

| What to flag | What people decide |
| --- | --- |
| Gaps | Whether to add the missing details before implementation |
| Contradictions | Which version becomes the official requirement |
| Assumptions | Whether AI can make the decision |
| Open issues | Whether to resolve them now or put them out of scope |

A person checks the AI review findings before incorporating them into the requirements.

**When to proceed**

Resolve any gaps, contradictions, and open issues that affect the three-document set or the implementation.

<div class="page-break"></div>

<h1 align="center">Demo 3/7　Pre-specification Notes</h1>
<p class="slide-subtitle">Requirements → Review → 【Pre-specification notes】 → Three-document set → Implementation instructions → Code → Execution</p>

The pre-specification notes gather the material needed to write the formal specifications.

| What to capture | Purpose |
| --- | --- |
| Purpose and users | Establish why the app is being built |
| Inputs, displayed information, and actions | Establish consistent expectations for the app's observable behavior |
| Business rules | Keep the rules visible outside the implementation |
| What's out of scope | Prevent unnecessary implementation |
| Open issues and where to record decisions | Keep track of what to update once decisions are made |

**When to proceed**

After the AI review, a person checks and finalizes what goes into the three-document set.

<div class="page-break"></div>

<h1 align="center">Demo 4/7　The Three-Document Set</h1>
<p class="slide-subtitle">Requirements → Review → Pre-specification notes → 【Three-document set】 → Implementation instructions → Code → Execution</p>

!dot{scale=0.78}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.05, nodesep=0.48, ranksep=0.65];
  node [shape=box, style="rounded,filled", fontname="Hiragino Sans", fontsize=16, margin="0.15,0.09"];
  edge [color="#374151", arrowsize=0.75];

  UC [label="Use-case specification\nUser actions", fillcolor="#eff6ff", color="#2563eb"];
  UI [label="UI specification\nScreen states", fillcolor="#ecfdf5", color="#059669"];
  BL [label="Business-layer specification\nProcessing rules", fillcolor="#fff7ed", color="#ea580c"];
  Action [label="One key user action", fillcolor="#f5f3ff", color="#7c3aed"];

  UC -> Action;
  UI -> Action;
  BL -> Action;
}
```

If the specifications conflict, go back to the upstream documents before proceeding with implementation.

**When to proceed**

After the AI review, a person confirms that there are no major contradictions or open issues.

<div class="page-break"></div>

<h1 align="center">Demo 5/7　Implementation Prompt</h1>
<p class="slide-subtitle">Requirements → Review → Pre-specification notes → Three-document set → 【Implementation instructions】 → Code → Execution</p>

| Specifications | Implementation prompt |
| --- | --- |
| Define what the implementation must satisfy | Identify which documents to use for implementation |
| Describe behavior visible to users | Specify the working directory and what to generate |
| Define the business rules | Provide implementation constraints and build requirements |

**When to proceed**

The implementation scope, constraints, reference documents, and build requirements are clear.

<div class="page-break"></div>

<h1 align="center">Demo 6/7　Generate Code</h1>
<p class="slide-subtitle">Requirements → Review → Pre-specification notes → Three-document set → Implementation instructions → 【Code】 → Execution</p>

| Checkpoint | Details |
| --- | --- |
| What to do now | Generate code according to the implementation prompt |
| What to look for | `include/`, `src/`, separation of UI and business logic, and external dependencies |
| When to proceed | The required code and build files have been generated |

Check whether the generator added any structure or dependencies outside the specifications simply to make generation easier.

<div class="page-break"></div>

<h1 align="center">Demo 7/7　Build and Run the App</h1>
<p class="slide-subtitle">Requirements → Review → Pre-specification notes → Three-document set → Implementation instructions → Code → 【Execution】</p>

| Checkpoint | Details |
| --- | --- |
| What to do now | Configure, build, and run the app |
| What to look for | Valid inputs, invalid inputs, business rules, and boundary conditions |
| When the demo is complete | The app's runtime behavior reflects the decisions made in the requirements |

Along with verifying that the build succeeds, confirm that the decisions we've traced from the requirements are reflected in the running app.

<div class="page-break"></div>

<h1 align="center">What Each Demo Step Accomplishes</h1>
<p class="slide-subtitle">Treat the steps in the demo as a reusable workflow</p>

| What we did in the demo | Role in the workflow |
| --- | --- |
| Examined the requirements | Reduce how much AI has to infer |
| Reviewed the requirements definition | Put decisions about gaps, contradictions, and open issues back in human hands |
| Created the pre-specification notes | Lay the groundwork for decisions |
| Created the three-document set | Separate user actions, UI, and business rules |
| Created the implementation prompt | Carry the reviewed specifications into implementation |
| Generated code | Produce deliverables within the constraints |
| Built and ran the app | Check whether the generated result is acceptable |

Next we'll cover the later stages we skipped in the demo and other ways to apply the workflow.

<div class="page-break"></div>

<h1 align="center">A Successful Build Is One Step in the Workflow</h1>
<p class="slide-subtitle">Quality checks and design documentation follow code generation</p>

!dot{scale=0.76}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.04, nodesep=0.38, ranksep=0.6];
  node [shape=box, style="rounded,filled", fontname="Hiragino Sans", fontsize=15, margin="0.13,0.08"];
  edge [color="#374151", arrowsize=0.72];

  Run [label="Build\nand run", fillcolor="#f8fafc", color="#64748b"];
  Test [label="Write and\ncheck tests", fillcolor="#eff6ff", color="#2563eb"];
  Review [label="Review the\nimplementation", fillcolor="#fff7ed", color="#ea580c"];
  Contract [label="Implementation\ndesign contract", fillcolor="#ecfdf5", color="#059669"];
  Design [label="Application\ndesign document", fillcolor="#f5f3ff", color="#7c3aed"];

  Run -> Test -> Review -> Contract -> Design;
}
```

If you find any major inconsistencies, return to the specifications before documenting the design.

<div class="page-break"></div>

<h1 align="center">Trace mismatches in intent back to where the decision was made</h1>
<p class="slide-subtitle">Check the requirements and bring the documents into alignment, starting at the appropriate upstream level</p>

!dot{scale=0.72}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.04, nodesep=0.34, ranksep=0.55];
  node [shape=box, style="rounded,filled", fontname="Hiragino Sans", fontsize=15, margin="0.12,0.08"];
  edge [color="#374151", arrowsize=0.7];

  Issue [label="Mismatch in intent", fillcolor="#fee2e2", color="#dc2626"];
  Req [label="Check the requirements", fillcolor="#fff7ed", color="#ea580c"];
  Memo [label="Pre-specification\nnotes", fillcolor="#eff6ff", color="#2563eb"];
  Specs [label="Three-document set", fillcolor="#ecfdf5", color="#059669"];
  Prompt [label="Implementation\nprompt", fillcolor="#f5f3ff", color="#7c3aed"];
  Code [label="Code", fillcolor="#f8fafc", color="#64748b"];

  Issue -> Req;
  Req -> Memo [label="If the requirements are correct", fontname="Hiragino Sans", fontsize=12];
  Memo -> Specs -> Prompt -> Code;
}
```

If the requirements themselves are wrong, start by correcting them. If the requirements are correct, start with the pre-specification notes.

<div class="page-break"></div>

<h1 align="center">Adapt the specifications to what you’re working on</h1>
<p class="slide-subtitle">Use a document structure that fits each project</p>

| Project type | How to apply the workflow |
| --- | --- |
| Small app | Keep the documents short and retain the full workflow |
| Large app | Split up the pre-specification notes and break generation into smaller units |
| Existing code | Generate the three-document set from the code to document current behavior |
| Library without a UI | Supplement the specifications with header definitions or VDM-SL |

The amount of documentation matters less than making decisions clear and showing where to go back when something needs to change.

<div class="page-break"></div>

<h1 align="center">Start with the parts your existing process needs</h1>
<p class="slide-subtitle">Keep the existing process and fill in the gaps where decisions get missed</p>

| Current problem | What to apply first |
| --- | --- |
| Missing requirements surface during implementation | Requirements definition review |
| UI and business rules get mixed together | Three-document set |
| AI-generated output is inconsistent | Implementation prompt |
| Fixes are made only in the code | Workflow for correcting mismatches in intent |
| The same problems recur | Review implementation results and improve the procedure |

You can apply part of the workflow to a single problem before adopting it in full.

<div class="page-break"></div>

<h1 align="center">Assign separate roles to building and using the workflow</h1>
<p class="slide-subtitle">Each role needs different context and decision criteria</p>

!dot{scale=0.80}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.05, nodesep=0.55, ranksep=0.7];
  node [shape=box, style="rounded,filled", fontname="Hiragino Sans", fontsize=17, margin="0.16,0.10"];
  edge [color="#374151", arrowsize=0.75];

  Teacher [label="Builds the workflow\nTeacher AI", fillcolor="#fef3c7", color="#d97706"];
  Workflow [label="App generation\nworkflow", fillcolor="#eff6ff", color="#2563eb"];
  Worker [label="Uses the workflow\nWorker AI", fillcolor="#dcfce7", color="#16a34a"];
  Result [label="Execution results\nProblems found", fillcolor="#f8fafc", color="#64748b"];

  Teacher -> Workflow -> Worker -> Result;
  Result -> Teacher [label="People collect and evaluate findings\nImprove the workflow as needed", fontname="Hiragino Sans", fontsize=12];
}
```

| Role | Context | Why keep the roles separate? |
| --- | --- | --- |
| Teacher | Process steps, boundaries, and evaluation criteria that can be reused across tasks | Keep the workflow from changing to suit a single implementation |
| Worker | The requirements, specifications, and code for the target project | Focus on following the established process and producing deliverables |

Using the same context for both roles carries over the assumptions made during generation and prevents independent evaluation of the deliverables.

<div class="page-break"></div>

<h1 align="center">Start with one small feature</h1>
<p class="slide-subtitle">Apply the workflow where decisions tend to vary</p>

Let’s recap.

- Break decisions into stages before generating code from requirements
- Use pre-specification notes and the three-document set to limit what the AI has to infer
- Run tests and review the implementation results even after the build succeeds
- When the implementation diverges from the intent, return to the pre-specification notes and correct the problem upstream
- Try the workflow on one small feature in your own project

Keeping the deliverables along with a record of the decisions and where to revisit them makes the work easier to reuse.

<div class="page-break"></div>

<h1 align="center">Q/A</h1>
<p class="slide-subtitle">Consider how to apply the workflow to your own project</p>

In addition to asking about today’s material, consider asking questions like these.

- Which small feature should I start with?
- Where should I add the workflow to my current process?
- How much should I delegate to AI?
- How can I derive specifications from existing code?
