---
genpdf:
  Format: book
  Title: A Guide to Using Qt Creator with icpp
  Subtitle: Quickly Try Small Pieces of C++ and Qt Code Alongside Project Development
  Author: SRA, Inc.
  version: 0.3.1
  page_numbers: true
---

<!-- page -->
!toc

<div class="page-break"></div>

<!-- page -->
# 1. Purpose of This Guide

This practical guide shows how to use Qt Creator as your main development environment and `icpp` as a workbench for quick experiments with small pieces of C++ and Qt code.

Qt Creator remains your primary environment for editing, building, and debugging production projects, designing interfaces in Designer, and managing CMake. Use `icpp` alongside it to quickly check small functions, Qt APIs, QWidget components, and the `.ui` / `.qrc` / `moc` workflow.

| Task | Qt Creator | icpp |
|---|---|---|
| Editing production projects | Primary tool | Outside its scope |
| CMake / kits / builds | Primary tool | Outside its scope |
| Debugging with breakpoints | Primary tool | Outside its scope |
| Designing interfaces in Designer | Primary tool | Launching Designer and quick checks |
| Trying out a small Qt API | Requires a small project | Primary tool |
| Prototyping QWidget components | Supported | `go()` + `.x w->show()` |
| Quick checks of `.ui` / `.qrc` / `moc` | Supported | `.qt` / `.gen` |
| Inspecting properties of displayed widgets | Primarily through the debugger | `.inspect` |

```mermaid
flowchart LR
  Creator[Qt Creator] --> Project[Production project]
  Creator --> Scratch[scratch files]
  Scratch --> Icpp[Quick check in icpp]
  Icpp --> Decide{Use it in the project?}
  Decide -->|Yes| Add[Add Existing Files...]
  Add --> Project
  Decide -->|No| Scratch
```

<div class="page-break"></div>

# 2. How to Divide the Work

Use Qt Creator as the hub for production development and `icpp` as a place to try out prototypes alongside it.

| Task | Tool | Details |
|---|---|---|
| Project management | Qt Creator | CMake, kits, build targets |
| Editing production code | Qt Creator | Refactoring, search, code completion |
| UI design | Qt Creator / Designer | Designing production `.ui` files |
| Debugging | Qt Creator | Breakpoints, watches, call stack |
| Checking small pieces of behavior | icpp | `QString`, `QVariant`, helper functions |
| Prototyping GUI components | icpp | `.x static auto w = go();` |
| Checking generated files | icpp | `.qt`, `.generated` |
| Inspecting properties and object trees | icpp `.inspect` | Inspect displayed widgets |

Bring only the small, self-contained components you want to try into `icpp`. The rest of the project can stay in Qt Creator.

<div class="page-break"></div>

# 3. Recommended Directory Structure

Create a `scratch/` directory inside your Qt Creator project or set up a separate directory for experiments outside the project.

## 3.1 Scratch Directory Inside the Project

```text
my-project/
  CMakeLists.txt
  src/
  ui/
  scratch/
    widget.h
    widget.cpp
    form.ui
    resources.qrc
```

Keeping scratch files inside the project makes it easier to work with include paths and reference existing code. Take care to keep experimental files out of CMake until you decide to use them.

## 3.2 Scratch Directory Outside the Project

```text
~/work/icpp-scratch/
  button-test/
  resource-test/
  translation-test/
```

Keeping experiments outside the project helps keep the production project tree clean. If you decide to use an experiment, move it into the project through Qt Creator.

| Approach | When to use it |
|---|---|
| `scratch/` inside the project | You want to reference existing headers or resources |
| Scratch directory outside the project | You want to build a fully independent prototype |

<div class="page-break"></div>

# 4. Using Qt Creator as the Editor for icpp

To use Qt Creator as the external editor for `icpp`, specify a launch command that waits until you close the file.

```sh
export ICPP_EDITOR="qtcreator -client -block"
```

Depending on your environment, you may need to specify the absolute path to the Qt Creator executable.

```sh
export ICPP_EDITOR='"/Applications/Qt Creator.app/Contents/MacOS/Qt Creator" -client -block'
```

`icpp` selects an editor in the following order.

| Priority | Variable |
|---|---|
| 1 | `ICPP_EDITOR` |
| 2 | `VISUAL` |
| 3 | `EDITOR` |
| 4 | Default `vim` |

