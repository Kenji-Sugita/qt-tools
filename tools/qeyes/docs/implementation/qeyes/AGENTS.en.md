---
genpdf:
  format: book
  title: "Agent instructions — implementation"
  date: 2026-04-16
---

# AGENTS

## Purpose

The `AGENTS.md` file in this directory defines the rules for generating or updating the `qeyes` implementation files and build configuration from `PRODUCT_DESIGN.md`, `UI_DESIGN.md`, `RENDERING_DESIGN.md`, and `AGENTS.md` when recreating the project from an empty `qeyes/` directory.

## Inputs

- `PRODUCT_DESIGN.md`
- `UI_DESIGN.md`
- `RENDERING_DESIGN.md`
- `AGENTS.md`

## Outputs

- `CMakeLists.txt`
- `main.cpp`
- `qeyes.rc`
- `assets/`

## Rules

- Follow the application implementation guidelines in `AGENTS.md` and use `Qt6::Widgets` and `QPainter`.
- Implement the functional responsibilities in `PRODUCT_DESIGN.md` in the window controls, settings, and exit behavior.
- Implement the dialog and interaction specifications from `UI_DESIGN.md` in the UI.
- Implement the drawing elements, cursor tracking, and repaint behavior specified in `RENDERING_DESIGN.md` in the rendering code.
- Place resources under `assets/` according to the resource management guidelines in `AGENTS.md`.
- Refer to `IMPLEMENTATION_TEMPLATE.md` as needed.
- Resolve paths relative to the root of the `qeyes/` directory.
