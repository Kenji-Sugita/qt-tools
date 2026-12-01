# 06 Q_OBJECT + .ui + .qrc

## What you'll learn

You'll learn how to use `Q_OBJECT`, `.ui`, and `.qrc` together.

This exercise brings together the steps for working with Qt-generated files in icpp.

## Before you begin

This directory contains the following files.

```text
widget.h
form.ui
resources.qrc
message.txt
widget.cpp
```

`widget.cpp` is the file to evaluate. The other files are included or used as inputs for code generation.

## Steps

```text
icpp[qtcling]> .designer form.ui
icpp[qtcling]> .e widget.h
icpp[qtcling]> .e widget.cpp
icpp[qtcling]> .qrc resources.qrc
icpp[qtcling]> .gen
icpp[qtcling]> .defs
icpp[qtcling]> .files
icpp[qtcling]> static auto w = go();
icpp[qtcling]> w->show();
icpp[qtcling]> w->raise();
```

## Expected results

- `moc_widget.cpp` is generated.
- `ui_form.h` is generated.
- `qrc_resources.cpp` is generated.
- The label in the UI displays the string from the resource.

## Why this works

Qt projects often use headers, UI files, and resources together. In icpp, understanding how `.gen` and `.add widget.cpp` work together makes this setup easier to manage.

## Common mistakes

- Treating `.ui` or `.qrc` files as files to evaluate.
- Forgetting `.i .`, so icpp cannot find the generated files referenced by the include directives.
- Forgetting to run `.gen` when generated files become outdated during editing.

## Further practice

Change both the title in `form.ui` and the contents of `message.txt`, then run `.gen` and check the result again.
