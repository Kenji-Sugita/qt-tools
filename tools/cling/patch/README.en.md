# Cling and qtcling patches

The numbers in the table identify the patches in the application examples below. The root repository in the original setup is `/usr/local/src/cling`.

| No. | Patch | Apply in | Purpose and prerequisites |
|---|---|---|---|
| 1 | [readline-patch/](readline-patch) | — | Original REPL patch. The current setup uses patch 2 and usually skips this one. |
| 2 | [readline-patch-japanese-input/](readline-patch-japanese-input) | `cling/` and `llvm-project/` | Current REPL patch with Japanese input support. Apply [0001-cling-add-periodic-callback-api-v2.diff](readline-patch-japanese-input/0001-cling-add-periodic-callback-api-v2.diff) under `cling/` and [0002-llvm-lineeditor-threaded-periodic-callback-v2.diff](readline-patch-japanese-input/0002-llvm-lineeditor-threaded-periodic-callback-v2.diff) under `llvm-project/`. |
| 3 | [cling-for-build-dependency.path](cling-for-build-dependency.path) | `cling/` | Works around a build resource dependency. |
| 4 | [llvm-win-utf8.diff](llvm-win-utf8.diff) | `llvm-project/` | Suppresses UTF-8 warnings on Windows. You can omit this patch when configuring CMake with `-DCMAKE_C_FLAGS_INIT="/utf-8"` and `-DCMAKE_CXX_FLAGS_INIT="/utf-8"`. |
| 5 | [cling-fix-L-command-silent-failure.patch](cling-fix-L-command-silent-failure.patch) | `cling/` | Warns when the library or file specified with `-L` does not exist. |
| 6 | [qtcling-startup-file-hook.diff](qtcling-startup-file-hook.diff) | `cling/` | Makes the Cling interactive UI load the file specified by `QTCLING_STARTUP_FILE`. Apply it after the Cling part of patch 2. |
| 7 | [qtcling-wrapper-qt-root-and-startup.diff](qtcling-wrapper-qt-root-and-startup.diff) | Root repository | Adds `QTCLING_QT_ROOT` and `QTCLING_STARTUP_FILE` support to the qtcling wrapper. If the changes are already committed in the root repository, you normally need only keep the diff for distribution or for reproducing the changes. |
| 8 | [qtcling-macos-show-config-check.diff](qtcling-macos-show-config-check.diff) | Root repository | Adds `--show-config` and `--check` to the macOS interactive wrapper. The initial implementation covers `bin/iqtcling.macos`; Linux, Windows and compiled mode are pending. |
| 9 | [qtcling-macos-module-list-generation.diff](qtcling-macos-module-list-generation.diff) | Root repository | Generates the module list in the macOS interactive wrapper. The initial implementation covers `bin/iqtcling.macos`. Supply the modules as a space-separated list, for example `QTCLING_MODULES="Core Gui Widgets Network"`. |
| 10 | [qtcling-macos-cling-root.diff](qtcling-macos-cling-root.diff) | Root repository | Lets the macOS interactive wrapper select the Cling REPL executable with `QTCLING_CLING_ROOT`. The default is `/usr/local/qtcling`. For a development build's `build/bin/cling`, run `QTCLING_CLING_ROOT=/usr/local/src/cling/build qtcling`. |

## Application examples

| Setup | Patches in order |
|---|---|
| macOS and Linux | In `cling/`, apply the Cling part of 2, followed by 3, 5 and 6. In `llvm-project/`, apply the LLVM part of 2. In the root repository, apply 7. |
| Configuration diagnostics for macOS interactive mode | Apply 8 in the root repository. |
| Generate the module list for macOS interactive mode | Apply 9 in the root repository. |
| Select the Cling REPL root for macOS interactive mode | Apply 10 in the root repository. |
| Windows | In `cling/`, apply 3, 5 and 6. In `llvm-project/`, apply 4 if needed. In the root repository, apply 7. |
