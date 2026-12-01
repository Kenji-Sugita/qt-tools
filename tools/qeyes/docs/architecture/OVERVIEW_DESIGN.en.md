---
genpdf:
  format: book
  title: "High-Level Design"
  date: 2026-04-16
---

# High-Level Design

## Purpose

Define the overall structure, main responsibilities, and data flow of `qeyes`, and establish the design principles that guide the detailed design documents.

## Scope

- Main window
- Rendering
- Input handling
- Color settings dialog
- Settings persistence
- Resource references

## Out of Scope

- Detailed specifications for individual features
- Precise dimensions of individual UI components
- Mathematical details of the rendering algorithm
- Detailed image generation procedures

## System Overview

`qeyes` is a small Qt Widgets application that displays two eyes that look toward the mouse pointer.

The application consists of the following elements.

- A main window that remains visible
- Eye rendering
- Mouse input handling
- A color settings dialog
- Settings persistence via `QSettings`
- References to resources such as icons

## Components

### 1. Main Window

Responsibilities

- Display two eyes
- Receive mouse input
- Drive repainting

### 2. Rendering

Responsibilities

- Draw the outlines, whites, irises, and pupils
- Position the irises and pupils based on the mouse pointer position

### 3. Input Handling

Responsibilities

- Move the window when dragged with the left mouse button
- Quit the application on a left-button double-click
- Open the color settings dialog on a right-click

### 4. Color Settings Dialog

Responsibilities

- Edit color settings
- Display color previews
- Open the color picker dialog

### 5. Settings Persistence

Responsibilities

- Save color settings to `QSettings`
- Restore settings at startup

### 6. Resource References

Responsibilities

- Provide the application icon for each platform
- Serve as references in build settings and resource files

## Main Data Flows

### At Startup

1. Start the application.
2. Create the main window.
3. Load color settings from `QSettings`.
4. Show the window.

### During Normal Operation

1. Request a repaint on a timer.
2. Get the current mouse pointer position.
3. Calculate the position of each eye component.
4. Draw the eyes in the window.

### When Color Settings Change

1. Right-click to open the color settings dialog.
2. Open the color picker dialog from a color preview.
3. Apply the color settings when the user clicks `OK`.
4. Save the settings to `QSettings`.
5. Repaint the window to reflect the changes.

## Division of Responsibilities

- Main window
  - Display, input reception, and repaint initiation
- Rendering
  - Eye appearance and pointer tracking calculations
- Dialog
  - Settings editor UI and temporary state
- Settings persistence
  - Persistent storage and management of default values
- Resources
  - Icons for each platform

## Nonfunctional Design Guidelines

- Use Qt Widgets as the application framework.
- Use `QPainter` for rendering.
- Keep the application lightweight and designed to stay running.
- Keep macOS-specific handling to a minimum.
- Minimize reliance on image assets.

## Related Detailed Design Documents

- Functional specification in `docs/design/PRODUCT_DESIGN.md`
- UI structure in `docs/design/UI_DESIGN.md`
- Rendering and behavior in `docs/design/RENDERING_DESIGN.md`

## Future Extensions

- If more settings are added, add `SETTINGS_DESIGN.md`.
- If resource management becomes more complex, add `RESOURCE_DESIGN.md`.
- If more architectural components are added, split the documentation into separate files under `docs/architecture/`.
