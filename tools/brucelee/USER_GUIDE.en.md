# Bruce Lee Quotes User Guide

Version 1.1.0. [日本語](USER_GUIDE.md)

## Overview

This Qt 6 Widgets desktop app displays 90 items in English and Japanese with source credits. The collection contains 50 short quotations and 40 sourced editorial summaries. Forty quotations have an idiomatic Japanese rendering, and each item has two editorial interpretations, for 180 interpretations in all. The app works offline.

## Install on macOS

The universal package supports Apple Silicon and Intel Macs running macOS 14.4 or later and includes Qt. The distribution record documents testing on macOS 26.6.2 on Apple Silicon.

1. Open the [universal DMG](brucelee-1.1.0-macos-universal.dmg).
2. Drag `BruceLeeQuotes.app` to the Applications shortcut in the disk image.
3. Open the app from Applications.

The app is ad-hoc signed. macOS may restrict normal launch because the app lacks Developer ID signing and Apple notarization.

## Run on Windows

Choose the [Windows x64 ZIP](BruceLeeQuotes-1.1.0-windows-x64.zip) for a 64-bit Intel or AMD PC, or the [Windows ARM64 ZIP](BruceLeeQuotes-1.1.0-windows-arm64.zip) for Windows on Arm. Extract the entire archive and launch `BruceLeeQuotes.exe` from the extracted folder. Keep the DLLs and plugin directories alongside the executable.

The archives include Qt 6.12.0 and the Visual C++ runtime. The maintainer reported a successful Windows launch. The minimum Windows version, exact test environment, and architecture coverage remain undocumented. Use the package filename, [manifest](manifest.json), and [SHA-256 checksums](SHA256SUMS.txt) to identify the release. The executable has no Windows version-information resource.

## Build from source

You need Qt 6.3 or later with Widgets, CMake 3.16 or later, and a C++17 compiler. Extract the [source ZIP](brucelee-1.1.0-source.zip) and run the following from `brucelee-1.1.0`. Adjust the Qt path for your installation. You can omit it when CMake finds Qt automatically.

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/macos
cmake --build build
open build/src/BruceLeeQuotes.app
```

In Qt Creator, open the root `CMakeLists.txt` and choose a Qt 6 kit. On Windows, run `BruceLeeQuotes.exe` from the build output, possibly under `Debug` or `Release`. The expected Linux executable is `./build/src/BruceLeeQuotes`. Linux runtime testing remains outstanding. The distribution record documents a build and run with Qt 6.12.1 on Apple Silicon.

## Controls

- Use Previous and Next to browse the collection. Navigation wraps between the first and last items.
- Choose Literal for the literal Japanese translation or Idiomatic for a freer rendering with editorial context. The app starts in Literal mode and remembers your choice while you browse.
- Ten quotations use the literal text alone. For these items, the app disables Idiomatic and gives a reason. Summary entries display a Japanese summary. Your Idiomatic selection resumes when you return to a quotation that supports it.
- Choose Interpretation 1 or 2 for two readings of the current item.
- Scroll the center pane for longer entries. Hover over the source credit to see its URL.

## Sources and interpretation

Quotations are short English excerpts from the cited sources. Japanese translations are the app's own. Summary entries contain editorial wording in both languages, and some podcast summaries draw on remarks by the hosts. Interpretations give the editors' readings. Film lines identify the title, year, and character. This is an unofficial app. Rights to the source texts and films belong to their respective holders. See the Japanese [source notes](SOURCES.md) for the material consulted and its coverage.

The source archive includes the implementation and data under `src/`, headers under `include/`, build configuration, and the original project documentation. The DMG includes the Qt-bundled app, an Applications shortcut, installation instructions, and documentation.
