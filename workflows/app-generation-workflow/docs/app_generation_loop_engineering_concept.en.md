---
genpdf:
  format: slides
  font_size: 20px
  page_numbers: false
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


<h1 align="center">Applying Loop Engineering to the App Generation Workflow</h1>
<p class="slide-subtitle">Concept: Make it repeatable to return to an earlier step</p>

We will add start conditions, stop conditions, and state management to the existing process for returning to an earlier step.

!dot{scale=0.68}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.04, nodesep=0.42, ranksep=0.58];
  node [shape=box, style="rounded,filled", fontname="Hiragino Sans", fontsize=15, margin="0.15,0.09"];
  edge [color="#374151", arrowsize=0.70, fontname="Hiragino Sans", fontsize=11];

  Run [label="Run", fillcolor="#eef2ff", color="#4f46e5"];
  Verify [label="Verify", fillcolor="#eef2ff", color="#4f46e5"];
  Classify [label="Classify the cause", fillcolor="#fef3c7", color="#d97706"];
  Return [label="Choose which step to return to", fillcolor="#fef3c7", color="#d97706"];
  Fix [label="Fix and rerun", fillcolor="#eef2ff", color="#4f46e5"];
  Repeat [label="Recurring issue", fillcolor="#fee2e2", color="#dc2626"];
  Improve [label="Improve the harness", fillcolor="#dcfce7", color="#16a34a"];

  Run -> Verify;
  Verify -> Classify;
  Classify -> Return;
  Return -> Fix;
  Fix -> Run [label="Inner loop: Until complete"];
  Classify -> Repeat [label="Issue recurs"];
  Repeat -> Improve [label="Outer loop"];
  Improve -> Run [label="Use starting with the next run"];
}
```

| Current workflow | With loop engineering |
| --- | --- |
| The procedure specifies which step to return to | Defined conditions determine which step to return to |
| People manage progress | The workflow records its state so it can resume |
| Reviewers determine when the work is complete | Explicit conditions define when to stop and when to ask for human confirmation |
| Each issue is fixed individually | Recurring issues feed back into harness improvements |

**We will start by following the loop definitions manually and automate only the parts that prove stable.**

People decide whether to adopt specifications and make important business decisions.
