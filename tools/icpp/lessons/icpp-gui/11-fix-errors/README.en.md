# 11 Fix Errors

## What You’ll Learn

When an `objectName` in a `.ui` file differs from the name referenced in C++, use icpp diagnostics and `.uiinfo` to identify the cause.

## Steps

```text
icpp[qtcling]> .designer form.ui
# Review and save form.ui
icpp[qtcling]> .gen
icpp[qtcling]> .e widget.h
# Write and save a Widget class that inherits privately from the UI class in ui_form.h
icpp[qtcling]> .e widget.cpp
# Write and save an implementation that references the nonexistent messageLabel, then check the diagnostic
icpp[qtcling]> .uiinfo form.ui
icpp[qtcling]> .e widget.cpp
# Change messageLabel to titleLabel
# Save and return to icpp
icpp[qtcling]> .gen
icpp[qtcling]> static auto w = go();
icpp[qtcling]> w->show();
icpp[qtcling]> w->raise();
icpp[qtcling]> .clean
```

## Expected Result

Evaluating `widget.cpp` produces an error indicating that `messageLabel` does not exist in `Widget` or `Ui::Form`.

Use `.uiinfo form.ui` to verify that the label’s actual `objectName` is `titleLabel`.

## Going Further

`widget.cpp` references an `objectName` that does not exist.

```cpp
messageLabel->setText("Fixed");
```

In `form.ui`, the label’s `objectName` is `titleLabel`. Update the C++ code as follows.

```cpp
titleLabel->setText("Fixed");
```

After making the change, run `.gen` again. Verify that `go()` can create the widget.
