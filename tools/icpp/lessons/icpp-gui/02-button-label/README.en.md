# 02 Separate the header and implementation

## What you'll learn

You'll declare the `Widget` class in `widget.h` and implement its constructor in `widget.cpp`.

## Steps

```text
icpp[qtcling]> .e widget.h
# Declare the Widget class and save the file
icpp[qtcling]> .e widget.cpp
# Write a constructor that creates a label and a button, then save the file
icpp[qtcling]> .gen
icpp[qtcling]> static auto w = go();
icpp[qtcling]> w->show();
icpp[qtcling]> w->raise();
```

## Expected result

A window with a label and a button appears.

## Key points

Leave click handling for later. First, get comfortable with the basic pattern of separating the header from the implementation.
