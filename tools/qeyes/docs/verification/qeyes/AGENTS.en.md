---
genpdf:
  format: book
  title: "Agent instructions — verification"
  date: 2026-04-16
---

# AGENTS

## Role

When recreating `qeyes` from an empty `qeyes/` directory, this directory's `AGENTS.md` defines the rules for verifying the resulting implementation using `CMakeLists.txt`, `main.cpp`, `qeyes.rc`, `assets/`, and `AGENTS.md` as inputs.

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

## Rules

- Verify that the build configuration can be generated from `CMakeLists.txt` and that the build succeeds.
- Verify that the key behaviors implemented in `main.cpp` follow the implementation guidelines in `AGENTS.md`.
- Check for broken references in `qeyes.rc` and `assets/`.
- After starting the application, prioritize checking basic operations, rendering, and saving settings.
- Refer to `BUILD_RESULT_TEMPLATE.md`, `VERIFICATION_RESULT_TEMPLATE.md`, and `ISSUES_TEMPLATE.md` as needed.
- Record the build verification results in `BUILD_RESULT.md`.
- Record the runtime verification results in `VERIFICATION_RESULT.md`.
- If you find any discrepancies, record what failed and what needs to be fixed in `ISSUES.md`.
- Interpret paths relative to the root of the `qeyes/` directory.
