---
genpdf:
  format: book
  title: Migration with a Reverse-Generated Three-Specification Set
  subtitle: A Practical Guide to Migrating GUI Applications Safely Through Specifications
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

# 1. Purpose of This Guide

This guide explains how to migrate existing GUI code through specifications when the application's specifications are no longer clear.

It focuses on Qt major version upgrades and migrations from Motif or MFC to Qt. In place of direct conversion, the approach extracts the current specifications as needed, records them in pre-specification notes and a set of three specifications, and then redesigns the application for the target framework.

The three-specification set is an established way to organize specifications for systems with a UI. The use case (UC), UI, and business layer specifications cover user goals, screens and actions, and UI-independent processing, respectively.

Pre-specification notes are a new term introduced in this guide. During migration, first organize findings from the existing code in these notes so that people can review and decide what to adopt before anything goes into the three-specification set.

<aside class="callout callout-important">
<strong>This Guide&#x27;s Approach</strong>
<p>Migration involves more than replacing code. Clarify specifications, responsibilities, state, and data access before migrating to avoid carrying the old structure into the new framework.</p>
</aside>

## Scope

- Extract current specifications from existing GUI code.
- Use pre-specification notes and the three-specification set to make migration decisions.
- Redesign the UI, event handling, and business layer for the target framework.
- Cover typical areas to examine in Qt, Motif, and MFC.

Out of scope

- An exhaustive list of API differences.
- An introduction to each framework.
- Building a fully automated conversion tool.

<div class="page-break"></div>

# 2. Migration Overview

During migration, read the existing code, extract the current specifications, decide what to adopt as part of the specification, and redesign the application for the target framework.

```mermaid
flowchart TD
  Old[Legacy code] --> Extract[Extract current specifications]
  Extract --> Memo[Pre-specification notes]
  Memo --> Review[Decide what to adopt]
  Review --> Specs[Three-specification set]
  Specs --> Design[Design for the target framework]
  Design --> Code[Generate target code]
  Code --> Check[Post-migration review]
  Check --> Memo
```

## Deliverables

| Stage | Deliverables |
| --- | --- |
| Extract current specifications | List of screens, list of events, callees, supporting code references |
| Organize findings | Pre-specification notes, organized into five parts if needed |
| Write specifications | UC specification, UI specification, business layer specification |
| Design for migration | Target UI structure, separation of responsibilities, data access approach |
| Implement | Target code, tests, build configuration |
| Review | Mapping to legacy code, specification differences, record of changes made during migration |

<div class="page-break"></div>

# 3. When Migration Needs Reverse Generation

The amount of reverse generation needed varies by migration. Assess each case individually.

| Migration | Need for reverse generation | Rationale |
| --- | --- | --- |
| Qt major version upgrade | Low to moderate | The underlying design is shared, and existing specifications and tests may be reusable |
| Motif to Qt | High | The callback-centric design makes it easy to mix UI and business processing |
| MFC to Qt | High | Specifications are spread across message maps, DDX/DDV, and Document/View |

## When Reverse Generation Is Needed

- There are no specifications.
- The UI and business processing are tightly coupled.
- There are no tests.
- Nobody can explain how the screens behave.
- The design will be reworked during the migration.
- Decisions are needed about which bugs to leave behind.

## When Reverse Generation Can Be Skipped

- Existing specifications are available and can be checked against the current code.
- There are enough tests to verify the application after migration.
- The UI, business layer, and data access are separate.
- Changes are limited to API differences or updates to the build system.

Adjust the granularity of the three-specification set to suit the migration. For a Qt major version upgrade, covering only the screens with issues may be enough. For a migration from Motif or MFC to Qt, start with representative screens and then apply the approach to the rest.

<div class="page-break"></div>

# 4. Problems with Direct Conversion

Moving legacy GUI code directly to a new framework tends to carry over the old structure.

| Problem | Description |
| --- | --- |
| Carrying over the old structure | Oversized callback or message handler functions survive intact |
| Mixing UI and business processing | Reading and validating input, saving data, and updating the display all happen in one place |
| Missing hidden specifications | Settings, resources, state, and exception handling get left behind |
| Migrating bugs as specifications | Edge cases that happen to work and existing defects become entrenched |
| Failing to use the target framework idiomatically | The migration misses out on Qt layouts, model/view, and signals and slots |

