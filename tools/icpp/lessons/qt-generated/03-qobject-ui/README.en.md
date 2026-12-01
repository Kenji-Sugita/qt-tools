# 03 Q_OBJECT + .ui

## What you'll learn

You'll learn how to use `Q_OBJECT` and a `.ui` file together.

In this setup, you need `.gen` to generate both `moc_widget.cpp` and `ui_form.h`.

## Before you start

This directory contains the following files.

```text
widget.h
form.ui
widget.cpp
```

`widget.cpp` includes `widget.h` and `ui_form.h` and includes `moc_widget.cpp` at the end.

## Steps

```text
icpp[qtcling]> .e widget.h
icpp[qtcling]> .designer form.ui
icpp[qtcling]> .e widget.cpp
icpp[qtcling]> .gen
icpp[qtcling]> .defs
icpp[qtcling]> .files
icpp[qtcling]> static auto w = go();
icpp[qtcling]> w->show();
icpp[qtcling]> w->raise();
```

## Expected results

- `.gen` generates `moc_widget.cpp`.
- `.gen` generates `ui_form.h`.
- `.defs` displays `go()`.
- `go()` creates a `Widget`.

## Why this works

`moc` processes `Q_OBJECT`, and `uic` processes `.ui` files. In icpp, `.gen` updates both generated files in one step.

Evaluate `widget.cpp` and let its usual include directives bring in the header and generated files.

## Common pitfalls

- Adding `widget.h` with `.add` evaluates the header on its own, which can cause problems with the class definition.
- If you evaluate `widget.cpp` before generating `ui_form.h`, the include fails.
- If you forget to run `.gen` after adding a slot, the code may appear to work while still using outdated meta-object information.

## Further practice

Add a simple public method to `widget.h`, then try `.gen` and `.r`.
