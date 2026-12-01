# 04 .qrc Only

## What you'll learn

You'll learn how to generate `qrc_resources.cpp` from a `.qrc` file and read text from a resource.

To embed images, text, or other files as Qt resources, you need to generate resource code with `rcc`.

## Before you start

This directory contains the following files.

```text
resources.qrc
message.txt
widget.cpp
```

`resources.qrc` lists `message.txt` as a resource.

## Steps

```text
icpp[qtcling]> .qrc resources.qrc
icpp[qtcling]> .e widget.cpp
icpp[qtcling]> .gen
icpp[qtcling]> .defs
icpp[qtcling]> .files
icpp[qtcling]> static auto w = go();
icpp[qtcling]> w->show();
icpp[qtcling]> w->raise();
```

## Expected results

- `.qrc resources.qrc` does not automatically register `resources.qrc`.
- `.e widget.cpp` automatically registers `widget.cpp`.
- `.gen` generates `qrc_resources.cpp`.
- `go()` creates a widget that displays the contents of `message.txt`.

## Why this works

The `.qrc` file serves as input to `rcc`. Including the generated `qrc_resources.cpp` from `widget.cpp` makes the resource available.

## Common pitfalls

- Editing the `.qrc` file alone does not update the generated file.
- Adding `qrc_resources.cpp` directly with `.add` can cause problems because of how the generated code is structured.
- An incorrect resource path results in `open failed`.

## Further practice

Change the contents of `message.txt`, rerun `.gen`, then call `go()` again to check what the widget displays.
