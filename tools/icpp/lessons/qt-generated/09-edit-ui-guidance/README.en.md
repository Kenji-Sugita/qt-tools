# 09 Guidance when editing a .ui file

## What you'll learn

You'll see how icpp reports that it has no C++ file to evaluate when you edit only a `.ui` file in Designer.

This exercise is designed to help you recognize and understand the message you get when the workflow cannot proceed.

## Before you begin

This directory contains only `form.ui`.

```text
form.ui
```

## Steps

```text
icpp[qtcling]> .designer form.ui
```

## Expected results

You should see guidance like this.

```text
Warning: Qt-generated files may be required. Run .gen to regenerate the moc/uic/rcc outputs, then restart.
There is no C++ file or edit buffer to evaluate. Run .e <file.cpp> or .add <file.cpp>, then run .gen.
```

## Why this works

The `.designer` command opens a `.ui` file for editing. C++ evaluation requires a separate source file. Use the `.ui` file as input to `uic`, then include the generated `ui_form.h` from the `.cpp` file.

## Common mistakes

- Assuming that editing a `.ui` file in Designer makes it possible to run the file directly.
- Running `.gen` with no `.cpp` file to evaluate.
- A generic error such as `No files or edit buffer to run.` leaves you without guidance on what to do next.

## Further practice

Add `widget.cpp`, then run `.add widget.cpp` followed by `.gen` to reproduce the setup in `02 .ui Only`.
