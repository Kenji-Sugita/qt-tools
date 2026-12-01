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


<h1 align="center">Teacher-Worker Coordinator</h1>
<p class="slide-subtitle">Concept: Semiautomated document handoffs</p>

We turn the separation of Teacher and Worker roles into a workflow that can be run.

!dot{scale=0.76}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.04, nodesep=0.55, ranksep=0.65];
  node [shape=box, style="rounded,filled", fontname="Hiragino Sans", fontsize=16, margin="0.17,0.11"];
  edge [color="#374151", arrowsize=0.72, fontname="Hiragino Sans", fontsize=12];

  Human [label="Human\nRequests, approvals, final decisions", fillcolor="#dbeafe", color="#2563eb"];
  Coordinator [label="Teacher-Worker Coordinator\nLaunches, handoffs, state, and stops", fillcolor="#f3e8ff", color="#7e22ce"];
  Teacher [label="Teacher AI\nPlanning, boundaries, and evaluation", fillcolor="#fef3c7", color="#d97706"];
  Worker [label="Worker AI\nCreates and verifies deliverables", fillcolor="#dcfce7", color="#16a34a"];

  Human -> Coordinator [label="Request"];
  Coordinator -> Human [label="Awaiting approval"];
  Coordinator -> Teacher [label="Launch"];
  Teacher -> Coordinator [label="worker_task.md"];
  Coordinator -> Worker [label="Start work"];
  Worker -> Coordinator [label="worker_report.md"];
}
```

| What we automate | What stays under human control |
| --- | --- |
| Launching AI agents, handing off documents, tracking state, and managing stops | Adopting specifications, accepting risk, and making final decisions on important matters |

**Related existing approaches**

| Approach | Similarities | How our approach differs |
| --- | --- | --- |
| Magentic-One | Manages planning, task assignment, and progress | Separates the Teacher and Coordinator roles |
| LangGraph | Handles state persistence, pauses, resumption, and human approval | Uses 2 documents as the source of truth for handoffs |
| OpenAI Agents SDK | Manages agent launches, handoffs, and approvals | Agents do not share the full conversation history |

**We’ll start with a semiautomated workflow that requires human approval at each stage.**