When working with Qt Creator, use `.e` with a path to a real file.

```text
icpp[qtcling]> .e scratch/widget.cpp
```

Running `.e` without arguments creates a temporary file, so a filename such as `icpp_XXXXXX.cpp` may remain in your Qt Creator session or recent files list. These temporary files can be more conspicuous in Qt Creator because of its extensive project and session management features.

```mermaid
flowchart TD
  E[.e] --> Temp[Temporary file]
  Temp --> Creator[May remain in Qt Creator history]
  EF[.e scratch/widget.cpp] --> Real[Real file]
  Real --> Stable[Consistent history, completion, and search]
```

<div class="page-break"></div>

# 5. What to Do Primarily in Qt Creator

Keep tasks that Qt Creator already handles well in Qt Creator.

| Task | Reason |
|---|---|
| Building the entire project | Handles CMake, kits, and dependencies correctly |
| Debugging with breakpoints | Provides the call stack, watches, and local variables |
| Designing a full UI in Designer | Makes it easy to edit layouts, tab order, and properties |
| Refactoring production code | Lets you see references across the project |
| Managing CMakeLists.txt | Build targets and install rules need to stay in sync |
| Integrating resources and translations into production | Requires managing CMake, qrc, and ts files |

Keep these responsibilities in Qt Creator and use `icpp` to run quick checks alongside your work without interrupting it.

# 6. What to Do Primarily in icpp

`icpp` is best suited to small tasks where you want to run something quickly and decide what to do based on the result.

| Task | Examples |
|---|---|
| Trying out Qt types | `QString`, `QVariant`, `QDateTime` |
| Testing helper functions | String conversion, formatting, filtering |
| Prototyping small QWidget components | Buttons, sliders, labels |
| Checking signals and slots | `Q_OBJECT` + `.gen` |
| Checking objectName values in a `.ui` file | `.uiinfo form.ui` |
| Checking resources | `.qrc` + `.gen` |
| Inspecting displayed widgets | `.widgets` / `.inspect` |

Typically, you write `scratch/widget.cpp` in Qt Creator, start `icpp` in `scratch/`, then register and run the file.

```text
icpp[qtcling]> .add widget.cpp
icpp[qtcling]> .qt
icpp[qtcling]> .gen
icpp[qtcling]> .generated
icpp[qtcling]> .x static auto w = go();
icpp[qtcling]> .x w->show();
```

<div class="page-break"></div>

# 7. Basic Workflow

## 7.1 Create and Test a Real File

Use the following commands to check the state relevant to your task.

| Command | What it shows |
|---|---|
| `.where` | Current directory, save location, edit buffer, number of registered files, number of generated files, and autogen status |
| `.qt` | Qt version and tools, `.ui` / `.qrc` / `.ts` files, source files containing `Q_OBJECT`, and an overview of generated files |
| `.generated` | `moc_*.cpp` / `ui_*.h` / `qrc_*.cpp` / `*.qm` files in the current directory and an indication of how up to date they are |
| `.doctor` | Environment diagnostics for the interpreter, Qt version and tools, paths, and more. Use it when Qt-related operations fail. |

These commands report status without reevaluating source files or generating files. See `.examples` for brief examples and [the user guide](USER_GUIDE.en.md) for detailed instructions.

`.r` restarts the interpreter, evaluates the files in registration order, and then evaluates the edit buffer. `.gen` runs `run_all` in the current directory and performs the same reevaluation on success. Variables created only through interactive input are lost after a restart, so recreate the widget after reevaluation as well.

The following example uses `.autogen off`, the default. With `.autogen on`, `.r` also runs `run_all` if `icpp` determines that Qt files need to be generated.

```text
icpp[qtcling]> .e scratch/widget.h
icpp[qtcling]> .e scratch/widget.cpp
icpp[qtcling]> .files
icpp[qtcling]> .where
icpp[qtcling]> .r
icpp[qtcling]> .x static auto w = go();
icpp[qtcling]> .x w->show();
```

Use `.gen` when you need to generate files for `Q_OBJECT`, `.ui`, or `.qrc`. `run_all` operates on the current directory, so to generate files for sources in `scratch/`, start `icpp` there and register them with a command such as `.add widget.cpp`. Use `.where` to check your current directory.

```sh
cd scratch
icpp --engine qtcling
```

