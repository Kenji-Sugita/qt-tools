# qjs

[日本語](README.md)

Use this Qt JavaScript REPL to develop functions for a QML application. You can save those functions to a JavaScript file or load a QML example and inspect how its bindings respond to property changes.

## Build and try it

Run these commands from this directory. You need CMake 3.16 or later, a C++17 compiler, Qt (Core, Gui, and Qml), and the readline development headers and library. The QML examples use Qt Quick.

```sh
cmake -S . -B build
cmake --build build
(cd build && ctest --output-on-failure)
./build/qjs --engine qml
```

```text
> .load examples/qml/01_width_binding.qml
> .qmlget label text
wide
> .qmlset root width 100
ok
> .qmlget label text
narrow
> .q
```

Run `./build/qjs` to try expressions and functions in the default JavaScript mode.

## Guide and distribution

- [User guide](USER_GUIDE.en.md) · [PDF](USER_GUIDE.en.pdf)
- [JavaScript examples](examples/qjs/) and [QML examples](examples/qml/)
- [How JavaScript differs between qjs and QML](QJS_QML_COMPARISON.en.md)
- [Source ZIP](qjs-release-20260414.zip)

The canonical distribution is in `~/Sites/tools/qjs/`. This directory contains the extracted release with a relative link in the test README. The two README files and the English translations of the user guide and comparison were added for this repository.
