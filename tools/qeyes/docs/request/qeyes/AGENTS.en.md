---
genpdf:
  format: book
  title: "Agent instructions — request"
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
- Classify loosely defined wishes under either “Nice to Have” or “Not Needed for Now,” as appropriate.
- State what the requirements must satisfy and leave implementation decisions to the design documents.
- When updating the requirements document, check whether related documents also need updating, as appropriate.
- Resolve paths relative to the root of the `qeyes/` directory.
