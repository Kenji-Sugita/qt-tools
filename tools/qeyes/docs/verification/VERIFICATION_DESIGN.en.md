---
genpdf:
  format: book
  title: "Verification Process Design"
  date: 2026-04-16
---

# Verification Process Design

## Purpose

Define the process for verifying that the `qeyes` implementation artifacts were generated correctly in accordance with the design documents and implementation guidelines.

## Inputs

- `CMakeLists.txt`
- `main.cpp`
- `qeyes.rc`
- `assets/`
- `AGENTS.md`

## Outputs

- `BUILD_RESULT.md`
- `VERIFICATION_RESULT.md`
- `ISSUES.md`

## Responsibilities

- Verify that the build definition is valid.
- Verify that the application starts and that basic operations work.
- Verify that resource references are intact.
- Verify that settings and rendering meet the key requirements.
- Record build results, runtime results, and items requiring correction in the designated output files.

## Verification Scope

- Build configuration generation with `cmake`
- Application build
- Application startup
- Mouse tracking
- Window movement
- Quit operation
- Color settings dialog
- Saving and reloading settings

<div class="page-break"></div>

## Out of Scope

- Detailed performance measurement
- Setting up automated UI tests
- Verifying distribution packages

## Completion Criteria

- The build succeeds.
- The application starts.
- Key operations work as specified.
- The build verification results are recorded in `BUILD_RESULT.md`.
- The runtime verification results are recorded in `VERIFICATION_RESULT.md`.
- Any known discrepancies are recorded in `ISSUES.md`.

## Future Expansion

If verification work such as the following becomes necessary, split the documentation for this process into separate documents.

- Automated testing
- Platform-specific verification
- Verification of distribution artifacts
