# 05 Q_OBJECT + .qrc

## What you'll learn

You'll learn how to use `Q_OBJECT` and `.qrc` together.

This setup requires two generated files, `moc_widget.cpp` and `qrc_resources.cpp`.

## Before you begin

This directory contains the following files.

```text
widget.h
resources.qrc
message.txt
widget.cpp
```

`widget.cpp` includes `widget.h`, `qrc_resources.cpp`, and `moc_widget.cpp`.

## Steps

```text
icpp[qtcling]> .e widget.h
icpp[qtcling]> .qrc resources.qrc
icpp[qtcling]> .e widget.cpp
icpp[qtcling]> .gen
icpp[qtcling]> .defs
icpp[qtcling]> static auto w = go();
icpp[qtcling]> w->show();
icpp[qtcling]> w->raise();
```

## Expected results

- `.gen` generates `moc_widget.cpp`.
- `.gen` generates `qrc_resources.cpp`.
- `go()` creates a `Widget` that displays the string from the resource.

## Why this works

`moc` processes `Q_OBJECT`, and `rcc` processes `.qrc` files. Use `.gen` to update both generated files in one step.

## Common mistakes

- Forgetting to run `.gen` after changing `Q_OBJECT`.
- Forgetting to run `.gen` after changing a resource.
- Adding generated files directly with `.add`, which disrupts the evaluation order.

## Further practice

Modify both `message.txt` and `widget.h`, then run `.gen` once and check the result.
