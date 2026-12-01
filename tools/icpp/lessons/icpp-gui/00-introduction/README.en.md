# 00 Introduction

## What you'll learn

You'll go over the basics of using icpp. In these lessons, you'll write C++ in an external editor, use icpp to generate code and evaluate it, and display a window with `w->show()`.

## Common commands

```text
.e widget.cpp     Open the file in an editor and evaluate it after closing the editor
.gen              Generate code with moc/uic/rcc, then evaluate again
.defs             List defined functions and classes
.files            List registered files
.status           Show the current state
.errors           Show the most recent errors
```

## Basic workflow

```text
icpp[qtcling]> .e widget.cpp
# Write the Widget class and go(), then save the file
icpp[qtcling]> .gen
icpp[qtcling]> .defs
icpp[qtcling]> static auto w = go();
icpp[qtcling]> w->show();
icpp[qtcling]> w->raise();
```

## Key points

`go()` is the common entry point throughout these lessons. Put the actual logic in the `Widget` class and generally keep `go()` to a single statement, `return new Widget;`.

These lessons omit `deleteLater()`. For now, focus on displaying the widget you've created and observing how it behaves.
