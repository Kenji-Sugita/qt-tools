# 03 Use a lambda to update a label on button clicks

## What you'll learn

You'll add `QLabel *label` and `int count` as members of the `Widget` class and use `connect` with a lambda to handle button clicks.

## Steps

```text
icpp[qtcling]> .e widget.h
# Define the Widget class with the label and count as members, then save the file
icpp[qtcling]> .e widget.cpp
# Connect the button's clicked signal to a lambda, then save the file
icpp[qtcling]> .gen
icpp[qtcling]> static auto w = go();
icpp[qtcling]> w->show();
icpp[qtcling]> w->raise();
```

## Expected result

The count displayed in the label increases each time you click the button.
