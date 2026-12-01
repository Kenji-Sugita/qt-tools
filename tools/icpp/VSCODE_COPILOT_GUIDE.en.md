---
genpdf:
  Format: book
  Title: Using icpp with VS Code and Copilot
  Subtitle: Quickly try out C++ and Qt snippets alongside the Qt Extension and Copilot
  Author: SRA, Inc.
  version: 0.3.0
  page_numbers: true
---

<!-- page -->
!toc

<div class="page-break"></div>

<!-- page -->
# 1. Purpose of This Guide

This guide shows how to use `icpp` to run and check small pieces of Qt and C++ code as you write them with VS Code, the Qt Extension, and GitHub Copilot.

`icpp` is not a replacement for VS Code. VS Code + Qt Extension + Copilot is where you develop Qt projects. `icpp` runs alongside that environment so you can quickly try out C++ and Qt snippets.

| Task | VS Code + Qt Extension + Copilot | icpp |
|---|---|---|
| Open a Qt project | Primary tool | Outside its scope |
| Select a CMake kit, build, and debug | Primary tool | Outside its scope |
| Write Qt and C++ code | Primary tool | Uses an external editor |
| Generate code with Copilot | Primary tool | Outside its scope |
| Run a small function immediately | Possible with a project set up | Primary tool |
| Display a QWidget component immediately | Requires a minimal application | `go()` + `.x w->show()` |
| Quickly check `.ui`, `.qrc`, or `moc` | Supported | Assisted by `.workflow` / `.gen` |
| Inspect a widget on screen | Mainly through the debugger | `.widgets` / `.inspect` |

Keep tasks that VS Code and Copilot can handle on their own in VS Code. Add `icpp` when you want to prototype something small before adding it to a project, check how a Qt API behaves, or try out a GUI component.

```mermaid
flowchart LR
  Copilot[Generate with Copilot] --> VSCode[Edit in VS Code]
  VSCode --> Icpp[Run and verify in icpp]
  Icpp --> Decide{Use the code?}
  Decide -->|Yes| Project[Move to the Qt project]
  Decide -->|No| VSCode
```

# 2. How the Tools Work Together

Think of VS Code as the place to write code and `icpp` as the place to try it out.

| Task | Tool | Notes |
|---|---|---|
| Complete, generate, and revise code | VS Code + Copilot | Create class and function skeletons |
| Manage a Qt project | VS Code + Qt Extension | CMake, kits, builds, and debugging |
| Edit experimental files | VS Code | `ICPP_EDITOR="code --wait"` |
| Re-evaluate code | icpp `.r` / `.gen` | Recreate the interpreter and evaluate the code |
| Check the next step | icpp `.workflow` | Suggests commands such as `.gen`, `lrelease`, and `.add` |
| Check a GUI | icpp `.x` / `.inspect` | Display a widget and inspect its properties |

In `icpp`, work with the individual component you want to try. Keep application-wide design and full debugging sessions in VS Code.

<div class="page-break"></div>

# 3. Qt Extensions for VS Code

Qt provides an official Qt Extension for VS Code. For Qt C++ development, use the Qt C++ extension pack or the Qt Extension Pack.

The main features are listed below.

| Feature | What the Qt Extension does |
|---|---|
| Qt installation registration | Tells VS Code which Qt installation to use |
| CMake kit selection | Builds with a kit that matches your Qt installation |
| Completion for Qt-specific files | Makes it easier to work with `.ui`, `.qrc`, QML, and other Qt files |
| Qt Designer integration | Lets you design Qt Widgets interfaces |
| Qt Linguist integration | Lets you edit `.ts` files |
| Qt documentation | Provides access to the Qt docs from VS Code |
| Debugging | Makes Qt types easier to read in the debugger |

`icpp` does not replace these features. Use it for quick checks before or during development with the Qt Extension.

```mermaid
flowchart TD
  Project[Qt CMake Project] --> QtExt[Qt Extension]
  QtExt --> Build[CMake build / debug]
  QtExt --> Designer[Designer / Linguist]
  VSCode[VS Code + Copilot] --> Scratch[scratch files]
  Scratch --> Icpp[icpp]
  Icpp --> Result[Quickly verify behavior]
  Result --> Project
```

