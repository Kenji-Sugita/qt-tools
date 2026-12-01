# Appendix B. Understanding Generated Files

Qt sometimes requires generated files in addition to C++ source files.

| Input | Generated file | How to use it |
|---|---|---|
| `.h` / `.cpp` containing `Q_OBJECT` | `moc_*.cpp` / `*.moc` | Include from the `.cpp` file that uses it |
| `.ui` | `ui_*.h` | Include from the `.cpp` file that uses it |
| `.qrc` | `qrc_*.cpp` | Include from the `.cpp` file that uses it |
| `.ts` | `.qm` | Generate with `lrelease` and add to the `.qrc` file |

## moc placeholder

If `moc_*.cpp` or `*.moc` does not yet exist, icpp may create an empty placeholder to prevent an include error.

This makes it easier to get started. The placeholder contains no meta-object information, so always run `.gen` to generate the actual file when using `Q_OBJECT`, slots, signals, or `Q_PROPERTY`.

icpp does not create empty placeholders for `qrc_*.cpp`, `ui_*.h`, or `.qm` files. Use `.gen` or `lrelease` to generate the actual files.
