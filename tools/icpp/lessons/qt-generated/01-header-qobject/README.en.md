# 01 Header + Q_OBJECT

## What you'll learn

You'll learn the basic workflow for defining a class with `Q_OBJECT` in a header and using the output of `moc` from icpp.

Classes that use Qt features such as `signals`, `slots`, or `Q_PROPERTY` require `moc`. In icpp, use `.gen` to generate `moc_widget.cpp`, then evaluate the code again.

## Before you start

This directory contains the following files.

```text
widget.h
widget.cpp
```

At the end of `widget.cpp`, include the generated `moc_widget.cpp` file.

```cpp
#include "moc_widget.cpp"
```

## Steps

```text
icpp[qtcling]> .e widget.h
icpp[qtcling]> .e widget.cpp
icpp[qtcling]> .gen
icpp[qtcling]> .defs
icpp[qtcling]> static auto w = go();
icpp[qtcling]> w->show();
icpp[qtcling]> w->raise();
```

## Expected results

- `.e widget.h` does not automatically register `widget.h`.
- `.e widget.cpp` automatically registers `widget.cpp`.
- `.gen` generates `moc_widget.cpp`.
- `.defs` displays `function Widget *go()`.
- `static auto w = go();` creates a `Widget`.

## Why this works

`widget.h` is a header that `widget.cpp` includes. It is not evaluated as a standalone C++ file.

Include `moc_widget.cpp` from `widget.cpp` as well, without registering it directly with `.add`. Following the usual C++ include structure is more reliable than registering generated files individually.

## Common pitfalls

- If you forget `.i .`, icpp may fail to find the files referenced by `#include "widget.h"` or `#include "moc_widget.cpp"`.
- If you forget `.gen`, the include fails because `moc_widget.cpp` does not exist.
- Adding `moc_widget.cpp` directly with `.add` can cause problems with the order in which the generated code is evaluated.

## Further practice

Add a slot or `Q_PROPERTY` to `widget.h`, rerun `.gen`, then try `.defs` and `static auto w = go();`.