# 4. Recommended Directory Structure

Create a `scratch/` directory inside or alongside your project to keep experimental files organized.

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
    app_ja.ts
```

Use the files in `scratch/` for prototyping before deciding whether to adopt the code. If you decide to use it, move the files to the project's `src/` or `ui/` directory in VS Code and add them to CMake.

| File | Purpose | How to use it in icpp |
|---|---|---|
| `widget.h` | Class declaration | `.e widget.h` |
| `widget.cpp` | Class implementation and `go()` | `.add widget.cpp` |
| `form.ui` | Designer UI | `.designer form.ui` |
| `resources.qrc` | Resource input | `.qrc resources.qrc` |
| `app_ja.ts` | Translation input | `.linguist app_ja.ts` |

# 5. Using VS Code as the Editor for icpp

Use `code --wait` to open VS Code from `icpp`.

```sh
export ICPP_EDITOR="code --wait"
```

With `--wait`, the command waits until you close the VS Code window or tab before returning. This lets you open VS Code with `.e widget.cpp`, save and close the file, and then have `icpp` re-evaluate it.

`icpp` selects an editor in the following order.

| Priority | Variable |
|---|---|
| 1 | `ICPP_EDITOR` |
| 2 | `VISUAL` |
| 3 | `EDITOR` |
| 4 | Default `vim` |

When working with VS Code, pass an actual filename to `.e`.

```text
icpp[qtcling]> .e widget.cpp
```

Running `.e` without an argument opens a temporary file, so names such as `icpp_XXXXXX.cpp` may appear in your editor history. Working with an actual file lets you use Copilot, search, completion, and history as usual.

<div class="page-break"></div>

# 6. Prompting Copilot with Comments

Use comments to tell Copilot that the code will run in icpp. In particular, tell it to omit `main()` and provide `go()`.

## 6.1 Basic Prompt

```cpp
// Qt: Create a QWidget class with a QPushButton and a QLabel.
// Each time the button is clicked, increment the counter and display it in the label.
// Name the class Widget. Keep the header and implementation separate.
// Do not write main().
// Provide Widget* go() for use from icpp.
```

## 6.2 Using Q_OBJECT

```cpp
// Qt: Create a QWidget class that uses Q_OBJECT and a slot.
// Name the class Widget. Split it into widget.h and widget.cpp.
// Add #include "moc_widget.cpp" at the end of widget.cpp.
// In icpp, use .gen to generate moc_widget.cpp before running the code.
// Do not write main(). Provide Widget* go().
```

## 6.3 Using a .ui File

```cpp
// Qt: Implement a QWidget class that uses ui_form.h generated from form.ui.
// Use #include "ui_form.h" in widget.cpp.
// In icpp, use .designer form.ui to edit the UI and .gen to generate ui_form.h.
// Do not write main(). Provide Widget* go().
```

## 6.4 Using a .qrc File

```cpp
// Qt: Create a QWidget that displays message.txt from resources.qrc in a QLabel.
// Use #include "qrc_resources.cpp" in widget.cpp.
// In icpp, use .qrc resources.qrc to check the resources and .gen to generate qrc_resources.cpp.
// Do not write main(). Provide Widget* go().
```

If Copilot assumes a conventional Qt application and generates `QApplication app(argc, argv);` or `main()`, remove them from the icpp prototype.

# 7. Minimal Workflow

Start by creating and trying out `widget.h` and `widget.cpp`.

```text
icpp[qtcling]> .e widget.h
icpp[qtcling]> .e widget.cpp
icpp[qtcling]> .files
icpp[qtcling]> .workflow
icpp[qtcling]> .r
icpp[qtcling]> .x static auto w = go();
icpp[qtcling]> .x w->show();
```

If your code uses `Q_OBJECT`, `.ui`, or `.qrc`, use `.gen` in place of `.r`.

```text
icpp[qtcling]> .workflow
icpp[qtcling]> .gen
icpp[qtcling]> .x static auto w = go();
icpp[qtcling]> .x w->show();
```

```mermaid
sequenceDiagram
  participant C as Copilot
  participant V as VS Code
  participant I as icpp
  C->>V: Generate code from comments
  V->>I: Save and close widget.cpp opened with .e widget.cpp
  I->>I: Check the next step with .workflow
  I->>I: .r or .gen
  I->>I: .x static auto w = go()
  I->>I: .x w->show()
