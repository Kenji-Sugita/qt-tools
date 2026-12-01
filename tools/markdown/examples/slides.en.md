---
genpdf:
  Format: slides
  Title: |-
    Qt for Python
    Introduction
  Subtitle: |-
    Version 1.0
    Basic Usage
  Author: SRA, Inc.
  Date: 2024-06-01
  Page_Numbers: true
  Background:
    Image: qt-footer-logo-band.svg
    Target: all
    Size: 100%
    Position: bottom center
    Repeat: no-repeat
    Opacity: 1
---

<!-- slide -->
<h1 align="center">Introduction and Overview</h1>
<p class="slide-subtitle">Purpose and use cases</p>

This sample demonstrates the basic features for creating PDF slides.

## What You Can Do with This Template

- Generate a slide PDF with a title
- Create slides that simulate revealing bullet points one at a time
- Use cover images, callouts, and speaker notes together

### Incremental Reveal Example

!incremental-list
- Start with the purpose and an overview
- Introduce and explain one key point at a time
- Finish by moving on to the slide with more details

<div class="page-break"></div>

<!-- slide -->
<h1 align="center">Demo Highlights</h1>
<p class="slide-subtitle">The order in which we’ll cover the features</p>

This slide previews the highlights of the sample.

!callout{type=note title=What We’ll Cover Next}
  We’ll look at the cover image, incremental reveals, code display, the footer, and speaker notes, in that order.

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">The Installation Screen</h1>
<p class="slide-subtitle">A walkthrough using the installation screen</p>

!cover-image{path=../images/qt-installation-01.png alt=Qt-installation caption=Installation screen width=82%}
!notes{
    Start with an overview of the installation process
    Review the required tools while showing the screen
    Follow up on the walkthrough in the next live demo
}

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Revealing an Explanation Step by Step</h1>

---

First, let’s check which tools we need.  
You can get started once you have Python and Node.js.  
!pause
Next, we’ll show the basic `genpdf` command.  
To generate a PDF, just specify the Markdown input file.  
Finally, we’ll introduce the extension directives.  
!notes{Cover the detailed steps in the next live demo}

!footer{Sample for internal sharing}

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">SVG VU Meter Example</h1>

---

!svg{path=../images/vu-background.svg alt=VU meter caption=VU meter width=38% align=center}

!callout{type=note title=Note}
  `!svg` places an SVG file as a figure and lets you specify its width, caption, and alignment.

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">SVG Keyboard Example</h1>

---

!svg{path=../images/us-keyboard-white.svg alt=US keyboard caption=US keyboard width=92% align=center}

!callout{type=note title=Note}
  Giving a wide SVG, such as this keyboard, its own slide makes the details easier to see.

<!-- slide -->
<div class="page-break"></div>
!font-size{10}
<h1 align="center">Code Example and Caution</h1>

---

```c++
#include <QApplication>
#include <QPushButton>

int main(int argc, char** argv)
{
    QApplication app(argc, argv);

    QPushButton button("Click me");
    QObject::connect(&button, &QPushButton::clicked, &app, QApplication::quit);
    button.show();

    return app.exec();
}
```

!callout{type=warning title=Caution}
  This code is for illustration.
  Add exception handling for production use.

This slide shows how to use a code block and a callout together.  
The sample keeps the code minimal for readability.  

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Key Options</h1>

---

| Option | Example | Purpose |
| ------ | ------- | ------- |
| `--format slides` | `genpdf --format slides slides.md` | Use a landscape layout for slides |
| `--format book` | `genpdf --format book book.md` | Use a portrait layout for documents |
| `--title` | `--title "Introduction to Qt for Python"` | Override the cover title |
| `--copyright` | `--copyright "2024 Example, Inc."` | Add a shared footer |
| `--output` | `--output out/demo.pdf` | Change the output path |

!callout{type=success title=Example Use}
  The slide sample lets you see incremental reveals, speaker notes, and footers in one place.

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Mermaid Diagram Example</h1>

---

```mermaid
flowchart LR
  Start([Start]) --> Check{Slide format?}
  Check -->|Yes| Slides[Use the slides template]
  Check -->|No| Book( Use the book template )
  Slides --> Render([Generate HTML])
  Book --> Render
  Render --> Pdf((Output PDF))
```

!callout{type=note title=Note}
  You can write Mermaid diagrams in fenced code blocks with the `mermaid` language identifier and choose different node shapes.

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Mermaid Node Shapes</h1>

---

!mermaid{align=center scale=0.75}
```mermaid
flowchart TD
  A[Rectangle]
  B(Rounded rectangle)
  C([Stadium])
  D{Decision}
  E((Circle))

  A --> B --> C --> D --> E
```

