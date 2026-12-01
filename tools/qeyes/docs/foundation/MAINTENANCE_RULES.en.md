---
genpdf:
  format: book
  title: "Update Rules"
  date: 2026-04-16
---

# Update Rules

## Purpose

Help contributors decide what to update when they add documents or rules.

## Basic Rules

- When adding a document of an existing type, update `docs/history/RELEASE_HISTORY.md` as needed
- When introducing a new document type, add the type and its purpose to `docs/README.md`
- When adding a key document that users should consult, also update the links in the root `README.md`
- If a change affects the rules for document placement or naming, also update `AGENTS.md`
- After adding documents, run `git status` to make sure none remain untracked
- Before making the documents available on another host, verify that all required documents have been staged, committed, and pushed

## Revision Rules by Stage

- When a problem occurs in a stage, start by reviewing that stage's documents for revision
- Include the stage's input documents, templates, `AGENTS.md`, and `GENERATION_INSTRUCTION.md` in the review
- For `request` issues, focus on `REQUEST.md` and `docs/request/qeyes/AGENTS.md`
- For `requirements` issues, focus on the requirements specification, the requirements template, and `docs/requirements/qeyes/AGENTS.md`
- For `architecture` issues, focus on the high-level design document, the high-level design template, and `docs/architecture/qeyes/AGENTS.md`
- For `design` issues, focus on the detailed design document, the detailed design template, and `docs/design/qeyes/AGENTS.md`
- For `implementation` issues, focus on the implementation-stage documents and `docs/implementation/qeyes/AGENTS.md`
- For `verification` issues, focus on the verification-stage documents and `docs/verification/qeyes/AGENTS.md`
- If you can trace the problem to an upstream stage, go back to that stage and fix it there

## README Responsibilities

- `README.md`
  - Overview of the project as a whole
- `docs/README.md`
  - Guide to the `docs/` directory

## Update Decision Guide

- Add a versioned guide of an existing type
  - `docs/guides/USER_GUIDE-<version>.md`
  - `docs/history/RELEASE_HISTORY.md`
  - `README.md` if needed
- Add versioned release notes of an existing type
  - `docs/releases/ReleaseNote-<version>.md`
  - `docs/history/RELEASE_HISTORY.md`
  - `README.md` if needed
- Introduce a new document type
  - `docs/README.md`
  - `AGENTS.md`
  - A template if needed
- Add a rules document
  - `docs/README.md`
  - `AGENTS.md`
- Change the role of a README
  - `README.md`
  - `docs/README.md`
  - `AGENTS.md`

## Non-Goals

- Deciding the specifications of individual features
- Making design decisions about implementation code
- Making final UI design decisions
