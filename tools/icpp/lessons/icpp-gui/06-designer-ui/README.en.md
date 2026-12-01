# 06 Using a Qt Designer UI

## What You'll Learn

You'll generate `ui_form.h` from a `.ui` file, integrate it into the `Widget` class, and display the widget.

## Steps

```text
icpp[qtcling]> .designer form.ui
# Save form.ui in Qt Designer
icpp[qtcling]> .gen
icpp[qtcling]> .e widget.h
# Define a Widget class that uses ui_form.h, then save the file
icpp[qtcling]> .e widget.cpp
# Implement the widget using setupUi(this) to set up the controls from form.ui, then save the file
icpp[qtcling]> static auto w = go();
icpp[qtcling]> w->show();
icpp[qtcling]> w->raise();
icpp[qtcling]> .clean
icpp[qtcling]> .generated
```

## Expected Result

The button and slider you placed in the UI file appear. Clicking the button changes the label text, and moving the slider changes the numeric value.

## Notes

`.designer` opens Qt Designer and immediately returns control to icpp. After changing the UI, save it in Qt Designer before running `.gen`.

`form.ui` is the input to `uic`. Editing `widget.cpp` before `ui_form.h` exists results in an error.