!callout{type=note title=Note}
  To focus on the shapes, arrange them on a single slide like this so they’re easy to compare.

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Right-Aligned Mermaid Diagram Example</h1>

---

!columns{widths=2,1}
:::column
This slide places the diagram in the upper right alongside the body text.  
The layout is designed for readers to start with the explanation on the left and then look at the decision diagram on the right.

- The diagram starts at the top of the slide
- The body text stays in the left column
- The layout makes it easy to check whether the diagram and the note compete for space

!callout{type=note title=Note}
  This layout gives the left column more space, omits the divider, and places the diagram at the top of the right column.
:::
:::column
!mermaid{align=right scale=0.85}
```mermaid
flowchart TD
  A[Input] --> B{Decision}
  B -->|Yes| C[Continue processing]
  B -->|No| D[Stop processing]
```
:::
!end-columns

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Graphviz DOT Diagram Example</h1>

---

!dot{align=center scale=0.8}
```dot
digraph G {
  graph [rankdir=LR]
  node [shape=box, style="rounded,filled", fillcolor="#eef6ff", color="#6b8fb3"]
  edge [color="#4b5563"]

  source [label="Markdown"]
  parse [label="Expand custom syntax"]
  dot [label="dot -Tsvg", shape=diamond, fillcolor="#fff7ed", color="#d97706"]
  pdf [label="PDF", shape=doublecircle, fillcolor="#ecfdf5", color="#059669"]

  source -> parse -> dot -> pdf
}
```

!callout{type=note title=Note}
  If the `dot` command is available, you can embed Graphviz DOT code blocks as diagrams.

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">DOT Dependency Diagram Example</h1>

---

!dot{align=center scale=0.75}
```dot
digraph G {
  graph [rankdir=LR]
  node [shape=box, style="rounded,filled", fillcolor="#f8fafc", color="#64748b"]
  edge [color="#475569"]

  cli [label="CLI"]
  parser [label="front matter"]
  expander [label="Expand Markdown"]
  graphviz [label="Graphviz", fillcolor="#fff7ed", color="#d97706"]
  renderer [label="Output PDF"]

  cli -> parser -> expander -> renderer
  expander -> graphviz -> renderer
}
```

!callout{type=note title=Note}
  DOT works well for automatically laying out dependencies and processing pipelines.

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">DOT State Transition Diagram Example</h1>

---

!dot{align=center scale=0.75}
```dot
digraph G {
  graph [rankdir=LR]
  node [shape=circle, style=filled, fillcolor="#eef6ff", color="#6b8fb3"]
  edge [color="#4b5563"]

  start [label="Start", shape=doublecircle, fillcolor="#ecfdf5", color="#059669"]
  edit [label="Editing"]
  render [label="Generating"]
  done [label="Done", shape=doublecircle, fillcolor="#ecfdf5", color="#059669"]
  error [label="Error", fillcolor="#fff1f2", color="#be123c"]

  start -> edit
  edit -> render [label="Run genpdf"]
  render -> done [label="Success"]
  render -> error [label="Failure"]
  error -> edit [label="Revise"]
}
```

!callout{type=note title=Note}
  You can also use DOT to write readable diagrams with explicit labels for states and transitions.

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Two-Column Example</h1>

---

!columns{divider}
:::column
### Left Column

- Key introductory points
- Precautions
- Next steps
:::
:::column
### Right Column

!callout{type=note title=Note}
  You can use standard Markdown inside columns.
:::
!end-columns

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Three-Column Example</h1>

---

!columns{divider}
:::column
### Overview

- Purpose
- Scope
:::
:::column
### Steps

1. Prepare
2. Run
3. Verify
:::
:::column
### Additional Information

!callout{type=note title=Note}
  You can use standard Markdown in a three-column layout too.
:::
!end-columns

<!-- slide -->
<div class="page-break"></div>
### Implementation Code Excerpt

!fit-code
```python
def build_pdf(source: str) -> None:
    print(f"render: {source}")
    print("apply template")
    print("write pdf 01")
    print("write pdf 02")
    print("write pdf 03")
    print("write pdf 04")
    print("write pdf 05")
    print("write pdf 06")
    print("write pdf 07")
    print("write pdf 08")
    print("write pdf 09")
    print("write pdf 10")
    print("write pdf 11")
    print("write pdf 12")
    print("write pdf 13")
    print("write pdf 14")
    print("write pdf 15")
    print("write pdf 16")
    print("write pdf 17")
    print("write pdf 18")
    print("write pdf 19")
    print("write pdf 20")
```

!callout{type=note title=Note}
  Use `!fit-code` when you want to fit a longer code block on a single slide.

!include-code{path=../src/main.py lang=python}
