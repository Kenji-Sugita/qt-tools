---
genpdf:
  format: book
  title: "Agent instructions — requirements"
  date: 2026-04-16
---

# AGENTS

## Purpose

The `AGENTS.md` file in this directory defines the rules for generating or updating `REQUIREMENTS.md` from `REQUEST.md` when recreating the project from an empty `qeyes/` directory.

## Input

- `REQUEST.md`

## Output

- `REQUIREMENTS.md`

## Rules

- Organize the requests into functional requirements, non-functional requirements, constraints, out-of-scope items, and acceptance criteria.
- Do not add mandatory requirements that are absent from the request document.
- State what must be delivered without specifying how to implement it.
- Refer to `REQUIREMENTS_TEMPLATE.md` as needed.
- Resolve paths relative to the root of the `qeyes/` directory.
