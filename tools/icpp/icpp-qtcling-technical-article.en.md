# Using icpp + qtcling for Interactive Qt/C++ Development

(Published June 10, 2026)

![](https://www.sra.co.jp/Portals/0/images/qt/column/pexels-mikhail-nilov-7988747.png)

<figure aria-label="Interactive Qt/C++ components">
<table>
<thead>
<tr>
<th>icpp</th>
<th>qtcling</th>
<th>Qt</th>
</tr>
</thead>
<tbody>
<tr>
<td>REPL input, editing, history, help and multiple files</td>
<td>Cling and Qt evaluate C++ while processing Qt events</td>
<td>Qt Core, Qt GUI, Qt Widgets and development tools</td>
</tr>
</tbody>
</table>
<table>
<thead>
<tr>
<th>Edit and rerun</th>
<th>Generate</th>
<th>Check</th>
<th>Inspect</th>
</tr>
</thead>
<tbody>
<tr>
<td><code>.e</code> / <code>.r</code></td>
<td><code>.gen</code></td>
<td><code>.p</code> / <code>.ptype</code></td>
<td><code>.widgets</code> / <code>.inspect</code></td>
</tr>
</tbody>
</table>
<figcaption>icpp runs qtcling as a child process for interactive Qt/C++ development.</figcaption>
</figure>

<span class="small">icpp + qtcling architecture</span>

icpp and qtcling are interactive tools that SRA developed to streamline Qt/C++ development and investigation. qtcling provides an environment for using Qt from the Cling C++ interpreter, and icpp is a REPL wrapper that makes qtcling easier to use. REPL stands for Read-Eval-Print Loop, an interactive execution environment that evaluates code as you enter it, displays the result, and prompts for the next input. You can try out Qt types and QWidget instances on the spot while editing and rerunning code, updating generated files, and inspecting objects. This also helps you learn Qt and C++ by exploring their behavior in small steps.

In Qt/C++ development, even a quick check often means editing the source, rebuilding, and running the program again. icpp + qtcling is designed to bring these quick iterations into the REPL.

The developers built icpp + qtcling for day-to-day work. They use it regularly to check Qt/C++ code, investigate QWidget behavior, and try out Designer UIs and resources. They have refined its features to shorten the cycle of trying something on a small scale and taking it back to the main project.

This article explains how qtcling provides the foundation for running Qt/C++ interactively and how icpp supports day-to-day work on top of it.

**<span style="font-size: 18px;">Contents</span>**

- [Why Qt/C++ needs an interactive environment](#why-qtc-needs-an-interactive-environment)
- [What is qtcling?](#what-is-qtcling)
- [What is icpp?](#what-is-icpp)
- [Requirements](#requirements)
- [What you can do with icpp + qtcling](#what-you-can-do-with-icpp--qtcling)
- [Basic usage: Checking Qt types, values, and type names interactively](#basic-usage-checking-qt-types-values-and-type-names-interactively)
- [Keep using the REPL while a QWidget is visible](#keep-using-the-repl-while-a-qwidget-is-visible)
- [Working with generated Qt files: Update the files you need with .gen](#working-with-generated-qt-files-update-the-files-you-need-with-gen)
- [Edit .ui / .qrc / .ts files with dedicated tools](#edit-ui--qrc--ts-files-with-dedicated-tools)
- [Inspect QWidget / QObject instances with .inspect](#inspect-qwidget--qobject-instances-with-inspect)
- [Use icpp alongside Qt Creator](#use-icpp-alongside-qt-creator)
- [Use cases and limits](#use-cases-and-limits)
- [Summary](#summary)

\

### Why Qt/C++ needs an interactive environment

In C++ / Qt development, even a quick API check or a prototype of a small GUI component often entails repeated rounds of editing, building, and running. Qt in particular has many features you may want to see in action, including QObject, signals and slots, properties, resources, translations, and Designer UIs.

<figure aria-label="Two ways to try a Qt change">
<table>
<thead>
<tr>
<th>Conventional development</th>
<th>icpp + qtcling</th>
</tr>
</thead>
<tbody>
<tr>
<td>Edit → Build → Run → Check</td>
<td>Enter a REPL command → Check the value or type → Interact with the GUI</td>
</tr>
<tr>
<td>Repeat the edit, build and run steps, operate the GUI and check the result each time.</td>
<td>Try a small change in the REPL. Edit files or run <code>.gen</code> when needed.</td>
</tr>
</tbody>
</table>
<figcaption>Compare the usual build-and-run cycle with a short experiment in the REPL.</figcaption>
</figure>

<span class="small">Shortening the feedback loop</span>

An interactive environment lets you try things out in small steps before bringing them into the main project. This is useful for learning Qt and C++, exploring APIs, reviewing generated code, and prototyping GUI components.

### What is qtcling?

qtcling provides an environment for using Qt interactively from Cling's C++ REPL. It loads QtCore, QtGui, and QtWidgets so you can create and work with Qt objects and widgets directly in the REPL.

After showing a Qt GUI, qtcling can continue processing Qt events while the REPL waits for input. This lets you interact with widgets on screen and check their state from the REPL. You can also call methods such as `setWindowTitle()` or `setText()` to change a visible widget on the spot.

<img src="article-images/icpp-widget-and-repl-console.png" style="width: 100%; height: auto;" alt="Terminal showing continued REPL input in qtcling while a QWidget remains visible" />

<span class="small">Entering commands in the REPL while a QWidget remains visible</span>

<img src="article-images/qtcling-repl-widget-running-hello.png" style="width: 100%; height: auto;" alt="The Hello widget displayed from qtcling" />

<span class="small">A QWidget displayed from the REPL</span>

On Linux / WSL, libedit's line-editing support is important for processing Qt events while the REPL waits for input. On Ubuntu / WSL, installing `libedit-dev` before building qtcling helps it process GUI events such as button clicks while the REPL is waiting for input.

### What is icpp?

icpp delegates C++ interpretation to cling or qtcling. It launches the interpreter as a child process and wraps it with REPL features for editing, rerunning code, managing multiple files, updating generated files, and displaying results.

icpp uses qtcling by default, so you can immediately try out Qt types such as QString, QVariant, and QWidget. You can also add Qt modules that are not loaded by default as needed. For example, to check networking code, add the Qt Network headers and libraries. To try out C++ code that does not use Qt, you can explicitly select cling.

### Requirements

This article covers icpp 1.0.1 and qtcling 1.0.1. icpp is intended for use on macOS or Linux. On Windows, the intended environment is Linux under WSL2 / WSLg on Windows 11. A native Windows version is planned. You need Qt 6, CMake 3.16 or later, and a working installation of cling or qtcling.

When using qtcling, we recommend using the same Qt 6.x.y environment for icpp, qtcling, the Qt development tools, the helper library used by .inspect, and related components. Mixing Qt libraries or generated files from different minor releases in the same qtcling process can cause instability, even if they all come from Qt 6.

GNU Readline or libedit provides input editing and command history. On Ubuntu 24.04 or WSL2, install `libedit-dev` before building to enable arrow-key editing and history navigation. If neither library is found, icpp falls back to standard input.

To use `.inspect`, place the PropertyEditor shared library and the headers for ObjectPicker / ObjectTree / PropertyEditor where the icpp executable can find them. Use `property_editor.so` on Linux / WSL2 and `property_editor.dylib` on macOS. If necessary, specify the locations explicitly with `ICPP_PROPERTY_EDITOR_LIB` and `ICPP_PROPERTY_EDITOR_INCLUDE`.

### What you can do with icpp + qtcling

icpp + qtcling provides a REPL environment for quick Qt/C++ checks. Common uses are described below.

A typical workflow is to write a few lines of QWidget code in a file and define `go()` as an entry point for the REPL. Call `go()` to create the widget, then call `show()` to display it. You can return to the REPL afterward and check the widget's state with the window still visible.

For an example definition of `go()` and the steps to run it, see “Keep using the REPL while a QWidget is visible” below. If your code needs generated Qt files, update them with `.gen` before reevaluating the code.

| Task                      | Main commands               |
|---------------------------|-----------------------------|
| Display a value           | `.p`                        |
| Check a type              | `.ptype`                    |
| Edit and rerun files      | `.e`, `.add`, `.r`          |
| Update generated Qt files | `.gen`, `.generated`, `.qt` |
| Inspect visible widgets   | `.widgets`, `.inspect`      |
| Check the environment     | `.doctor`                   |

### Basic usage: Checking Qt types, values, and type names interactively

For a quick check, create a value of a Qt type, display it with `.p`, and check its type with `.ptype`. For example, you can quickly check the contents of a QStringList or QVariant.

    icpp[qtcling]> using namespace Qt::Literals::StringLiterals;
    icpp[qtcling]> QLatin1StringView key = "Content-Type"_L1;
    icpp[qtcling]> .ptype key
    QLatin1StringView (meta: QLatin1String)
    icpp[qtcling]> QUtf8StringView view = u8"example";
    icpp[qtcling]> .ptype view
    QUtf8StringView

When displaying a type, icpp prefers the public name you typically use in code over Qt's internal implementation name. This makes it easier to take what you verified in the REPL back to your source code.

### Keep using the REPL while a QWidget is visible

With icpp + qtcling, you can continue entering commands in the REPL after creating and displaying a QWidget. You can call methods on the visible widget or check its state.

The screenshots use a small `Widget` class like the one below. `go()` is the entry point you call from the REPL. It simply returns the widget it creates.

    // widget.cpp
    #include <QHBoxLayout>
    #include <QLabel>
    #include <QLineEdit>
    #include <QPushButton>
    #include <QVBoxLayout>
    #include <QWidget>

    class Widget : public QWidget {
        Q_OBJECT

    public:
        explicit Widget(QWidget *parent = nullptr) : QWidget(parent) {
            titleLabel = new QLabel("Counter", this);
            titleLabel->setAlignment(Qt::AlignCenter);

            valueEdit = new QLineEdit(this);
            valueEdit->setAlignment(Qt::AlignCenter);
            valueEdit->setReadOnly(true);

            auto *downButton = new QPushButton("Down", this);
            auto *upButton = new QPushButton("Up", this);

            connect(downButton, &QPushButton::clicked, this, [this]() {
                --count;
                updateView();
            });
            connect(upButton, &QPushButton::clicked, this, [this]() {
                ++count;
                updateView();
            });

            auto *layout = new QVBoxLayout(this);
            layout->addWidget(titleLabel);
            layout->addWidget(valueEdit);

            auto *buttons = new QHBoxLayout;
            buttons->addWidget(downButton);
            buttons->addWidget(upButton);
            layout->addLayout(buttons);

            resize(360, 360);
            updateView();
        }

    private:
        void updateView() {
            valueEdit->setText(QString::number(count));
            setWindowTitle(QString("Counter: %1").arg(count));
        }

        QLabel *titleLabel = nullptr;
        QLineEdit *valueEdit = nullptr;
        int count = 0;
    };

    Widget *go() {
        return new Widget;
    }

    #include "widget.moc"

<img src="article-images/qtcling-repl-widget-running-console.png" style="width: 100%; height: auto;" alt="Terminal showing .widgets used to check a visible QWidget displayed from icpp" />

<span class="small">Checking a visible QWidget with .widgets</span>

<img src="article-images/icpp-widget-and-repl-counter.png" style="width: 100%; height: auto;" alt="The Counter widget displayed from icpp" />

<span class="small">The Counter widget being checked</span>

### Working with generated Qt files: Update the files you need with .gen

Ordinary Qt code sometimes needs more than C++ source files alone. Classes with Q_OBJECT and code that uses Designer UIs or resources depend on files generated by Qt. In icpp, you can use `.gen` to update all the required generated files in one step without managing the individual generation tools yourself.

| Input | Generated file | Main purpose |
|----|----|----|
| `widget.h` | C++ file for the meta-object system | Signals and slots, properties, and meta-object information |
| `form.ui` | C++ header for the UI | C++ header for a UI created in Qt Designer |
| `resources.qrc` | C++ file for resources | Resources such as images, text, and translation files |

<figure aria-label="Qt-generated files in icpp">
<samp>icpp[qtcling]&gt; .qt qt: .ui: 1, .qrc: 1, .ts: 1, generated: 0, stale: 0 icpp[qtcling]&gt; .gen Running moc: widget.h -&gt; moc_widget.cpp Running uic: form.ui -&gt; ui_form.h Running rcc: resources.qrc -&gt; qrc_resources.cpp icpp[qtcling]&gt; .generated moc_widget.cpp up-to-date ui_form.h up-to-date qrc_resources.cpp up-to-date app_ja.qm up-to-date</samp>
<figcaption>Check the status of the generated files. Regenerate and reevaluate them when necessary.</figcaption>
</figure>

<span class="small">Working with generated Qt files using .gen and .generated</span>

icpp's `.gen` updates the required generated Qt files and, if needed, restarts the interpreter and reevaluates the registered files. Because the REPL has limits on redefining classes, starting a fresh interpreter session after generation makes for a more reliable workflow.

### Edit .ui / .qrc / .ts files with dedicated tools

icpp works alongside Qt Designer, Qt Creator's resource editor, and Qt Linguist. You edit and save your files in the dedicated tool, then update the generated files in icpp.

![Workflow for editing a .ui file in Qt Designer and returning to icpp to run .gen](article-images/icpp-designer-workflow.png)

<span class="small">Switching between Qt Designer and icpp</span>

![Workflow for editing a .qrc file in Qt Creator's resource editor and updating the generated files in icpp](article-images/icpp-qrc-creator-workflow.png)

<span class="small">Qt Creator's resource editor and .qrc files</span>

![Workflow for editing a .ts file in Qt Linguist and running lrelease and .gen in icpp](article-images/icpp-linguist-workflow.png)

<span class="small">Qt Linguist and translation resources</span>

For translations, run Qt's standard lupdate / lrelease commands explicitly. icpp uses the full command names so their options remain visible.

### Inspect QWidget / QObject instances with .inspect

`.inspect` lets you select a visible top-level widget and examine the state of QObject / QWidget instances using PropertyEditor, Object Tree, and Object Picker.

![Checking QWidget properties in PropertyEditor using icpp's .inspect command](article-images/icpp-inspect-property-editor.png)

<span class="small">Viewing QWidget properties with .inspect</span>

![Checking the QObject hierarchy within a QWidget in Object Tree using icpp's .inspect command](article-images/icpp-inspect-object-tree.png)

<span class="small">Object Tree in .inspect</span>

![Selecting an on-screen component with icpp's Object Picker](article-images/icpp-inspect-picker.png)

<span class="small">Selecting an on-screen component with Object Picker</span>

Some GUI bugs are hard to identify by reading the code alone. Seeing objectName values, properties, and parent-child relationships at runtime makes it easier to spot mismatches between the UI and the references in your C++ code.

### Use icpp alongside Qt Creator

icpp complements Qt Creator as a development tool. Qt Creator handles projects, CMake, kits, code completion, debugging, and testing, while icpp handles small Qt/C++ experiments, checks, file generation, and inspection.

![Qt Creator and icpp side by side, with edits made in Qt Creator and quick checks run in icpp](article-images/icpp-qtcreator-side-by-side.png)

<span class="small">Using Qt Creator and icpp side by side</span>

| Task | Primary tool |
|----|----|
| Editing, building, debugging, and testing the main project | Qt Creator |
| Quick Qt/C++ API checks | icpp + qtcling |
| Editing .ui files | Qt Designer or Qt Creator |
| Editing .qrc files | Qt Creator's resource editor or a text editor |
| Editing translations in .ts files | Qt Linguist |

### Use cases and limits

icpp + qtcling is suited to small Qt/C++ experiments, API checks, QWidget prototyping, reviewing generated code, and learning. Its scope excludes full-fledged build systems, runtime environments for applications in long-term use, and replacements for Qt Creator's project model.

### Summary

qtcling provides the foundation for running Qt/C++ in a REPL. icpp adds support for editing, rerunning code, generating files, and inspecting objects.

icpp + qtcling complements Qt Creator. Developing the main project in Qt Creator and using icpp + qtcling for quick checks makes it easier to explore Qt/C++, build prototypes, and learn.
