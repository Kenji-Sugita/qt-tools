# Native Windows 11 ARM64 Edition

Native Windows 11 ARM64 is officially supported in qtcling 1.2.0.
Interactive operation was verified on August 16, 2026, with Windows 11 ARM64,
Qt 6.11.1 ARM64, and Cling 1.3.
The current default kit is Qt 6.12.0. Testing with this kit on Windows hardware is still pending.

## Verified Features

- `bin/qtcling.cmd` launches the native ARM64 Cling REPL.
- libedit provides cursor movement, line editing, and command history.
- `qApp` provides access to `QApplication`.
- Qt events are processed while the REPL waits for input.
- A `QPushButton` can be displayed and its `clicked` signal can be used.
- Qt messages, including those from `qDebug()`, appear in the Git Bash console.
- Qt's function-pointer and lambda forms of `QObject::connect` both work.

For Japanese input, the Windows C runtime's character classification locale is set to UTF-8.
`0009-windows-libedit-utf8-locale.patch` sets it automatically during LineEditor initialization on Windows.
`icpp` handles Tab completion.

## Test Environment

```text
OS       Windows 11 ARM64
Qt       C:\Qt\6.11.1\msvc2022_arm64
Cling    1.3 (ARM64 native)
libedit  michaeljclark/libedit f3a98319002d0eca05e2a370a68b28a2afa6a822
SDK      Windows SDK 10.0.26100.0
Build    Release, -j 2
Memory   12 GB
```

Cling and LLVM were tested at the following pinned revisions.

```text
cling         af630d98
llvm-project  7c49650f1446
```

## Architecture

The Windows edition builds portable libedit as native ARM64 code to provide
the same REPL controls as macOS and Linux. The installation directory is `libedit-win-arm64/`.

The Qt event callback is implemented in `bin/qtcling-win.dll`. This DLL creates
a `QApplication` in native ARM64 code and calls `QCoreApplication::processEvents()`
while waiting for input. Because libedit on Windows uses a thread-dependent I/O
implementation, `el_gets()` stays on the main thread, and libedit invokes the
callback internally while it waits for input.

The Windows-specific startup code is in `src/qtguiwin-startup.cpp`. It makes the
`QApplication` header available to the REPL and corrects the `std::is_convertible`
check for Qt `connect` when Cling is used with the MSVC STL. All of this code is
in Windows-only files or inside `_WIN32` conditionals, so macOS and Linux are unaffected.

## Build

On a machine with 12 GB of memory, set build parallelism to 2.

Before configuring Cling, build portable libedit as an ARM64 Release build
in PowerShell and install it to `libedit-win-arm64/`.

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass `
  -File .\build-libedit-win.ps1
Test-Path .\libedit-win-arm64\lib\edit.lib
Test-Path .\libedit-win-arm64\share\libedit\termcap
```

Verify that both checks return `True`, then build Cling and LLVM in Git Bash.

```sh
./build-win.sh
```

`build-win.sh` also calls the same libedit script before configuring Cling, so
this step runs incrementally if libedit has already been built. Like `build.sh`
for macOS and Linux, it clones Cling and LLVM as needed, verifies the pinned
revisions, and then applies the required patches.
Both the build and installation of Cling and LLVM use the Release configuration.

Build the Windows Qt runtime callback DLL from the following CMake project.

```powershell
cmake -S .\windows -B .\build-qtcling-win-runtime -A ARM64 `
  "-UQt6*_DIR" -DCMAKE_PREFIX_PATH=C:\Qt\6.12.0\msvc2022_arm64
cmake --build .\build-qtcling-win-runtime --config Release -j 2
Copy-Item `
  .\build-qtcling-win-runtime\bin\Release\qtcling-win.dll `
  .\bin\qtcling-win.dll -Force
Test-Path .\bin\qtcling-win.dll
```

To install all build outputs together, run the following in PowerShell.
The default installation directory is `%LOCALAPPDATA%\qtcling`.

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass `
  -File .\install-win.ps1
& "$env:LOCALAPPDATA\qtcling\bin\qtcling.cmd"
```

Use `-InstallDir` to specify a different installation directory and `-QtRoot`
to specify a different Qt ARM64 kit.

## Launch

Launch from Git Bash, PowerShell, or Windows Terminal.

```sh
bin/qtcling.cmd
```

Do not place a file named `VERSION` in the source root. On Windows'
case-insensitive filesystem, it conflicts with the standard C++ header `<version>`.
Store the qtcling release version in `QTCLING_VERSION`.

The defaults are shown below.

```text
QTCLING_CLING_ROOT  <source-root>\qtcling-win-arm64
QTCLING_QT_ROOT     C:\Qt\6.12.0\msvc2022_arm64
QTCLING_STARTUP_FILE <source-root>\src\qtguiwin-startup.cpp
LIBEDIT_TERMCAP     <source-root>\libedit-win-arm64\share\libedit\termcap
```

## Examples

```cpp
qApp
#include <QPushButton>
const auto b = new QPushButton("OK?");
QObject::connect(b, &QPushButton::clicked,
                 []() { qDebug() << "Clicked"; });
b->show();
```

This example changes the window title and button text when the button is clicked.
Use an init-capture because Cling's top-level variables do not have automatic storage duration.

```cpp
QObject::connect(b, &QPushButton::clicked, [button = b]() {
    button->setWindowTitle("Clicked!");
    button->setText("Clicked");
});
```

## Main Changes to libedit on Windows

- Corrected architecture detection in CMake so ARM64 is identified correctly.
- Removed the hard-coded Windows SDK version.
- Removed the dependency on the x64 intrinsic `_lzcnt_u64`, which is unavailable on ARM64.
- Added headers, the static library, and termcap data to the installation.
- Made the termcap path configurable through `LIBEDIT_TERMCAP`.
- Implemented POSIX-compatible buffer allocation, buffer growth, and EOF handling in `getline()`.
- Enabled the Windows compatibility I/O layer to invoke the callback while waiting for input.

In particular, the old `getline()` wrote to an unallocated buffer when loading
history, causing the REPL to exit with an access violation after displaying its logo.

## Separation from macOS and Linux

macOS continues to use libedit from the Xcode SDK, and Linux continues to use
the system libedit. Neither platform loads the Windows-specific portable libedit,
DLL, cmd launcher, or MSVC STL workaround. Apart from the shared periodic
callback API, these Windows-specific changes leave the macOS and Linux execution
paths unchanged.
