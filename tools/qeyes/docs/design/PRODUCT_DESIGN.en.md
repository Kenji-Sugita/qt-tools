---
genpdf:
  format: book
  title: "Detailed Product Design"
  date: 2026-04-16
---

# Detailed Product Design

## Purpose

Define the features, interactions, state, and configurable settings of `qeyes`.

## Features in Scope

- Always-visible eyes
- Mouse pointer tracking
- Window movement
- Application exit
- Color settings dialog
- Color settings persistence

## Functional Requirements

### 1. Always-Visible Display

- Display a small window containing two eyes
- Keep the window on top of other windows
- Use a transparent background

### 2. Gaze Tracking

- The eyes look toward the mouse pointer
- The irises and pupils move within the whites of the eyes

### 3. Basic Interactions

- Drag with the left mouse button to move the window
- Double-click with the left mouse button to exit the application
- Right-click to open the color settings dialog

### 4. Color Settings

- Allow the outline, sclera, iris, and pupil colors to be set individually
- Clicking a color preview opens the color picker dialog
- `Reset` restores the default for the corresponding setting
- `OK` saves the changes
- `Cancel` discards the changes

### 5. Persistence

- Save color settings in `QSettings`
- Restore them at the next launch

## State

### Retained State

- Window position
  - Currently not retained
- Color settings
  - Outline
  - Sclera
  - Iris
  - Pupil

## Out of Scope

- UI for resizing the window
- System tray integration
- Click-through behavior
- Management of multiple themes
- Advanced animation settings

## Future Enhancements

- Size settings
- Window position persistence
- Color theme switching
- Per-monitor behavior adjustments
