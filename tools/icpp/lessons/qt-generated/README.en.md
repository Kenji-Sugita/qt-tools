# icpp Lessons on Qt-Generated Code

These lessons give you hands-on practice with Qt code that uses `moc` / `uic` / `rcc` / `lrelease` in icpp.

Use this directory for hands-on practice and `verification/qt-generated/` for verification.

## Getting Started

Change to each lesson’s directory and follow the steps in its `README.en.md` using icpp.

```sh
cd lessons/qt-generated/01-header-qobject
../../../build/icpp
```

Once icpp starts, the usual workflow is as follows.

```text
icpp[qtcling]> .add widget.cpp
icpp[qtcling]> .gen
icpp[qtcling]> .defs
```

## What You’ll Learn

- You can edit `.h` / `.ui` / `.qrc` / `.ts` files, but icpp does not register them automatically
- Use `.e <file.cpp>` or `.add <file.cpp>` to include a `.cpp` file for evaluation
- Run `moc` / `uic` / `rcc` with `.gen`
- Use `.autogen on` to generate files automatically before `.r` runs
- Check the results with `.defs` / `.p`
- Diagnose `objectName` mismatches with the interpreter’s diagnostics and `.uiinfo`

## Command Files

Each lesson also includes an `input.icpp` reference file for running the README commands in one batch.

```sh
../../../build/icpp < input.icpp > output.txt 2>&1
```

Lessons that call `show()` to display a widget require a GUI session. Running them non-interactively in a headless environment may produce `Cannot create window: no screens available`.

This directory is primarily for learning by running the commands yourself. Use `verification/qt-generated/` for automated verification.

## Lesson files

- [01-header-qobject](01-header-qobject/README.en.md)
- [02-ui-only](02-ui-only/README.en.md)
- [03-qobject-ui](03-qobject-ui/README.en.md)
- [04-qrc-only](04-qrc-only/README.en.md)
- [05-qobject-qrc](05-qobject-qrc/README.en.md)
- [06-qobject-ui-qrc](06-qobject-ui-qrc/README.en.md)
- [07-translations](07-translations/README.en.md)
- [08-autogen-qrc](08-autogen-qrc/README.en.md)
- [09-edit-ui-guidance](09-edit-ui-guidance/README.en.md)
- [10-qrc-regeneration](10-qrc-regeneration/README.en.md)
- [11-broken-ui-failure](11-broken-ui-failure/README.en.md)
