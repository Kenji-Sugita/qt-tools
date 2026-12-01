---
genpdf:
  Format: slides
  Title: Introducing icpp and qtcling
  Subtitle: A Toolset for Easier Testing, Prototyping, and Learning in Qt/C++ Development
  Author: SRA, Inc.
  Date: 2026-06-01
  Page_Numbers: true
---

<!-- slide -->
<h1 align="center">icpp and qtcling</h1>

---

## Introduction

- Try things out faster during Qt/C++ development
- Currently supports testing and prototyping with Qt Widgets
- Support for QML / Qt Quick is planned
- Supports macOS / Linux / Windows WSL2
- Run C++ code interactively to check behavior even after the GUI is on screen

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">What This Presentation Covers</h1>

---

`icpp` and `qtcling` make it easier to test, prototype, and learn when working with Qt/C++.

## In Brief

- `qtcling` provides an interactive environment for running C++ / Qt code
- `icpp` makes `qtcling` easier to use in day-to-day development
- The GUI testing environment lets you run C++ code interactively while widgets are on screen

!callout{type=note title=Key Point}
  Qt/C++ developers can quickly try out short snippets and explore widget behavior without creating a project.

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Overview</h1>

---

!dot{align=center scale=0.78}
```dot
digraph G {
  graph [rankdir=LR, nodesep=0.55, ranksep=0.8]
  node [shape=box, style="rounded,filled", fontname="Hiragino Sans", fillcolor="#f8fafc", color="#64748b"]
  edge [fontname="Hiragino Sans", color="#475569"]

  developer [label="Developer", fillcolor="#ecfdf5", color="#059669"]
  ide [label="Qt Creator / VS Code\nProduction development", fillcolor="#eef6ff", color="#6b8fb3"]
  icpp [label="icpp\nEasy-to-use workbench", fillcolor="#fff7ed", color="#d97706"]
  qtcling [label="qtcling\nC++ / Qt execution engine", fillcolor="#fff7ed", color="#d97706"]
  widgets [label="Qt Widgets\nCurrent focus", fillcolor="#f8fafc", color="#64748b"]
  quick [label="QML / Qt Quick\nPlanned support", style="rounded,dashed,filled", fillcolor="#faf5ff", color="#9333ea"]

  developer -> ide [label="Develop production code"]
  developer -> icpp [label="Run quick checks"]
  icpp -> qtcling [label="Submit code to run"]
  qtcling -> widgets [label="Prototype and test"]
  qtcling -> quick [label="Planned expansion"]
  icpp -> ide [label="Apply tested changes"]
}
```

!callout{type=note title=Reading the Diagram}
  Use the IDE for production development and keep icpp and qtcling alongside it for testing and prototyping.

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Challenges in Day-to-Day Development</h1>

---

In C++ / Qt, even checking a small detail can take considerable setup.

## Common Sources of Overhead

- Creating a project
- Configuring CMake and kits
- Waiting for the build
- Letting small test snippets slip into production code

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Benefits</h1>

---

With `icpp` and `qtcling`, you can run quick checks on the spot.

## Benefits for Developers

- See how Qt APIs behave right away
- Try `QString`, `QVariant`, `QWidget`, and other types with short snippets
- Prototype without cluttering the production project
- Check how small pieces of code behave in short iterations
- Use the tools as a prototyping workbench alongside Qt Creator / VS Code

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Current Focus</h1>

---

The tools currently focus on testing C++ / Qt code for Qt Widgets.

## Suitable Uses

- Checking Qt API behavior
- Building small prototypes of `QWidget` components
- Inspecting UI component properties
- Validating small functions and conversions
- Experimenting with Qt/C++ in training or self-study

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Supported Platforms</h1>

---

`icpp` and `qtcling` are designed for use across multiple development environments.

## Platform Support

| Platform | Status |
|---|---|
| macOS | Supported |
| Linux | Supported |
| Windows WSL2 | Supported |

!callout{type=note title=Key Point}
  Windows WSL2 support applies to the WSL2 environment on Windows. Users can run the tools on macOS, Linux, or Windows WSL2, depending on their development setup.

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Future Plans</h1>

---

Support for QML / Qt Quick is planned.

## What This Will Enable

- Try out small Qt Quick components
- Check how QML and C++ work together
- Support a broader range of Qt UI development beyond Qt Widgets
- Support work on both existing Qt assets and new UIs

!callout{type=important title=Key Point}
  The plan is to help Qt Widgets developers iterate faster first, then extend support to QML / Qt Quick.

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">What Is qtcling?</h1>

---

`qtcling` is an environment for running C++ and Qt code interactively.

## What It Does

- Evaluate C++ expressions and run functions on the spot
- Try out Qt types and APIs right away
- Test short snippets without a compiled application

## Summary

`qtcling` is an execution engine for trying out Qt/C++ code right away.

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">What Is icpp?</h1>

---

`icpp` makes it easier to run code interactively with `qtcling` / `cling` in day-to-day development.

## What It Does

- Makes multiline C++ code easier to edit
- Lets you register files so you can easily run them again
- Makes Qt types and widgets easier to inspect
- Makes it easier to examine objects on screen and inspect their properties
- Integrates with external editors and the clipboard

## Summary

`icpp` is a workbench that makes it easier to keep experimenting.

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">GUI Tools in icpp</h1>

---

`icpp` lets you keep testing while the Qt objects you are working with are visible on screen.

