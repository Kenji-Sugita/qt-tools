---
genpdf:
  format: book
  title: "Requirements Specification"
  date: 2026-04-16
---

# Requirements Specification

## Purpose

Define the functional requirements, non-functional requirements, constraints, and acceptance criteria for `qeyes`.

## Background

`qeyes` is a small application that stays open on the desktop and displays two eyes that look toward the mouse pointer.

In addition to serving as a visual accessory, it is intended to demonstrate transparent rendering and pointer tracking with Qt Widgets, as well as how to implement a lightweight utility that stays running.

## Target Users

- Users who want a small desktop accessory
- Developers looking for examples of Qt Widgets rendering and user interfaces that track the mouse pointer

## Use Cases

- Keep a pair of small eyes visible on the desktop
- Enjoy watching the eyes follow the mouse pointer
- Use the application as a reference implementation for transparent rendering and custom painting in Qt

## Functional Requirements

### 1. Display

- The application must be able to display a window containing two eyes.
- The window must support staying on top of other windows.
- The background must be transparent.

### 2. Gaze Tracking

- The eyes must look toward the mouse pointer.
- The irises and pupils must stay within the whites of the eyes.

### 3. Basic Controls

- Dragging with the left mouse button must move the window.
- Double-clicking with the left mouse button must quit the application.
- Right-clicking must open the color settings dialog.

### 4. Color Settings

- Users must be able to change the colors of the outlines, whites, irises, and pupils.
- Users must be able to select colors from the color previews.
- `Reset` must restore the default colors.
- `OK` must apply and save the changes.
- `Cancel` must discard the changes.

### 5. Settings Persistence

- The application must be able to save color settings.
- The application must be able to restore saved color settings on the next launch.

## Non-Functional Requirements

- The application must be based on Qt Widgets.
- Rendering must use `QPainter`.
- The application must be lightweight enough to keep running.
- The application must have no dependency on QML / Qt Quick.
- macOS-specific handling must be kept to the minimum necessary.

## Constraints

- A user interface for resizing the window is optional.
- Saving the window position is optional.
- Theme support is optional.
- System tray integration is optional.

## Out of Scope

- Complex animations
- Detailed theme management
- Management of multiple profiles
- An interface for advanced accessibility settings

## Acceptance Criteria

- Two eyes appear when the application launches.
- The gaze shifts as the mouse pointer moves.
- Dragging with the left mouse button moves the window.
- Double-clicking with the left mouse button quits the application.
- Right-clicking opens the color settings dialog.
- Changes to the color settings persist after restarting the application if they were saved.

## Related Design Documents

- High-level design: `docs/architecture/OVERVIEW_DESIGN.md`
- Detailed design:
  - `docs/design/PRODUCT_DESIGN.md`
  - `docs/design/UI_DESIGN.md`
  - `docs/design/RENDERING_DESIGN.md`