```text
icpp[qtcling]> .add widget.cpp
icpp[qtcling]> .where
icpp[qtcling]> .qt
icpp[qtcling]> .gen
icpp[qtcling]> .generated
```

<div class="page-break"></div>

## 7.2 Use go() as the Entry Point

For code you run in `icpp`, use `go()` in place of `main()` as the entry point.

```cpp
Widget* go()
{
    return new Widget;
}
```

Call it from the REPL as follows.

```text
icpp[qtcling]> .x static auto w = go();
icpp[qtcling]> .x w->show();
```

Declaring `static auto w = go();` lets you work with the same widget later.

```text
icpp[qtcling]> .x w->raise();
icpp[qtcling]> .x w->resize(400, 240);
```

```mermaid
sequenceDiagram
  participant C as Qt Creator
  participant I as icpp
  C->>C: Edit scratch/widget.cpp
  I->>I: Check status with .where / .qt
  I->>I: .r or .gen
  I->>I: .x static auto w = go()
  I->>I: .x w->show()
  I->>I: .inspect
```

<div class="page-break"></div>

# 8. Working with .ui Files

Edit `.ui` files in Qt Creator or Designer, and use `icpp` to check their structure and implementation.

```text
icpp[qtcling]> .designer form.ui
```

After saving in Designer, use `.uiinfo` to check the widget names.

```text
icpp[qtcling]> .uiinfo form.ui
class: Form
base: QWidget

widgets:
  QWidget      Form
  QPushButton  okButton
  QLabel       titleLabel
```

Include `ui_form.h` in the C++ implementation.

```cpp
#include "widget.h"
#include "ui_form.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Form)
{
    ui->setupUi(this);
    connect(ui->okButton, &QPushButton::clicked, this, [this]() {
        ui->titleLabel->setText("Clicked");
    });
}
```

Use `.gen` to generate files and reevaluate the code.

```text
icpp[qtcling]> .add widget.cpp
icpp[qtcling]> .gen
icpp[qtcling]> .x static auto w = go();
icpp[qtcling]> .x w->show();
```

Use `.preview form.ui` to see how a `.ui` file looks without a C++ implementation.

```text
icpp[qtcling]> .preview form.ui
```

<div class="page-break"></div>

# 9. Working with .qrc Files and Translations

Even if you manage your resources in Qt Creator, you can try out a small `.qrc` file in `icpp`.

```text
icpp[qtcling]> .qrc resources.qrc
icpp[qtcling]> .qt
icpp[qtcling]> .gen
icpp[qtcling]> .generated
```

`qrc_resources.cpp` is a generated file. Normally, include it from the `widget.cpp` file that uses it instead of registering it directly with `.add`.

```cpp
#include "qrc_resources.cpp"
```

For translations, you need to generate `.qm` files from `.ts` files. Run `lrelease` explicitly with `.!`, since `.gen` does not run it.

```text
icpp[qtcling]> .! lupdate widget.cpp -ts app_ja.ts
icpp[qtcling]> .linguist app_ja.ts
icpp[qtcling]> .! lrelease app_ja.ts
icpp[qtcling]> .qrc translations.qrc
icpp[qtcling]> .qt
icpp[qtcling]> .gen
icpp[qtcling]> .generated
```

Use `.generated` to list the generated files.

```text
icpp[qtcling]> .generated
```

To start over by deleting only generated files, use `.clean`. It lists the files before deleting them.

```text
icpp[qtcling]> .clean
```

<div class="page-break"></div>

# 10. Multiple Files and Evaluation Order

Use `.add` to register multiple files.

```text
icpp[qtcling]> .add model.cpp
icpp[qtcling]> .add widget.cpp
icpp[qtcling]> .files
```

`.r` evaluates files in the order shown by `.files`. Put dependencies before the files that depend on them.

```text
1  /path/to/model.cpp
2  /path/to/widget.cpp
```

To change the order later, use `.r edit`.

```text
icpp[qtcling]> .r edit
```

Reorder the lines in the editor and save to reevaluate the files in that order. If the list contains an unregistered file, a duplicate, or an omission, `icpp` keeps the existing order and skips reevaluation.

Use `.defs` to check the definitions.

```text
icpp[qtcling]> .defs
```