Direct conversion can make it easier to get working code in the short term. It can also leave you with a hard-to-maintain Qt version of the old design. A migration through specifications documents current behavior and distinguishes the specifications to carry forward from those to change.

<div class="page-break"></div>

# 5. Extracting Current Specifications from the Source Code

Treat the behavior extracted from the migration source code as candidates for the current specification. The final specification comes later.

## What to Extract

| Area | Details |
| --- | --- |
| Screen structure | Screens, dialogs, menus, tabs, forms |
| Input fields | Input controls, choices, initial values, input restrictions |
| Display items | Labels, lists, results, status indicators |
| Actions | Buttons, menus, shortcuts |
| Events | Callbacks, message handlers, signals and slots |
| Layout | Fixed coordinates, form placement, layout constraints |
| Business processing | Input validation, calculations, saving, state changes |
| State | Global state, screen state, data state |
| External I/O | Databases, APIs, files, settings |

Qt, Motif, and MFC differ in where to look. The API names vary, but the approach is the same. Trace the screens, inputs, actions, callees, and state.

<div class="page-break"></div>

# 6. Organizing Findings in Pre-Specification Notes

Organize candidate specifications extracted from the current code in pre-specification notes. For large migrations, use the five-part version of the notes.

| Category | What to Record |
| --- | --- |
| Behavior identifiable in the current implementation | Facts established by the code |
| Candidates for adoption as specifications | Behavior that may carry over to the target |
| Candidates for change during migration | Behavior that may be redesigned in the target |
| Potential bugs and items to verify | Behavior whose suitability for adoption is uncertain |
| Open issues | Items that require a business decision, a migration policy decision, or a decision on adoption |
| Supporting code references | Files, classes, functions, line numbers, resources |

<aside class="callout callout-warning">
<strong>Treat Code as Evidence</strong>
<p>The source code provides evidence. The authoritative reference is the pre-specification notes and three-specification set that reflect what people have decided to adopt.</p>
</aside>

<div class="page-break"></div>

# 7. Creating the Three-Specification Set

Use the reviewed pre-specification notes to create the three-specification set.

| Part | What to Include |
| --- | --- |
| UC specification | Users, goals, basic flows, alternative flows, exception flows, success criteria |
| UI specification | Screens, inputs, displays, actions, error displays, empty states, screen transitions |
| Business layer specification | Terminology, data models, input validation, calculations, saving, state changes, error types |

Create a mapping table as well.

| UC ID | Legacy Screen | Legacy Action | Current Processing | Target UI | Target Processing | Decision |
| --- | --- | --- | --- | --- | --- | --- |
| UC-001 | Customer search screen | Search | `searchCustomerCallback` | `CustomerSearchWidget` | `CustomerSearchService` | Adopt |

Include only specifications that people have approved for adoption. Potential bugs and assumptions require an explicit decision before inclusion.

<div class="page-break"></div>

# 8. Deciding What to Adopt as a Specification

During migration, some current behavior may change or be dropped.

| Category | Definition |
| --- | --- |
| Current behavior | What the current code actually does |
| Intended specification | A specification that should be preserved for business reasons |
| Potential bug | Behavior that may be fixed during migration |
| Specification to change during migration | A specification that will intentionally change in the target |
| Specification to leave out of the migration | A specification to retire, exclude from scope, or defer |

Record adoption decisions. In particular, document the reason for retaining behavior that the current code exhibits but that appears to be a bug.

<div class="page-break"></div>

# 9. Redesigning for the Target Framework

Use the three-specification set to redesign the application for the target framework.

## Redesign Considerations

| Area | Approach |
| --- | --- |
| UI structure | Adopt the target framework's standard structure |
| Event handling | Keep UI handlers thin and move the core processing into services |
| Business logic | Separate input validation, calculations, and state changes from the UI |
| Data access | Move it into repositories or API clients |
| State management | Reorganize global and static state |
| Testing | Make the business layer unit-testable |

When Qt is the target, use `QWidget`, `QDialog`, `QLayout`, signals and slots, model/view, and a service layer to separate responsibilities.

<div class="page-break"></div>

# 10. Generating Target Code

Use the three-specification set and the target design as the governing specifications for target code generation.

