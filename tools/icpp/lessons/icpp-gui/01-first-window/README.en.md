# 01 Create a small Widget class in a header

## What you'll learn

You'll define a small `Widget` class entirely in `widget.h` and use `go()` in `widget.cpp` to display an instance.

## Steps

```text
icpp[qtcling]> .e widget.h
# Write the Widget class in the header and save the file
icpp[qtcling]> .e widget.cpp
# Write go() and save the file
icpp[qtcling]> .gen
icpp[qtcling]> .defs
icpp[qtcling]> static auto w = go();
icpp[qtcling]> w->show();
icpp[qtcling]> w->raise();
```

## Expected result

A small window with a title appears.

## Key points

For now, define the constructor inline in the header. This keeps a small class easy to experiment with and makes it a good starting point for practicing with icpp.

## Common mistakes

- Forgetting to run `.gen` before `static auto w = go();`
- Running only `go()->show();` without saving the return value, which makes the widget harder to work with later
