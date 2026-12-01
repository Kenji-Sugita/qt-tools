# 02 .ui Only

## What you'll learn

You'll learn the basic workflow for generating `ui_form.h` from a `.ui` file and using it from C++.

A `.ui` file is an XML file used by Qt Designer. In icpp, `.gen` runs `uic`, and `widget.cpp` includes the resulting `ui_form.h`.

## Before you start

This directory contains the following files.

```text
form.ui
widget.cpp
```

`widget.cpp` includes `ui_form.h`, which has yet to be generated.

## Steps

```text
icpp[qtcling]> .designer form.ui
icpp[qtcling]> .e widget.cpp
icpp[qtcling]> .gen
icpp[qtcling]> .defs
icpp[qtcling]> static auto w = go();
icpp[qtcling]> w->show();
icpp[qtcling]> w->raise();
```

## Expected results

- `.designer form.ui` does not automatically register `form.ui`.
- `.e widget.cpp` automatically registers `widget.cpp`.
- `.gen` generates `ui_form.h`.
- `.defs` displays `function QWidget *go()`.
- `go()` creates a `QWidget` with the UI set up.

## Why this works

A `.ui` file contains XML, so icpp cannot evaluate it directly. Pass it to `uic` and use the generated `ui_form.h` from C++.

## Common pitfalls

- If you evaluate `widget.cpp` before running `.gen`, evaluation fails because `ui_form.h` cannot be found.
- Adding `ui_form.h` with `.add` evaluates the header on its own, which makes it harder to work with.
- `.designer form.ui` alone leaves nothing to evaluate. You also need `.e widget.cpp` or `.add widget.cpp`.

## Further practice

Change `windowTitle` in `form.ui`, then rerun `.gen` and `static auto w = go();`.