| What to Generate | Details |
| --- | --- |
| UI code | Screens, inputs, displays, actions, error displays |
| Controllers / presenters | Connections between UI actions and business processing |
| Services | Processing flows that implement the use cases |
| Repositories | Database, API, and file access |
| Models | Business data and data for display |
| Input validation | Required fields, ranges, formats, and rules that depend on state |
| Tests | Representative cases, boundary values, exception conditions |
| Build configuration | CMake or another build system |

After generation, check how the new code maps to the legacy code, where it differs from the three-specification set, and whether any changes were made during migration.

<div class="page-break"></div>

# 11. Qt Major Version Upgrades

For a major version upgrade such as Qt 5 to Qt 6, you may be able to skip reverse-generating the three-specification set if the existing code's design, screen structure, separation of responsibilities, and tests are intact.

## When Reverse Generation Can Be Skipped

- Existing specifications are available.
- Tests are available.
- The UI and business layer are separate.
- The migration is limited to API differences, deprecated APIs, module changes, and build system updates.

## When Reverse Generation Is Needed

- There are no specifications.
- There are no tests.
- The screen behavior cannot be explained.
- The UI and business processing are tightly coupled.
- The design will be reworked as part of the upgrade.

For a Qt major version upgrade, you can limit detailed reverse generation to screens with unclear specifications, screens where issues have appeared, and screens whose design will be reworked.

<div class="page-break"></div>

# 12. Example of Migrating from Motif to Qt

For a Motif-to-Qt migration, extracting the current specifications and then redesigning for Qt is safer than direct replacement.

## What to Examine in Motif

| Area | What to Look for in Motif | Qt Candidates |
| --- | --- | --- |
| Screens | Widget hierarchy, `XmForm`, `XmRowColumn` | `QWidget`, `QDialog`, `QLayout` |
| Actions | `XmPushButton`, menu widget | `QPushButton`, `QAction` |
| Events | `XtAddCallback()` | Signals and slots |
| Input | `XmTextField`, `XmToggleButton` | `QLineEdit`, `QCheckBox`, `QRadioButton` |
| Lists | `XmList` | `QListView`, `QTableView` |
| Drawing | `XmDrawingArea` | `QWidget::paintEvent()` |

A Motif callback may read and validate input, run business logic, display errors, and update the screen. Moving it directly into a Qt slot carries over the old structure. Identify the responsibilities within the callback and distribute them across the UI, services, and repositories.

Use `QMainWindow` only when you need a structure with menus, toolbars, a status bar, and a central widget.

<div class="page-break"></div>

# 13. Example of Migrating from MFC to Qt

In an MFC-to-Qt migration, the specifications are spread across message maps, DDX/DDV, resource scripts, and Document/View.

## What to Examine in MFC

| Area | What to Look for in MFC | Qt Candidates |
| --- | --- | --- |
| Screens | `CDialog`, `CView`, `.rc` | `QWidget`, `QDialog` |
| Actions | `ON_COMMAND`, `ON_BN_CLICKED` | `QAction`, `QPushButton` |
| Input synchronization | DDX | Reading UI input, updating the display |
| Input validation | DDV | Validators, service-layer input validation |
| State | Document/View | Models, services, repositories |
| Lists | `CListCtrl` | `QTableView`, `QListView` |

Identify candidate use cases from message maps, and extract input fields and candidate validation rules from DDX/DDV. Redesign the state and data operations in Document/View using Qt's model/view architecture and a service layer.

If MFC handlers contain most of the business logic, do not move them unchanged into Qt slots. Separate the UI action entry points from the business logic.

<div class="page-break"></div>

# 14. Items That Are Difficult to Convert Automatically

Identify items that are difficult to convert automatically before starting a GUI migration.

| Item | Why It Is Difficult |
| --- | --- |
| `XmForm` attachment | It uses a different approach to layout than Qt |
| `XmDrawingArea` | It often mixes custom drawing with Xlib operations |
| X resource | It differs from Qt's settings and styling mechanisms |
| Global state / static state | It often fits poorly with Qt's object design |
| Translation / Action | It requires redesign using shortcuts or event filters |
| MFC message map | Its structure differs from Qt's signals and slots |
| DDX/DDV | Input synchronization and input validation need to be separated |
| Document/View | It needs to be broken down into models, services, and repositories |
| Colors, fonts, focus | Appearance and interaction are difficult to match exactly |
| IME, Japanese input | Verification on actual hardware is required |
| Modal / modeless | Behavioral differences are common |

