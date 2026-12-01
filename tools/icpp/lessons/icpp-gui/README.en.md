# Getting Started with icpp: Learn the Qt REPL with Hands-On GUI Lessons

These lessons are for first-time icpp users who want to learn by running a small GUI.

The `verification/` directory is for automated checks, and `lessons/icpp-gui/` is for hands-on practice. Change to each lesson’s directory and follow its `README.en.md` in icpp.

```sh
cd lessons/icpp-gui/01-first-window
../../../build/icpp
```

## Table of Contents

| Lesson | Topic |
|---|---|
| [`00-introduction`](00-introduction/README.en.md) | How to work through the lessons and use basic commands |
| [`01-first-window`](01-first-window/README.en.md) | Create a small widget using only a header |
| [`02-button-label`](02-button-label/README.en.md) | Separate the header from the implementation |
| [`03-button-counter`](03-button-counter/README.en.md) | Use a lambda with `connect` to make a button update a label |
| [`04-slider-state`](04-slider-state/README.en.md) | Connect a slider to class state |
| [`05-qobject-slot`](05-qobject-slot/README.en.md) | Use `Q_OBJECT` and a slot |
| [`06-designer-ui`](06-designer-ui/README.en.md) | Integrate a Designer UI into a class |
| [`07-resource-message`](07-resource-message/README.en.md) | Use a resource in a class |
| [`08-resource-update`](08-resource-update/README.en.md) | Modify a resource and regenerate the files |
| [`09-autogen`](09-autogen/README.en.md) | Streamline the workflow with `.autogen on` |
| [`10-translation`](10-translation/README.en.md) | Add translations to a class |
| [`11-fix-errors`](11-fix-errors/README.en.md) | Read diagnostics and fix errors |
| [`12-inspect-widget`](12-inspect-widget/README.en.md) | Inspect a running widget with `.inspect` |
| [`appendix-a-commands`](appendix-a-commands/README.en.md) | Common commands |
| [`appendix-b-generated-files`](appendix-b-generated-files/README.en.md) | How generated files work |

## Basic Pattern

In most lessons, you write the class declaration in `widget.h` and the implementation in `widget.cpp`. `go()` is a small entry point for instantiating the class from the REPL.

```text
icpp[qtcling]> .e widget.h
icpp[qtcling]> .e widget.cpp
icpp[qtcling]> .gen
icpp[qtcling]> static auto w = go();
icpp[qtcling]> w->show();
icpp[qtcling]> w->raise();
```

By default, regular input is not retained in the edit buffer. To try statements such as `static auto w = go();` or `w->show();`, enter them directly.

## Note

Run these lessons in an environment with a display, since they open GUI windows. Calling `show()` in a headless environment may produce `Cannot create window: no screens available`.
