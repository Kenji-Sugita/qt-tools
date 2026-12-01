# 04 Connect a slider to class state

## What you'll learn

You'll add a `QSlider` and a `QLabel` to the `Widget` class and update the display from a private method.

## Steps

```text
icpp[qtcling]> .e widget.h
# Define the Widget class with a label, a slider, and an update method, then save the file
icpp[qtcling]> .e widget.cpp
# Implement the code that displays the slider's value in the label, then save the file
icpp[qtcling]> .gen
icpp[qtcling]> static auto w = go();
icpp[qtcling]> w->show();
icpp[qtcling]> w->raise();
```

## Expected result

The number displayed in the label changes as you move the slider.
