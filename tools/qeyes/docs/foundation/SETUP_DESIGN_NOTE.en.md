---
genpdf:
  format: book
  title: "Design Documents for Generating Setup Materials"
  date: 2026-04-16
---

# Design Documents for Generating Setup Materials

The design documents should focus on how to prepare for building the app, a separate concern from designing the app itself. The work here is to establish a development foundation that supports the ongoing development of `qeyes`.

The recommended approach is to divide the design into the following three layers across separate documents.

## 1. Purpose and Scope Design Document

Suggested filename

- `docs/foundation/FOUNDATION_DESIGN.md`

What to cover

- What the setup covers
- What counts as completing the setup
- What falls outside the scope of this design document

Examples

- Implementation policies
- Documentation policies
- Resource policies
- Release policies
- Templates
- Rules documents
- Out-of-scope items
- Feature design details
- Detailed UI specifications

## 2. Deliverables Design Document

Suggested filename

- `docs/foundation/DELIVERABLES.md`

What to cover

- What the setup creates or puts in place
- The role of each file
- Cross-references

Examples

- `AGENTS.md`
- `README.md`
- `docs/README.md`
- `docs/history/RELEASE_HISTORY.md`
- `docs/guides/USER_GUIDE-<version>.md`
- `docs/releases/ReleaseNote-<version>.md`
- Templates

A deliverables list makes it easier to see when the setup is complete.

## 3. Update Rules Design Document

Suggested filename

- `docs/foundation/MAINTENANCE_RULES.md`

What to cover

- What to update for a new version
- What to update when introducing a new document type
- How to divide responsibilities between the root README and the `docs/` README
- Where to reflect changes to the rules

`AGENTS.md` already covers some of these rules, but a dedicated design document would make them easier to read.

## Recommended Structure

```text
docs/
  foundation/
    FOUNDATION_DESIGN.md
    DELIVERABLES.md
    MAINTENANCE_RULES.md
```

## Minimum Topics to Cover in the Design Documents

- Purpose
- Completion criteria
- Deliverables
- Naming conventions
- Update rules
- Division of responsibilities
- Handling exceptions
- Policy for future extensions

Completion criteria are especially important.

For this project, the criteria could read as follows.

- `AGENTS.md` exists
- Implementation, documentation, and resource policies are defined
- The root `README.md` exists
- `docs/README.md` exists
- Templates exist for versioned user guides and release notes
- The release history file exists

With these criteria, the design documents provide a specification that can be verified.

## Additional Considerations for Day-to-Day Work

- Update decision guide
  - What to update when something is added
- Non-goals
  - What falls outside the scope of this foundation design

An update decision guide might look like this.

- Add a document of an existing type
  - `RELEASE_HISTORY.md`
- Introduce a new document type
  - `docs/README.md`, `AGENTS.md`
- Add a key user-facing document
  - `README.md`
- Change the naming conventions
  - `AGENTS.md`, templates

## Conclusion

Follow these recommendations when creating the design documents.

- Use separate documents to keep each one focused
- Separate the purpose, deliverables, and update rules
- State the completion criteria explicitly
- Include an update decision guide
