---
genpdf:
  format: book
  title: "Generation instructions — verification"
  date: 2026-04-16
---

# Generation Instructions

These instructions assume you have created an empty `qeyes/` directory and placed `CMakeLists.txt`, `main.cpp`, `qeyes.rc`, `assets/`, `AGENTS.md`, `BUILD_RESULT_TEMPLATE.md`, `VERIFICATION_RESULT_TEMPLATE.md`, and `ISSUES_TEMPLATE.md` at its root.

Use the following prompt for initial generation.

```text
Generate BUILD_RESULT.md, VERIFICATION_RESULT.md, and ISSUES.md based on
CMakeLists.txt, main.cpp, qeyes.rc, assets/, and AGENTS.md.
Refer to BUILD_RESULT_TEMPLATE.md, VERIFICATION_RESULT_TEMPLATE.md, and ISSUES_TEMPLATE.md as needed.
```

Use the following prompt for updates.

```text
Update BUILD_RESULT.md, VERIFICATION_RESULT.md, and ISSUES.md to match
CMakeLists.txt, main.cpp, qeyes.rc, assets/, and AGENTS.md.
Refer to BUILD_RESULT_TEMPLATE.md, VERIFICATION_RESULT_TEMPLATE.md, and ISSUES_TEMPLATE.md as needed.
```