| Command | Purpose |
|---|---|
| `.add <file>` | Register a file for `.r` / `.gen` |
| `.files` | Show the registration order |
| `.r edit` | Edit the registration order and reevaluate |
| `.drop <file|number>` | Unregister a file |
| `.defs` | List definitions |

<div class="page-break"></div>

# 11. Inspecting the GUI with .inspect

After displaying a widget in `icpp`, you can use `.inspect` to view the properties and object tree of top-level widgets.

```text
icpp[qtcling]> .x static auto w = go();
icpp[qtcling]> .x w->show();
icpp[qtcling]> .inspect
```

Use `.inspect` as a companion to the Qt Creator debugger. It gives you a visual way to inspect a running widget’s state, layout, objectName, and properties.

| What to inspect | Tool |
|---|---|
| C++ call stack | Qt Creator debugger |
| Variable values | Qt Creator debugger / icpp `.p` |
| List of top-level widgets | icpp `.widgets` |
| Properties and object tree | icpp `.inspect` |
| UI appearance | Qt Creator Designer / icpp `.preview` |

# 12. Moving a Prototype into a Qt Creator Project

If you decide to use code you have checked in `icpp`, add it to the production project through Qt Creator.

1. Right-click the target project in Qt Creator’s Projects view
2. Choose `Add Existing Files...`
3. Select files such as `scratch/widget.h` and `scratch/widget.cpp`
4. Update CMakeLists.txt if necessary
5. Build and debug in Qt Creator

Review the following items when moving the prototype.

| In the icpp prototype | What to check in production |
|---|---|
| `go()` | Remove it if production code has no use for it |
| `#include "moc_widget.cpp"` | It may be unnecessary if you use CMake AUTOMOC |
| `#include "qrc_resources.cpp"` | Decide whether to move it into the production resource setup |
| Paths under `scratch/` | Move the files into the production `src/` / `ui/` directories |
| Temporary objectName values | Clean them up in Designer |

`icpp` helps you decide sooner whether to use a prototype. Finish integrating it by building and debugging in Qt Creator.

<div class="page-break"></div>

# 13. When Qt Creator Is Enough

The following tasks are more naturally handled in Qt Creator alone.

| Situation | Reason |
|---|---|
| Changes across an existing project | Involves build conditions and dependencies |
| Investigating with breakpoints | The debugger is well suited to this |
| Designing a complex UI | Designer’s property editor is well suited to this |
| Large-scale refactoring | Requires project-wide search and code completion |
| Performance investigation | Requires a profiler or analyzer |
| Final verification of production code | Requires builds, tests, and review |

Use `icpp` for the convenience of running small experiments alongside full-scale development in Qt Creator, even when Qt Creator can handle the same tasks.

# 14. Cheat Sheet

## 14.1 Editor Setup

```sh
export ICPP_EDITOR="qtcreator -client -block"
```

<div class="page-break"></div>

## 14.2 Basic Commands

| Command | Purpose |
|---|---|
| `.e <file>` | Edit a real file in Qt Creator |
| `.add <file>` | Register a file for `.r` / `.gen` |
| `.files` | Check the registration order |
| `.r` | Reevaluate registered files and the edit buffer |
| `.r edit` | Change the registration order in the editor and reevaluate |
| `.gen` | Run `run_all` in the current directory and reevaluate on success |
| `.where` | Show the current directory, save location, and edit buffer status |
| `.qt` | Show the Qt version, tools, and generation status |
| `.doctor` | Diagnose the environment, including the interpreter and Qt tools |
| `.generated` | List generated files |
| `.clean` | Review and delete generated files |
| `.template <kind> [base]` | Create template files |
| `.a <code>` | Execute code and also append it to the edit buffer |
| `.uiinfo <file.ui>` | List the widgets in a `.ui` file |
| `.preview <file.ui>` | Preview a `.ui` file directly |
| `.inspect` | View properties of displayed widgets |

## 14.3 Shortest Workflow

Use this sequence after starting `icpp --engine qtcling` in the `scratch/` directory containing the files you need to generate from.

```text
icpp[qtcling]> .e widget.h
icpp[qtcling]> .e widget.cpp
icpp[qtcling]> .qt
icpp[qtcling]> .gen
icpp[qtcling]> .generated
icpp[qtcling]> .x static auto w = go();
icpp[qtcling]> .x w->show();
icpp[qtcling]> .inspect
```
