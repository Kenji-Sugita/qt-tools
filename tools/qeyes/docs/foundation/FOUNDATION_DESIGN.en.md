---
genpdf:
  format: book
  font_size: 8pt
  title: "Project Foundation Design"
  date: 2026-04-16
---

# Project Foundation Design

## Purpose

Define the working rules, documentation structure, resource management practices, and versioning needed to develop, maintain, and release `qeyes` on an ongoing basis.

## Scope

- Implementation guidelines
- Documentation guidelines
- Resource guidelines
- README guidelines
- Basic release procedures
- Template preparation

## Out of Scope

- Detailed specifications for individual features
- Detailed UI design
- Algorithm optimization strategies
- Platform-specific implementation details

## Completion Criteria

The project foundation is ready when all of the following conditions are met.

- `AGENTS.md` exists
- The application implementation guidelines are defined
- The resource management guidelines are defined
- The documentation management guidelines are defined
- The root `README.md` exists
- `docs/README.md` exists
- `docs/history/RELEASE_HISTORY.md` exists
- `docs/guides/USER_GUIDE-template.md` exists
- `docs/releases/ReleaseNote-template.md` exists

## Design Principles

- Keep the rules in `AGENTS.md`
- Use the root `README.md` as the entry point for users
- Limit `docs/README.md` to guidance about the `docs/` directory
- Keep versioned guides in `docs/guides/` and versioned release notes in `docs/releases/`
- Keep the change history in `docs/history/RELEASE_HISTORY.md`
- Use Git tags to track the complete state of past versions

## Future Extensions

If new documentation categories such as the following are added, treat them as extensions of this foundation design.

- `docs/architecture/`
- `docs/design/`
- `docs/testing/`

When adding them, update both `docs/README.md` and `AGENTS.md`.
