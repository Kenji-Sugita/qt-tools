---
genpdf:
  format: book
  title: "Generation instructions — implementation"
  date: 2026-04-16
---

# Generation Instructions

These instructions assume you have created an empty `qeyes/` directory and placed `PRODUCT_DESIGN.md`, `UI_DESIGN.md`, `RENDERING_DESIGN.md`, `AGENTS.md`, and `IMPLEMENTATION_TEMPLATE.md` at its root.

Use the following prompt for initial generation.

```text
Generate CMakeLists.txt, main.cpp, qeyes.rc, and assets/ according to
PRODUCT_DESIGN.md, UI_DESIGN.md, RENDERING_DESIGN.md, and AGENTS.md.
Refer to IMPLEMENTATION_TEMPLATE.md as needed.
```

Use the following prompt for updates.

```text
Update CMakeLists.txt, main.cpp, qeyes.rc, and assets/ to match
PRODUCT_DESIGN.md, UI_DESIGN.md, RENDERING_DESIGN.md, and AGENTS.md.
Refer to IMPLEMENTATION_TEMPLATE.md as needed.
```
