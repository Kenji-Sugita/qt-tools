# ChatInstructor User Guide

[日本語](USER_GUIDE.md)

ChatInstructor is a Qt Quick app for AI seminars and demonstrations. Set up prompts in advance, click to copy them during the session, and paste them into the AI input field. The presenter controls submission and execution.

This is the first prototype. The initial macOS build and main interactions were checked with Qt 6.12.0. A full presenter rehearsal remains outstanding.

## 1. Build and launch

The distribution is a [source ZIP](ChatInstructor-prototype-20261128-source.zip). You need Qt 6.5 or later with Qt Quick and Quick Controls 2, a C++17 compiler, CMake, and Ninja. The initial interaction checks cover macOS with Qt 6.12.0.

Extract the archive and enter `ChatInstructor-prototype-20261128`. Put the selected Qt kit's `qt-cmake` on your PATH and run:

```sh
qt-cmake -S . -B build -G Ninja
cmake --build build
open build/src/ChatInstructor.app
```

You can run the same commands from the extracted source in this repository.

## 2. Prepare prompts in the Registration tab

- Enter a prompt and click Register to append it to the list. You can enter multiline text.
- Select a prompt to edit it, insert a prompt before or after it, or move it up or down.
- Check the prompt in the confirmation dialog before deleting it. Saved prompts and their order persist across launches.

## 3. Use the Seminar tab during a session

- Switch to the Seminar tab and click a prompt to copy its full text to the clipboard.
- Paste the prompt into the AI input field, review it, and send it when ready.
- A copied prompt changes color. Click it again to copy it again. Restarting the app resets the copied indicators.
- In Settings, select the navy, light, or high-contrast color scheme.

## 4. Prepare for a live session

- The prototype handles text prompts. The color indicator records the clipboard action.
- Save new or edited prompts before closing the app. Unsaved input is discarded.
- Check the prompt order, copying, and visibility of the colors on the projector before the session. Follow your organization's rules for confidential and personal information.