## Inspecting Objects on Screen

- The property editor reflects the object's state
- The object list shows the widgets currently displayed
- The picker lets you select an object directly on screen
- You can inspect the selected object's properties and state

!callout{type=note title=Key Point}
  Alongside checking code, you can inspect GUI components as they appear on screen.

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Workflow Tools in icpp</h1>

---

`icpp` provides file management and commands that make test code easier to work with.

## Editing and Managing Files

- Edit files or the input buffer in an external editor
- Register multiple files and rerun them in a specified order
- Get help editing Qt-related files such as `.ui`, `.qrc`, and translation files
- Use short commands to inspect or regenerate generated files
- Use the tools alongside Qt Designer or Qt Linguist to check your work

!callout{type=note title=Key Point}
  You can keep your test snippets organized and run them again as you iterate.

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">icpp Commands</h1>

---

`icpp` provides more than 50 commands for quick inspection, editing, reruns, and diagnostics.

## Command Examples

- `.e` edits a file or the input buffer
- `.run` reruns registered files and input
- `.gen` runs Qt generation tools such as `moc`, `uic`, and `rcc` before rerunning the code
- `.p` displays the value of an expression
- `.ptype` shows the C++ / Qt type of an expression
- `.widgets` lists the widgets currently displayed
- `.inspect` opens a displayed widget in the property editor
- `.uiinfo` shows object names in a `.ui` file
- `.doctor` checks the interpreter, Qt tools, and working directory

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">How icpp and qtcling Work Together</h1>

---

| Role | Tool |
|---|---|
| Run C++ / Qt code | `qtcling` |
| Provide a convenient interface for day-to-day work | `icpp` |
| Develop production code | Qt Creator / VS Code |

## How the Tools Fit Together

- `qtcling` is the execution engine
- `icpp` provides an easy-to-use work environment
- The IDE remains the main tool for production development

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Use Cases</h1>

---

## When to Use the Tools

- Check how a Qt API behaves
- Build and try out a small widget component
- Validate a function before adding it to production code
- Understand the types and behavior of existing code
- Quickly check a code example from an external source

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Workflow for Testing GUI Components</h1>

---

Displaying a widget on screen makes it easier to assess its appearance and state.

## Testing in Short Iterations

- Create a `QWidget`
- Display it
- Inspect its properties and state on the spot
- Try any needed changes in small steps
- Bring the verified changes back into the production project

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">How It Compares With Similar Tools</h1>

---

There are precedents for keeping a GUI visible while repeatedly entering and running code to check its behavior.

## IPython + `%gui qt` + PyQt / PySide

- Similarity — the Qt event loop can run while you test interactively
- Difference — the environment uses Python / Qt in place of C++ / Qt

## Smalltalk / Morphic

- Similarity — you can manipulate live GUI objects while they are on screen
- Difference — the live environment is based on Smalltalk in place of Qt / C++

!callout{type=important title=How It Fits}
  Within the scope of our research, `icpp + qtcling` was the only Qt/C++ work environment we found that lets you continue testing interactively after displaying the GUI.

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Working Alongside an IDE</h1>

---

`icpp` is not a replacement for Qt Creator or VS Code.

| Task | Primary Tool |
|---|---|
| Editing production projects | Qt Creator / VS Code |
| Building, debugging, and releasing | Qt Creator / VS Code |
| Quick API checks | `icpp` + `qtcling` |
| Prototyping widget components | `icpp` + `qtcling` |
| Quickly checking how code examples run | `icpp` + `qtcling` |

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Intended Audience</h1>

---

## Who the Tools Are For

- Qt/C++ development teams
- Companies with existing Qt Widgets code and components
- Departments that teach Qt or provide Qt training
- Developers who use Qt Creator or VS Code every day

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Value for Users</h1>

---

## Expected Benefits

- Spend less time experimenting
- Learn Qt/C++ with less overhead
- Run checks without cluttering production projects
- Check code examples and prototypes more easily
- Leave room to expand from Qt Widgets to QML / Qt Quick

!callout{type=note title=Key Point}
  Giving developers a place to run quick checks locally cuts down on small delays in Qt/C++ development.

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">What to Show in the Demo</h1>

---

## Examples for a Short Demo

- Check the behavior of `QString` or `QVariant`
- Use `.ptype` to check a type
- Edit a small function in an editor and run it again
- Create and display a `QWidget`
- Inspect a widget's properties and state
- Use the property editor to see a change in state
- Use the picker to select an object on screen

## Presentation Focus

Emphasize how much you can try without creating a project.

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Important Notes</h1>

---

`icpp` and `qtcling` are development support tools.

## What They Do Not Replace

- A full-featured IDE
- A build system
- A debugger
- A production testing environment
- A release process

## Where They Fit

Use them alongside your production development tools for testing, prototyping, and learning.

<!-- slide -->
<div class="page-break"></div>
<h1 align="center">Summary</h1>

---

## Key Takeaways

- `qtcling` provides an environment for trying out Qt/C++ code on the spot
- `icpp` makes that environment easier to use in day-to-day development
- The tools are currently useful for testing and prototyping with Qt Widgets
- Support for QML / Qt Quick is planned
- The tools make testing, prototyping, and learning easier in Qt/C++ development

!callout{type=important title=Final Takeaway}
  This toolset helps Qt/C++ developers try things out faster.