```

<div class="page-break"></div>

# 8. Trying Out QWidget Components

To try a GUI component, create the widget with `go()` and display it with `.x`.

```text
icpp[qtcling]> .x static auto w = go();
icpp[qtcling]> .x w->show();
icpp[qtcling]> .x w->raise();
```

Here are some common components to try.

| Component | What to check |
|---|---|
| `QPushButton` + `QLabel` | The display updates when the button is clicked |
| `QSlider` + `QLabel` | The display reflects `valueChanged` |
| `QLineEdit` | How `textChanged` is handled |
| `QComboBox` | How `currentIndexChanged` is handled |
| `QTableWidget` | How rows and columns are displayed |
| Custom QWidget | Behavior such as `paintEvent` and `sizeHint` |

Once the widget is on screen, use `.inspect` to examine it.

```text
icpp[qtcling]> .inspect
```

With `.inspect`, you can select a top-level widget and examine its properties and object tree. Check that the `objectName`, layout, and `sizePolicy` generated by Copilot match what you intended.

# 9. Using .ui Files

Edit `.ui` files in Qt Designer.

```text
icpp[qtcling]> .designer form.ui
```

After saving in Designer, use `.uiinfo` to see which widgets the form contains.

```text
icpp[qtcling]> .uiinfo form.ui
class: Form
base: QWidget

widgets:
  QWidget      Form
  QPushButton  okButton
  QLabel       titleLabel
```

Tell Copilot to use the `objectName` values from `ui_form.h` in its implementation.

```cpp
// form.ui contains okButton and titleLabel.
// Call ui->setupUi(this) in the Widget constructor.
// Change the text of titleLabel when okButton emits clicked.
```

Use `.gen` to generate the code and run it.

```text
icpp[qtcling]> .add widget.cpp
icpp[qtcling]> .gen
icpp[qtcling]> .x static auto w = go();
icpp[qtcling]> .x w->show();
```

Use `.preview form.ui` when you want to see how the `.ui` file looks without a C++ implementation.

```text
icpp[qtcling]> .preview form.ui
```

# 10. Using .qrc Files and Translations

For resources, edit the `.qrc` file and use `.gen` to generate `qrc_*.cpp`.

```text
icpp[qtcling]> .qrc resources.qrc
icpp[qtcling]> .workflow
icpp[qtcling]> .gen
```

For translations, `.gen` does not run `lrelease`. Use `.!` to explicitly run the command that generates a `.qm` file from a `.ts` file.

```text
icpp[qtcling]> .! lupdate widget.cpp -ts app_ja.ts
icpp[qtcling]> .linguist app_ja.ts
icpp[qtcling]> .! lrelease app_ja.ts
icpp[qtcling]> .qrc translations.qrc
icpp[qtcling]> .workflow
icpp[qtcling]> .gen
```

Use `.generated` to check the status of generated files.

```text
icpp[qtcling]> .generated
```

Use `.clean` if you want to start over. It lists the files before deleting them.

```text
icpp[qtcling]> .clean
```

<div class="page-break"></div>

# 11. Working with Multiple Files

Register each file with `.add`.

```text
icpp[qtcling]> .add model.cpp
icpp[qtcling]> .add widget.cpp
icpp[qtcling]> .files
```

`.r` evaluates files in the order shown by `.files`. Put dependencies before the files that use them.

```text
1  /path/to/model.cpp
2  /path/to/widget.cpp
```

To change the order, use `.r edit`.

```text
icpp[qtcling]> .r edit
```

The editor opens with contents like these.

```text
# Edit the order of the registered files. Enter one file path per line.
# Lines starting with # and blank lines are ignored.
# Save and close the file to run .r in this order.

