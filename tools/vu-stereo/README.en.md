# VuStereo

[日本語](README.md) | English

`VuStereo` is a macOS stereo VU meter for system audio playback.

It displays left and right system audio levels with analog-style VU meters.
The app uses Qt 6 Widgets and macOS ScreenCaptureKit.

![VuStereo stereo VU meters](vu-stereo.png)

VuStereo is designed as a visual desktop accessory for people who enjoy audio
gear and analog VU meters. It prioritizes the look and feel of the meter over
instrument-grade measurement accuracy, and keeps features intentionally small.

Read the user guide in [English Markdown](USER_GUIDE.en.md) or [PDF](USER_GUIDE.en.pdf).

## Version

The current release is recorded in [`VERSION`](VERSION). This file is the
single source for the CMake project version. Update it before configuring a
release build.

## Requirements

- macOS 13 or later
- Qt 6
- CMake 3.16 or later
- A C++17 compiler
- A local code signing identity named `vu-stereo Local Code Signing`

ScreenCaptureKit system-audio monitoring requires Screen Recording permission
on macOS. See [the signing guide](SIGNING.en.md) and [`USER_GUIDE.en.md`](USER_GUIDE.en.md)
for details.

## Build

```text
cmake -S . -B build
cmake --build build
open build/VuStereo.app
```

The default build signs `build/VuStereo.app` with the local code signing
identity documented in [the signing guide](SIGNING.en.md).

## Source Release

[Download the source archive with English documentation](https://github.com/Kenji-Sugita/qt-tools/blob/main/tools/vu-stereo/release/vu-stereo-1.0.0-source.en.zip?raw=true). Open `README.en.md` after extraction. The archive includes the original source distribution, the English guides and the VU meter screenshot.

Create a source distribution zip:

```text
cmake --build build --target source_release
```

The output is written under `release/`:

```text
release/vu-stereo-<version>-source.zip
```

The zip contains a top-level `vu-stereo/` directory. It includes the build
files, source files, resources, translations, user guide, signing notes, and
[privacy policy](PRIVACY.en.md) needed to build and review the app.
