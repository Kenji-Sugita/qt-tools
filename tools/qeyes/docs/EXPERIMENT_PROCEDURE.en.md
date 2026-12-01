---
genpdf:
  format: book
  title: "Experimental Procedure"
  date: 2026-04-15
---

# Experimental Procedure

## Objective

Run the stages from `request` through `verification` in an empty `qeyes/` directory to test whether the documents and implementation can be reproduced.

## Prerequisites

- Use an empty directory named `qeyes/`. Copy the English files there using the ordinary filenames in the instructions.
- At each stage, install that stage’s `AGENTS.en.md` as `qeyes/AGENTS.md`.
- If a problem occurs at any stage, review that stage's documents, templates, `AGENTS.md`, and `GENERATION_INSTRUCTION.md`.

## Procedure

### Initial Setup

- Create an empty `qeyes/` directory.

### request / Request

- Place `REQUEST.md` at the root of `qeyes/`.
- Copy `docs/request/qeyes/AGENTS.md` to `qeyes/AGENTS.md`.
- Follow `docs/request/GENERATION_INSTRUCTION.md` to generate `REQUIREMENTS.md`.
- Verify that `REQUIREMENTS.md` organizes the request into functional requirements, non-functional requirements, constraints, out-of-scope items, and acceptance criteria.

### requirements / Requirements Definition

- Replace `qeyes/AGENTS.md` with `docs/requirements/qeyes/AGENTS.md`.
- If needed, place `REQUIREMENTS_TEMPLATE.md` at the root of `qeyes/`.
- Follow `docs/requirements/GENERATION_INSTRUCTION.md` to update or finalize `REQUIREMENTS.md`.

### architecture / High-Level Design

- Replace `qeyes/AGENTS.md` with `docs/architecture/qeyes/AGENTS.md`.
- If needed, place `OVERVIEW_DESIGN_TEMPLATE.md` at the root of `qeyes/`.
- Follow `docs/architecture/GENERATION_INSTRUCTION.md` to generate `OVERVIEW_DESIGN.md`.
- Verify that `OVERVIEW_DESIGN.md` describes the overall structure, major responsibilities, data flow, and approach to non-functional requirements.

### design / Detailed Design

- Replace `qeyes/AGENTS.md` with `docs/design/qeyes/AGENTS.md`.
- If needed, place `UI_DESIGN_TEMPLATE.md` at the root of `qeyes/`.
- Follow `docs/design/GENERATION_INSTRUCTION.md` to generate `PRODUCT_DESIGN.md`, `UI_DESIGN.md`, and `RENDERING_DESIGN.md`.
- Verify that each detailed design document has a distinct purpose and that together they cover the design without duplication or gaps.

### implementation / Implementation

- Replace `qeyes/AGENTS.md` with `docs/implementation/qeyes/AGENTS.md`.
- If needed, place `IMPLEMENTATION_TEMPLATE.md` at the root of `qeyes/`.
- Follow `docs/implementation/GENERATION_INSTRUCTION.md` to generate `CMakeLists.txt`, `main.cpp`, `qeyes.rc`, and `assets/`.
- Verify that the implementation artifacts exist and follow the detailed design documents and the guidance in `AGENTS.md`.

### verification / Verification

- Replace `qeyes/AGENTS.md` with `docs/verification/qeyes/AGENTS.md`.
- If needed, place `BUILD_RESULT_TEMPLATE.md`, `VERIFICATION_RESULT_TEMPLATE.md`, and `ISSUES_TEMPLATE.md` at the root of `qeyes/`.
- Follow `docs/verification/GENERATION_INSTRUCTION.md` to generate `BUILD_RESULT.md`, `VERIFICATION_RESULT.md`, and `ISSUES.md`.
- The experimental run is complete once `BUILD_RESULT.md`, `VERIFICATION_RESULT.md`, and `ISSUES.md` are all present.

## Completion Criteria for Each Stage

- `request`
  - The inputs and `AGENTS.md` needed to generate `REQUIREMENTS.md` are present.
- `requirements`
  - `REQUIREMENTS.md` provides a usable requirements definition.
- `architecture`
  - `OVERVIEW_DESIGN.md` provides a usable high-level design.
- `design`
  - `PRODUCT_DESIGN.md`, `UI_DESIGN.md`, and `RENDERING_DESIGN.md` each fulfill a distinct role.
- `implementation`
  - `CMakeLists.txt`, `main.cpp`, `qeyes.rc`, and `assets/` are all present.
- `verification`
  - `BUILD_RESULT.md`, `VERIFICATION_RESULT.md`, and `ISSUES.md` are all present.

<div class="page-break"></div>

## Which Stage to Revisit After a Failure

- If the requirements have the wrong level of detail or unsuitable content, return to `request` or `requirements`.
- If the system is poorly partitioned, return to `architecture`.
- If responsibilities are poorly divided among the detailed design documents, return to `design`.
- If the implementation is inconsistent or incomplete, return to `implementation`.
- If verification checks or results are incomplete, review `verification`.
- If you can trace the cause of a problem to an upstream stage, return to that stage and fix it there.

## Notes

- The priority for the first run is to find where the process gets stuck. A fully successful run is secondary.
- Update the documents for the affected stage to address gaps found during the experiment and improve reproducibility.
- Replace `AGENTS.md` at each stage during the experiment. Decide separately which content to retain as the authoritative version.
