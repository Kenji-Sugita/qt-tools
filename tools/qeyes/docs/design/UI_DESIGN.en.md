---
genpdf:
  format: book
  title: "Detailed UI Design"
  date: 2026-04-16
---

# Detailed UI Design

## Purpose

Define the screen layout, interaction flows, and dialog structure of `qeyes`.

## Screens and Dialogs

- Main window
- Color settings dialog
- Color picker dialog

## 1. Main Window

### Role

- Display two eyes
- Show the eyes tracking the pointer
- Support a minimal set of interactions

### Display Characteristics

- Frameless
- Transparent background
- Always on top
- Tool window
- Does not activate on launch

### Interactions

- Drag with the left mouse button
  - Move the window
- Double-click with the left mouse button
  - Exit the application
- Right-click
  - Open the color settings dialog

## 2. Color Settings Dialog

### Role

- Edit the eye colors

### Settings

- Outline
- Sclera
- Iris
- Pupil

### Row Layout

Each row contains the following elements.

- Label
- Color preview
- `Reset` button

### Color Preview

- Use the current color as the background
- Display the color code as centered text
- Use a monospace font for the text
- Size the text to match the apparent size of standard button text
- Left-click to open the color picker dialog

### Dialog Footer

- `Cancel`
- `OK`

### Behavior

- `Reset`
  - Restore the corresponding setting to its default
- `Cancel`
  - Discard the edits
- `OK`
  - Apply and save the edits

## 3. Color Picker Dialog

### Role

- Select a color

### Behavior

- Apply the selected color to the corresponding setting only when the selection is confirmed
- Leave the setting unchanged if the dialog is canceled

## Platform Differences

- On macOS, make only the adjustments needed to address visual differences from standard buttons
- Avoid unnecessary platform-specific exceptions elsewhere
