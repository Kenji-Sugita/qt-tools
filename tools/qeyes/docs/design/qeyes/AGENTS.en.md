---
genpdf:
  format: book
  title: "Agent instructions — design"
  date: 2026-04-16
---

# AGENTS

## Role

This directory’s `AGENTS.md` defines the rules for generating or updating the detailed design documents from `OVERVIEW_DESIGN.md` when reconstructing the project from an empty `qeyes/` directory.

## Input

- `OVERVIEW_DESIGN.md`

## Output

- `PRODUCT_DESIGN.md`
- `UI_DESIGN.md`
- `RENDERING_DESIGN.md`

## Rules

- Document feature responsibilities and state in `PRODUCT_DESIGN.md`.
- Document screens, interactions, and dialogs in `UI_DESIGN.md`.
- Document drawing elements, layout calculations, tracking, and redrawing in `RENDERING_DESIGN.md`.
- Avoid duplication and keep each document focused on its designated role.
- Refer to `UI_DESIGN_TEMPLATE.md` as needed.
- Resolve paths relative to the root of the `qeyes/` directory.
