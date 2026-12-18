# Bruce Lee Quotes

[日本語](README.md)

Bruce Lee Quotes 1.1.0 is a Qt Widgets desktop app for reading 50 short quotations and 40 editorial summaries in English and Japanese. Each item includes its source and two editorial interpretations. For quotations with an idiomatic Japanese rendering, you can switch between literal and idiomatic translations. The app works offline.

## Downloads and guide

| Platform | Package |
|---|---|
| macOS 14.4 or later, Apple Silicon and Intel | [Universal DMG](brucelee-1.1.0-macos-universal.dmg) |
| Windows x64 | [Windows x64 ZIP](BruceLeeQuotes-1.1.0-windows-x64.zip) |
| Windows ARM64 | [Windows ARM64 ZIP](BruceLeeQuotes-1.1.0-windows-arm64.zip) |
| Source code | [Source ZIP](brucelee-1.1.0-source.zip) |

See the [English user guide](USER_GUIDE.en.md), [release manifest](manifest.json), and [SHA-256 checksums](SHA256SUMS.txt). The [change log](CHANGELOG.md) and [source notes](SOURCES.md) are in Japanese.

The distribution comes from `~/Sites/tools/brucelee/`. The source files are also available directly in this directory.

## Build from this checkout

Use Qt 6.3 or later with Widgets, CMake 3.16 or later, and a C++17 compiler. Set the prefix to your Qt installation if CMake needs help finding it.

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/macos
cmake --build build
open build/src/BruceLeeQuotes.app
```
