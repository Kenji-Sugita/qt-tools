---
genpdf:
  format: book
  title: Guides to the Three-Specification Set
  subtitle: Applying the Three-Specification Set to Large Systems
  author: ""
  version: 0.1
  date: 2026-05-27
  font_size: 11pt
  page_numbers: true
  table:
    header_background: "#e8f1ff"
    header_color: "#1f2937"
    border_color: "#cbd5e1"
    border_width: "1px"
    stripe: true
    stripe_background: "#f8fafc"
    cell_padding: "0.45em 0.65em"
    font_size: "0.95em"
    compact: false
    align: left
    header_align: center
    cell_align: left
---

!toc

<div class="page-break"></div>

# 1. Purpose of This User Guide

This guide helps you choose how to use the three-specification set: the use-case, UI, and business specifications. Choose among the three guides according to the work you want to do.

Each guide includes detailed procedures, decision criteria, examples, and sample prompts. This user guide explains which documents to read and in what order, without repeating those details.

## Intended Audience

- Anyone who wants to generate code from specifications
- Anyone who wants to create specifications from existing code
- Anyone who wants to migrate an existing GUI application to Qt or another framework
- Anyone who wants to know when to use each of the three guides

<div class="page-break"></div>

# 2. Which Document to Read First

Choose the first document based on your goal.

| Goal | Document to Read First |
| --- | --- |
| Decide on a file structure for a large system | `FILE_STRUCTURE_GUIDE` |
| Generate code from specifications | `three-key-code-generation-guide` |
| Create specifications from existing code | `three-key-reverse-generation-guide` |
| Migrate an existing GUI application | `three-key-migration-guide` |
| Migrate from Motif to Qt | `three-key-migration-guide` |
| Migrate from MFC to Qt | `three-key-migration-guide` |
| Upgrade to a new major version of Qt | `three-key-migration-guide` |

When applying the three-specification set to a large system, read `FILE_STRUCTURE_GUIDE` first and decide how to divide the system and organize the files.

If you plan to create specifications from existing code and then migrate the application, read the reverse-generation guide first, followed by the migration guide.

```mermaid
flowchart TD
  Start[Choose your goal]
  Start --> Structure[Decide on a file structure]
  Start --> CodeGen[Generate code from specifications]
  Start --> Reverse[Create specifications from existing code]
  Start --> Migration[Migrate an existing GUI application]
  Structure --> G0[FILE_STRUCTURE_GUIDE]
  CodeGen --> G1[three-key-code-generation-guide]
  Reverse --> G2[three-key-reverse-generation-guide]
  Migration --> G3[three-key-migration-guide]
  G2 --> G3
```

<div class="page-break"></div>

# 3. What the Three Guides Cover

## FILE_STRUCTURE_GUIDE

This guide explains how to organize files when dividing a large system into units and applying the three-specification set to each unit.

### Main Topics

- Why the three methods use different file structures
- How to decide where to divide the system
- File structures for code generation, reverse generation, and migration
- File structure when combining the three methods
- Differences between the working and distribution file structures

## three-key-code-generation-guide

This guide explains how to generate code using pre-specification notes and the three-specification set.

### Main Topics

- How pre-specification notes relate to the three-specification set
- How to choose a pre-specification note format based on project size
- How to generate code starting with small, working units
- How to manually integrate code generated in parts
- Review after code generation

## three-key-reverse-generation-guide

This guide explains how to extract candidate specifications for current behavior from existing code and organize them into pre-specification notes and the three-specification set.

### Main Topics

- The purpose of reverse generation is to extract specifications for current behavior. Reconstructing the original specifications is outside its scope.
- How to separate facts established by the code, inferences, and potential bugs
- How to extract candidate UI specifications, candidate use cases (UCs), and candidate business specifications
- Reverse-generation review
- How to create the three-specification set from pre-specification notes

## three-key-migration-guide

This guide explains how to migrate an existing GUI application using specifications produced through reverse generation or the three-specification set.

### Main Topics

- How much reverse generation a migration requires
- Problems with direct conversion
- Redesign for the target platform
- Upgrading to a new major version of Qt
- Migrating from Motif to Qt
- Migrating from MFC to Qt

<div class="page-break"></div>

# 4. Basic Workflows

## Creating a New Application

```text
Pre-specification note
  ↓
Three-specification set
  ↓
Implementation prompt
  ↓
Code generation
  ↓
Post-generation review
```

For details, see `three-key-code-generation-guide`.

## Creating Specifications from Existing Code

```text
Existing code
  ↓
Extract candidate specifications for current behavior
  ↓
Pre-specification note
  ↓
Reverse-generation review
  ↓
Three-specification set
```

For details, see `three-key-reverse-generation-guide`.

## Migrating Existing Code