/path/to/model.cpp
/path/to/widget.cpp
```

When you save and close the file, `icpp` validates the order before re-evaluating the files. If the list contains unregistered files or duplicates, or omits any registered files, `icpp` leaves the order as it was and skips re-evaluation.

Use `.defs` to check the definitions.

```text
icpp[qtcling]> .defs
```

# 12. Common Fixes for Copilot-Generated Code

Copilot may generate code suited to a conventional Qt application. Make the following adjustments when trying it in icpp.

| Common generated code | Adjustment for icpp |
|---|---|
| `main()` | Remove it and provide `Widget* go()` |
| `QApplication app(argc, argv)` | Remove it and use qtcling's application instance |
| Stack-allocated widget | Return `new Widget` from `go()` |
| Frequent use of `deleteLater()` | In a prototype, first focus on displaying and interacting with the widget |
| `objectName` values differ between the `.ui` file and C++ code | Check them with `.uiinfo` and correct the mismatch |
| `Q_OBJECT` with no moc include | Add `#include "moc_widget.cpp"` and run `.gen` |
| Missing includes | Use the error messages to identify and add the required Qt headers |

`go()` is the entry point for the icpp prototype. When moving the code into production, decide whether to keep or remove it.

# 13. Moving Code into the Production Project

If you decide to use code you have checked in icpp, move it into the production directories in VS Code.

```text
scratch/widget.h   -> src/widget.h
scratch/widget.cpp -> src/widget.cpp
scratch/form.ui    -> ui/form.ui
```

Then add the files to CMake and build and debug the project using VS Code + Qt Extension.

| In the prototype | What to check in the production project |
|---|---|
| `go()` | Whether it needs to be kept |
| `#include "moc_widget.cpp"` | Whether the include is needed in a conventional Qt project |
| `qrc_*.cpp` include | Whether to let CMake manage the resources |
| Hard-coded path | Replace it with a production resource or setting |
| Temporary `objectName` | Clean it up in Designer |

`icpp` helps you decide sooner whether to use a piece of code. For the final production check, build and debug it with VS Code + Qt Extension.

<div class="page-break"></div>

# 14. When to Use Other Tools

`icpp` has its limits. Use VS Code + Qt Extension, Qt Creator, or your regular build system for the following tasks.

| Situation | Reason |
|---|---|
| Designing a large application as a whole | The scope exceeds what a REPL is suited to |
| In-depth debugging | A debugger is better suited to the task |
| Complex CMake conditions | Verify them in the build system |
| Editing production code directly | The changes need to go through review, testing, and builds |
| Verifying the state of a long-running application | Running the application normally is safer |

Use `icpp` as needed. If VS Code and Copilot already cover the task, they are sufficient. Use `icpp` when you want to run a small piece of code and check how it behaves.

# 15. Cheat Sheet

## 15.1 VS Code Setup

```sh
export ICPP_EDITOR="code --wait"
```

## 15.2 Copilot Comments

```cpp
// Do not write main().
// Provide Widget* go() for use from icpp.
// If you use Q_OBJECT, add #include "moc_widget.cpp" at the end of widget.cpp.
```

## 15.3 icpp Commands

| Command | Purpose |
|---|---|
| `.e <file>` | Edit an actual file in VS Code |
| `.add <file>` | Register a file for evaluation by `.r` / `.gen` |
| `.files` | Check the order of registered files |
| `.r` | Re-evaluate registered files and the editing buffer |
| `.r edit` | Change the order of registered files in the editor and re-evaluate |
| `.gen` | Re-evaluate after `run_all` |
| `.workflow` | See suggested next steps |
| `.generated` | List generated files |
| `.clean` | Review and delete generated files |
| `.template <kind> [base]` | Create starter files |
| `.defs` | List definitions |
| `.x <code>` | Execute code without keeping it in the editing buffer |
| `.a <code>` | Execute code and also add it to the editing buffer |
| `.uiinfo <file.ui>` | List the widgets in a `.ui` file |
| `.preview <file.ui>` | Preview a `.ui` file directly |
| `.inspect` | View the properties of a widget on screen |

## 15.4 Quickest Workflow

```text
icpp[qtcling]> .e widget.h
icpp[qtcling]> .e widget.cpp
icpp[qtcling]> .workflow
icpp[qtcling]> .gen
icpp[qtcling]> .x static auto w = go();
icpp[qtcling]> .x w->show();
icpp[qtcling]> .inspect
```
