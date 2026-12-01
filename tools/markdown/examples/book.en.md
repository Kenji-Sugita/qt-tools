---
genpdf:
  Format: book
  Title: Introduction to Qt for Python
  Subtitle: Version 1.0
  Author: SRA, Inc.
  Date: 2024-06-01
  Page_Numbers: true
---

<!-- page -->
!toc

<div class="page-break"></div>

<!-- page -->
# Introduction

This sample document demonstrates the basic features of template-based PDF output.

## What this document covers

- Template-based cover page
- Static table of contents
- Per-page footers

### Intended use cases

The template is intended for converting internal procedures, handouts, and short technical notes to PDF.
!notes{Start by explaining what the document template is for}

- Reuse existing Markdown as is
- Control page breaks manually
- Add as little custom syntax as possible

<div class="page-break"></div>

<!-- page -->
# Image page example

<center>
<img src="../images/qt-installation-01.png" width="600">
</center>

This page shows how an image looks when inserted into the body of a document.  
Relative image paths are resolved from the location of the Markdown file.  
You can also add a footer to an individual page if needed.  
!notes{Use this page to show how an image and a footer can appear together}

!footer{Confidential}

<div class="page-break"></div>

<!-- page -->
# Referencing SVG files

!svg{path=../images/vu-background.svg alt="VU meter" caption="VU meter" width=72% align=center}

!svg{path=../images/us-keyboard-white.svg alt="US keyboard" caption="US keyboard" width=88% align=center}

This page shows how to reference SVG files as figures and specify their width, caption, and alignment.

<div class="page-break"></div>

<!-- page -->
# Code block example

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

!callout{type=important title=Tip}
  On pages with sample code, you can use a callout box
  to highlight additional information.

This page shows how code blocks are displayed in a monospace font.  
This is useful when you want to include code examples in instructional material.  

<!-- page -->
# Options

| Option | Example | Purpose |
| ------ | ------- | ------- |
| `--format book` | `genpdf --format book guide.md` | Use a layout intended for documents |
| `--title` | `--title "Getting Started Guide"` | Override the cover title |
| `--author` | `--author "Example Team"` | Display an author or department name |
| `--date` | `--date 2026-04-12` | Set a specific date on the cover |
| `--output` | `--output dist/guide.pdf` | Change the output location |

!callout{type=note title=Note}
  You can specify options on the command line or in the front matter.

<div class="page-break"></div>
<!-- page -->
# Mermaid diagram example

```mermaid
flowchart TD
  Doc[Markdown document] --> Gen[genpdf]
  Gen --> Html[Convert to HTML]
  Html --> Pdf[Generate PDF]
```

This page shows that you can embed Mermaid diagrams directly in document format as well.

<div class="page-break"></div>
<!-- page -->
# Mermaid node shapes

```mermaid
flowchart TD
  A[Rectangle] --> B{Decision}
  B -->|Yes| C(Rounded rectangle)
  B -->|No| D([Stadium])
  C --> E((Circle))
  D --> E
```

This page shows common Mermaid node shapes and how branches are drawn.

<div class="page-break"></div>
<!-- page -->
# Right-aligned Mermaid diagram example

!mermaid{align=right}
```mermaid
flowchart TD
  A[Input] --> B{Decision}
  B -->|Yes| C[Continue]
  B -->|No| D[Stop]
```

This page shows how to right-align an individual diagram with `!mermaid{align=right}`.

<div class="page-break"></div>
<!-- page -->
# Graphviz DOT diagram example

!dot{align=center scale=0.9}
```dot
digraph G {
  graph [rankdir=LR]
  node [shape=box, style="rounded,filled", fillcolor="#eef6ff", color="#6b8fb3"]
  edge [color="#4b5563"]

  markdown [label="Markdown"]
  genpdf [label="genpdf"]
  graphviz [label="Graphviz dot", shape=diamond, fillcolor="#fff7ed", color="#d97706"]
  pdf [label="PDF", shape=doublecircle, fillcolor="#ecfdf5", color="#059669"]

  markdown -> genpdf -> graphviz -> pdf
}
```

This page shows how to convert a Graphviz DOT diagram to SVG and embed it in a document.

<div class="page-break"></div>
<!-- page -->
# Graphviz DOT dependency diagram

!dot{align=center scale=0.85}
```dot
digraph G {
  graph [rankdir=LR]
  node [shape=box, style="rounded,filled", fillcolor="#f8fafc", color="#64748b"]
  edge [color="#475569"]

  cli [label="CLI"]
  parser [label="front matter parser"]
  markdown [label="Markdown expander"]
  renderer [label="md-to-pdf"]
  graphviz [label="Graphviz", fillcolor="#fff7ed", color="#d97706"]

  cli -> parser
  parser -> markdown
  markdown -> renderer
  markdown -> graphviz
  graphviz -> renderer
}
```

This page shows how to use DOT to represent dependencies between modules or processing steps.

<div class="page-break"></div>
<!-- page -->
# Graphviz DOT state transition diagram

!dot{align=center scale=0.85}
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

This page shows how to represent state transitions in DOT.

<div class="page-break"></div>
<!-- page -->
# Including source code

!include-code{path=../src/main.py lang=python}
!notes{Close by briefly explaining how to use include-code}
