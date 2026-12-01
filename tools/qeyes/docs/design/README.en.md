---
genpdf:
  format: book
  title: "design/ README"
  date: 2026-04-16
---

# design/ README

This README provides a guide to the detailed design documents in `docs/design/`.

## Current Design Documents

- `PRODUCT_DESIGN.md`
  - Defines the features, state, and scope of `qeyes`
- `UI_DESIGN.md`
  - Defines the UI layout, interactions, and dialog structure
- `RENDERING_DESIGN.md`
  - Defines how the eyes are drawn, how they track the pointer, and how they are redrawn

## Design Documents That May Be Added Later

- `SETTINGS_DESIGN.md`
  - Documents the settings, storage keys, default values, and when settings are saved and restored
  - Add this document if the range of settings or the persistence specification expands
- `RESOURCE_DESIGN.md`
  - Documents the canonical sources for icons and other resources, their derivatives, and how they reference one another
  - Add this document if more resource types or update rules are introduced
