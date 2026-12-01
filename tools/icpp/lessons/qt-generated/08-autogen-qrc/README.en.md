# 08 autogen + .qrc

## What you'll learn

You'll learn how `.autogen on` can automatically update the required Qt-generated files before reevaluation with `.e` or `.r`.

You normally run `.gen` explicitly. Autogen is convenient when you're making repeated edits.

## Before you begin

This directory contains the following files.

```text
resources.qrc
message.txt
widget.cpp
```

## Steps

```text
icpp[qtcling]> .autogen on
icpp[qtcling]> .e widget.cpp
icpp[qtcling]> .defs
icpp[qtcling]> .files
icpp[qtcling]> static auto w = go();
icpp[qtcling]> w->show();
icpp[qtcling]> w->raise();
```

## Expected results

- `Autogen: on` appears.
- `Autogen: run_all` appears before `.e widget.cpp` reevaluates the file.
- `qrc_resources.cpp` is generated.
- `go()` creates a widget that displays the contents of the resource.

## Why this works

With `.autogen on`, icpp runs `run_all` before reevaluation with `.e` or `.r` only when Qt-generated files appear to be needed. This helps when you forget to run `.gen`.

## Common mistakes

- With autogen off, `.r` alone does not update generated files.
- If an edit buffer contains unsaved changes, you may need to save it before autogen runs.
- To prevent automatic generation from running unexpectedly, switch back to `.autogen off`.

## Further practice

Run `.status` to check the autogen state and the registered files.
