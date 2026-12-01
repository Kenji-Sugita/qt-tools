---
genpdf:
  format: book
  title: "Implementation Template"
  date: 2026-04-16
---

# Implementation Template

## Scope

- `CMakeLists.txt`
- `main.cpp`
- `qeyes.rc`
- `assets/`

## CMakeLists.txt

- Project name
- Version
- Use of `Qt6::Widgets`
- Executable target definition
- Required resource references

## main.cpp

- Application startup
- Main window definition
- Rendering
- Mouse cursor tracking
- Window movement by dragging with the left mouse button
- Exit on left-button double-click
- Open the settings dialog on right-click
- Save settings with `QSettings`

## qeyes.rc

- Windows icon reference
- Required resource definitions

## assets

- Icon layout that follows the resource management guidelines in `AGENTS.md`
- Consistency between master assets and their derivatives

## Checks

- The code implements the responsibilities specified in the detailed design documents.
- The implementation follows the implementation and platform guidelines.
- The build definition and resource references are complete.
