---
genpdf:
  format: book
  title: "Selected AI Tools and Integrations"
  date: 2026-04-22
---

# Selected AI Tools and Integrations

These consulting findings group the use of AI in Qt development into Qt-focused development assistance, general-purpose implementation assistance, GUI test maintenance assistance, and IDE integration.
The primary AI tools selected are `Qt AI Assistant`, `GitHub Copilot plugin for Qt Creator`, and `Squish AI Assistant`, with `Qt Creator MCP server` as a supplementary integration.

## Primary AI Tools

### Qt AI Assistant

Rationale for selection:

- As an official development assistant focused on Qt and QML, it can be expected to offer suggestions relevant to Qt development.
- It makes it easy to work with code suggestions, reviews, test assistance, and generated explanations in a single workflow.
- It has a clear role in helping developers address Qt-specific API, design, and implementation questions.
- Its status as an official tool makes it easy to recommend when explaining AI-assisted Qt development to customers.

Expected role:

- Suggest code during implementation.
- Assist with reviews focused on Qt and QML.
- Help generate unit tests and supporting code as needed.
- Help explain code and designs.

### GitHub Copilot plugin for Qt Creator

Rationale for selection:

- It assists with everyday code completion and boilerplate entry in Qt Creator.
- Although it is a general-purpose tool, it can directly speed up implementation.
- Its general-purpose code completion complements Qt AI Assistant.
- Many developers already have experience with it, making it easy to convey how it would fit into their workflow.

Expected role:

- Complete boilerplate and supporting code.
- Reduce repetitive typing during implementation.
- Help write test code and small helper routines.

### Squish AI Assistant

Rationale for selection:

- It can reduce the effort involved in maintaining GUI tests, analyzing failures, and interpreting logs.
- Where `Squish for Qt` is already part of the workflow, it can help improve test code and make maintenance more efficient.
- It can help reduce the reliance on individual team members that often develops in GUI test operations.
- Its role is to improve productivity in day-to-day test operations, while test automation itself is a separate function.

Expected role:

- Help improve Squish scripts.
- Help explain the causes of test failures.
- Summarize runner and server logs.
- Assist with GUI test maintenance.

## Supplementary Integration

### Qt Creator MCP server

Rationale for selection:

- It provides an integration that lets AI work with Qt Creator to `build`, `run`, `debug`, and inspect `Issues`.
- It can shorten local iteration cycles during implementation and verification.
- It lets AI assistance draw on context from Qt Creator.
- As its capabilities expand, it may become a more important integration point for Qt development assistance.

Expected role:

- Assist with builds and debugging during implementation.
- Help reproduce and isolate issues during verification.
- Use information from `Issues` to support iterative fixes.

Points to note:

- Treat `Qt Creator MCP server` as a supplementary integration. AI capabilities come from the tools that connect to it.
- It is still new and currently focuses on basic functionality, so keep its use limited to supplementary tasks.
- Restrict its use to local Qt Creator context and keep it out of central CI and remote execution workflows.

## Roles at a Glance

- `Qt AI Assistant`
  - Official AI assistance focused on Qt development
- `GitHub Copilot plugin for Qt Creator`
  - General-purpose code completion during implementation in Qt Creator
- `Squish AI Assistant`
  - AI assistance for GUI test maintenance and failure analysis
- `Qt Creator MCP server`
  - Supplementary integration between AI and Qt Creator

## Adoption Strategy

In this configuration, use `Qt AI Assistant` for Qt-focused assistance, `GitHub Copilot plugin for Qt Creator` for everyday code completion, and `Squish AI Assistant` to support GUI test operations.
Use `Qt Creator MCP server` in a supporting role to connect AI with the IDE and assist with the implementation and verification cycle.
