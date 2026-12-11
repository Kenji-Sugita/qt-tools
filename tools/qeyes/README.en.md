# qeyes

`qeyes` is a small Qt Widgets application that displays two eyes on the desktop,
following the direction of the mouse pointer.

## Features

- Frameless window with a transparent background
- Always on top by default
- Irises and pupils follow the mouse pointer
- Move by dragging with the left mouse button
- Exit with a left double-click
- Right-click to open the appearance settings dialog

## Building

```text
$ cmake -S . -B build
$ cmake --build build
```

## Running

On macOS:

```text
$ open build/qeyes.app
```

On other platforms:

```text
$ ./build/qeyes
```

## Basic Controls

- Left drag: Move the window
- Left double-click: Exit
- Right-click: Open the appearance settings dialog
- On macOS with always-on-top disabled: Use Command-Tab to bring the app forward. If an appearance or color dialog is open, focus returns to that dialog.

## Related Documents

- [English User Guide](USER_GUIDE.en.md) · [PDF](USER_GUIDE.en.pdf)
- [Documentation index](docs/README.en.md) · [PDF](docs/pdf/README.en.pdf)
- [Reading order and project stages](docs/READING_ORDER.en.md)
- [Applying AI tools across the development process](docs/consulting/README.en.md)
- [Prompts used for the Qeyes workflow](CODEX_PROMPT_FLOW.en.md)
- [Project implementation rules](docs/foundation/qeyes/AGENTS.en.md)
- User Guide 1.0: [Markdown](docs/guides/USER_GUIDE-1.0.md) · [PDF](docs/pdf/USER_GUIDE-1.0.pdf)
- User Guide 1.1: [Markdown](docs/guides/USER_GUIDE-1.1.md) · [PDF](docs/pdf/USER_GUIDE-1.1.pdf)
- User Guide 1.2: [Markdown](docs/guides/USER_GUIDE-1.2.md) · [PDF](docs/pdf/USER_GUIDE-1.2.pdf)
- Release Notes 1.0: `docs/releases/ReleaseNote-1.0.md`
- Release Notes 1.1: `docs/releases/ReleaseNote-1.1.md`
- Release Notes 1.2: `docs/releases/ReleaseNote-1.2.md`
- Release history: `docs/history/RELEASE_HISTORY.md`