```text
Existing code
  ↓
Extract specifications for current behavior
  ↓
Pre-specification note
  ↓
Three-specification set
  ↓
Design for the target platform
  ↓
Generate code for the target platform
  ↓
Post-migration review
```

For details, see `three-key-migration-guide`.

<div class="page-break"></div>

# 5. Choosing a Pre-Specification Note Format

Use a single pre-specification note by default.

In practice, when an application has only one or two screens, a single pre-specification note is enough for a person to review it thoroughly. Additional files come with their own overhead, so there is no need to split the note for a small application.

If the pre-specification note grows large, or if you know from the outset that it will be large, use five-part pre-specification notes.

| Format | When to Use It |
| --- | --- |
| Single pre-specification note | The application has one or two screens and few use cases, and one person can review the whole note |
| Five-part pre-specification notes | There are many input fields, business rules, UI elements, representative examples, and exception conditions |

You can generate the three-specification set directly from five-part pre-specification notes. There is no need to merge them back into a single note.

<div class="page-break"></div>

# 6. The Role of the Three-Specification Set

The three-specification set expands the pre-specification notes into specifications that are easier to use for implementation, review, and testing.

| Document | Role |
| --- | --- |
| Use Case (UC) Specification | Documents user goals, usage scenarios, success conditions, and exception conditions |
| UI Specification | Documents screens, input, display, interactions, and error messages |
| Business Layer Specification | Documents UI-independent validation, calculations, persistence, and state changes |

Do not add requirements directly to the code if they are missing from the three-specification set. If you find a mismatch with the intended behavior or a missing requirement, update the pre-specification notes first, then carry the change through to the three-specification set, the prompts, and the code.

<div class="page-break"></div>

# 7. How to Use the Guides by Goal

| Goal | Document to Read | Additional Guidance |
| --- | --- | --- |
| Generate code from specifications | `three-key-code-generation-guide` | Also review the implementation prompt and the post-generation review process |
| Generate code in small, working units | `three-key-code-generation-guide` | Start with the smallest working setup and expand it in stages |
| Manually integrate code generated in parts | `three-key-code-generation-guide` | Treat the generated code as components |
| Create specifications from code whose specifications are unknown | `three-key-reverse-generation-guide` | Distinguish facts, inferences, and potential bugs |
| Migrate from Motif to Qt | `three-key-migration-guide` | Classify what the callbacks do and redesign that logic for Qt |
| Migrate from MFC to Qt | `three-key-migration-guide` | Examine message maps, DDX/DDV, and Document/View |
| Upgrade to a new major version of Qt | `three-key-migration-guide` | In some cases, you can skip reverse generation |

<div class="page-break"></div>

# 8. Generating PDFs

Each guide is available in Markdown and PDF. Generate the PDFs using `genpdf` in book format.

### Basic Command

```bash
genpdf --format book input.en.md --output output.en.pdf
```

### Example

From the directory containing this English guide, run:

```bash
genpdf --format book \
  three-key-code-generation/three-key-code-generation-guide.en.md \
  --output three-key-code-generation/three-key-code-generation-guide.en.pdf
```

When generating a PDF, use the `genpdf:` front matter at the top of the Markdown file. Each Markdown file specifies its title, subtitle, date, page numbering, table styles, and other settings.

<div class="page-break"></div>

# 9. File List

The original authoring tree calls this directory `docs/`. In the English public edition, the following files are relative to this guide. The original project also uses a per-guide `toc.md` during preparation; the distributed guides contain their own tables of contents.

## General Guides

- [USER_GUIDE.en.md](USER_GUIDE.en.md)
- [USER_GUIDE.en.pdf](USER_GUIDE.en.pdf)
- [FILE_STRUCTURE_GUIDE.en.md](FILE_STRUCTURE_GUIDE.en.md)
- [FILE_STRUCTURE_GUIDE.en.pdf](FILE_STRUCTURE_GUIDE.en.pdf)

## Code Generation

- [three-key-code-generation/three-key-code-generation-guide.en.md](three-key-code-generation/three-key-code-generation-guide.en.md)
- [three-key-code-generation/three-key-code-generation-guide.en.pdf](three-key-code-generation/three-key-code-generation-guide.en.pdf)

## Reverse Generation

- [three-key-reverse-generation/three-key-reverse-generation-guide.en.md](three-key-reverse-generation/three-key-reverse-generation-guide.en.md)
- [three-key-reverse-generation/three-key-reverse-generation-guide.en.pdf](three-key-reverse-generation/three-key-reverse-generation-guide.en.pdf)

## Migration

- [three-key-migration/three-key-migration-guide.en.md](three-key-migration/three-key-migration-guide.en.md)
- [three-key-migration/three-key-migration-guide.en.pdf](three-key-migration/three-key-migration-guide.en.pdf)