Record items that are difficult to convert automatically as risks in the pre-specification notes before migration.

<div class="page-break"></div>

# 15. Post-Migration Review

During the post-migration review, check that the code works and that it aligns with the specifications, the legacy code, and the changes made during migration.

| Area | What to Check |
| --- | --- |
| Mapping to legacy code | Do the new screens, actions, and processing map to their legacy counterparts? |
| Differences from the three-specification set | Does the implementation reflect the adopted specifications? |
| Changes made during migration | Are intentional specification changes documented? |
| Bugs carried over | Were any potential bugs carried over unchanged? |
| Test coverage | Can you verify representative cases, boundary values, and exception conditions? |
| Updates to the specifications | Are decisions made during implementation reflected in the specifications? |

Record migration decisions beyond the code itself. If a decision is formally adopted, update the pre-specification notes, the three-specification set, and the migration prompts.

<div class="page-break"></div>

# 16. Running a Large-Scale Migration

For a large-scale migration, try the approach on representative screens and finalize the templates before rolling it out more broadly.

## Steps

1. Select representative screens.
2. Extract the current specifications.
3. Create the pre-specification notes and the three-specification set.
4. Create the target design.
5. Generate the target code.
6. Review the results and finalize the templates.
7. Roll out the approach one group of screens at a time.

Track progress and risks in a mapping table.

| Migration Unit | Status | Main Risk | Next Check |
| --- | --- | --- | --- |
| Customer search screen | Specifications extracted | Boundary values for search criteria | Confirm with business stakeholders |
| Customer edit screen | Three-specification set in progress | Permissions when saving | Verify permission requirements |

<div class="page-break"></div>

# 17. Example Migration Prompts

## Prompt for Creating a Target Design

```text
Use the following pre-specification notes and three-specification set as the
governing specifications to draft a design for the target Qt application.

Include the UI structure, event handling, business layer, data access,
test strategy, and specifications to change during migration.
Do not add features that are absent from the specifications.
```

## Prompt for Migrating from Motif to Qt

```text
Use the following Motif code and three-specification set to develop an
implementation approach for Qt.
Do not translate Motif widgets literally. Redesign the application using Qt's
QWidget, QDialog, QLayout, signals and slots, model/view, and a service layer.
Classify the work done inside callbacks as UI, input validation, business
processing, or saving.
```

## Prompt for Migrating from MFC to Qt

```text
Use the following MFC code and three-specification set to develop an
implementation approach for Qt.
Organize the findings from the message map, DDX/DDV, and Document/View into
UI, input validation, business layer, and data access.
Do not move handler logic directly into Qt slots.
```

## Prompt for a Qt Major Version Upgrade

```text
Review the following Qt code for an upgrade to the specified Qt version.
Identify which screens require reverse generation of the three-specification set and which can skip it.
List API differences, deprecated APIs, module changes, build system changes,
and impacts on testing.
```

<div class="page-break"></div>

# Appendix A. Case Studies Related to GUI Migration

This appendix presents examples related to GUI migration and specification extraction from legacy code. The terminology and procedures used in these examples may differ from those in this guide.

## What to Look for in the Case Studies

Consider these questions when reading external case studies.

| Area | What to Look For |
| --- | --- |
| Specification extraction | What do they extract from the legacy code? |
| Redesign | How much of the old structure do they change? |
| Target | Do they adapt the design to the target framework or language? |
| Review | Do people decide what to adopt or verify the results? |

## Reference Case Studies

- E-Business describes a core legacy system modernization project in which it reverse-generated business workflows and structured specifications from existing COBOL source code, laying the groundwork for migration to a modular Java implementation.  
  https://www.e-business.co.jp/case/detail/001/

- An AveriSource case study reports that the company analyzed a large Model-204 codebase and documented its business rules.  
  https://www.averisource.com/case-studies/averisource-accelerates-business-rules-extraction-and-modernization-project-delivery

## Lessons to Apply to This Guide's Approach

- Treat findings extracted from legacy code as candidates for the final specification.
- Separate the UI, events, business rules, and data access.
- Redesign for the target framework and avoid literal conversion.
- Have people decide what to adopt.
- Establish the approach on representative screens before rolling it out more broadly.
