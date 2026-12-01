# 11 Diagnosing an objectName Mismatch

## What You’ll Learn

You’ll learn how to use the interpreter’s diagnostics and `.uiinfo` to identify a mismatch between an `objectName` in a `.ui` file and the name referenced in C++.

Knowing where to look when something fails makes it easier to experiment with icpp.

## Before You Begin

This directory contains the following files.

```text
form.ui
widget.cpp
```

`form.ui` is valid XML. `widget.cpp` deliberately references an `objectName` that does not exist.

## Steps

```text
icpp[qtcling]> .add widget.cpp
icpp[qtcling]> .gen
icpp[qtcling]> .uiinfo form.ui
```

## Expected Results

- Evaluating `widget.cpp` displays an error indicating that `Ui::Form` has no member named `messageLabel`
- The interpreter’s diagnostic identifies the missing name
- `.uiinfo form.ui` shows that the label’s actual `objectName` is `titleLabel`

## Why This Happens

After changing a widget’s `objectName` in Designer, it’s easy to forget to update the corresponding `ui->...` or `ui....` references in C++. In this case, code generation from the `.ui` file succeeds, but evaluation fails because the C++ code references a name that does not exist in the generated `ui_form.h`.

## Common Mistakes

- Looking only at `widget.cpp` and overlooking the `objectName` in the `.ui` file
- Running `.gen` repeatedly without reading the interpreter’s diagnostics
- Trying to edit `ui_form.h` directly

## Further Practice

`widget.cpp` references an `objectName` that does not exist.

```cpp
ui.messageLabel->setText("Fixed");
```

In `form.ui`, the label’s `objectName` is `titleLabel`. Change the C++ line to `ui.titleLabel->setText("Fixed");`, then run `.gen` again.
