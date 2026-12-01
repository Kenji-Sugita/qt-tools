---
genpdf:
  format: book
  title: "Agent instructions — architecture"
  date: 2026-04-16
---

# AGENTS

## Purpose

The `AGENTS.md` file in this directory defines the rules for generating or updating `OVERVIEW_DESIGN.md` from `REQUIREMENTS.md` when recreating the design from an empty `qeyes/` directory.

## Input

- `REQUIREMENTS.md`

## Output

- `OVERVIEW_DESIGN.md`

## Rules

- Organize the requirements into overall structure, main responsibilities, data flow, and nonfunctional design guidelines.
- Limit the level of detail about implementation and individual UI components.
- Summarize topics that belong in the detailed design at a high level.
- Refer to `OVERVIEW_DESIGN_TEMPLATE.md` as needed.
- Interpret paths relative to the root of `qeyes/`.
