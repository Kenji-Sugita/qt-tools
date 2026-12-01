---
genpdf:
  format: book
  title: Code Generation with Pre-Specification Notes and a Three-Specification Set
  subtitle: How to move from specifications people can readily review to implementation in large-scale systems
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

This guide explains how to generate code using pre-specification notes and a three-specification set.

The three-specification set is an established way to organize specifications for systems with a UI. It separates the specification into a use case (UC) specification for user goals, a UI specification for screens and interactions, and a business layer specification for core processing that is independent of the UI. This makes it easier to trace how the implementation corresponds to the specifications.

“Pre-specification note” is a term coined for this guide. Readers are not expected to know it already. A pre-specification note is a lightweight document that organizes the purpose, users, relevant data, key operations, rules, out-of-scope items, and open issues before they are elaborated into a three-specification set.

<aside class="callout callout-note">
<strong>About the Terminology</strong>
<p>The three-specification set fits readily with established development practices. “Pre-specification note” is a new name introduced for the purposes of this guide. The guide therefore defines the term before using it.</p>
</aside>

## Intended Audience

- People who want to use AI to generate code from specifications
- People who review generated code
- People who integrate generated code into existing systems
- People who want to manage traceability between specifications and code in large-scale systems

## Scope

This guide covers how to create a three-specification set from a pre-specification note and use the resulting set as the governing specification for code generation.

Requirements definition itself, reverse-generating a three-specification set from existing code, and migration to another language are covered in separate guides.

<div class="page-break"></div>

# 2. How Pre-Specification Notes Relate to the Three-Specification Set

A pre-specification note is a lightweight source of truth that precedes the three-specification set.

The three-specification set is organized for implementation, review, and testing. In a large-scale system, however, the set can grow too long for people to review in full from the outset. Start by creating a pre-specification note so people can check the purpose and open issues, then use AI to expand it into the three-specification set.

```mermaid
flowchart TD
  Request[Requirements and notes] --> SourceMemo[Pre-specification note]
  SourceMemo --> Review[Lightweight human review]
  Review --> UseCase[UC specification]
  Review --> UISpec[UI specification]
  Review --> Business[Business layer specification]
  UseCase --> Prompt[Implementation prompt]
  UISpec --> Prompt
  Business --> Prompt
  Prompt --> Code[Code generation]
  Code --> Back[Feed changes back into the specifications]
  Back --> SourceMemo
```

## Roles of the Documents

| Document | Primary role | What reviewers check |
| --- | --- | --- |
| Pre-specification note | Serves as the lightweight source of truth before expansion into the three-specification set | Whether the purpose, scope, open issues, and out-of-scope items are appropriate |
| UC specification | Describes user goals and usage scenarios | Whether the goals, success conditions, and exception conditions are correct |
| UI specification | Describes screens, inputs, displayed information, and interactions | Whether the screen interactions and displayed information suit the users |
| Business layer specification | Describes processing that is independent of the UI | Whether validation, calculations, persistence, and state changes are correct |
| Implementation prompt | Connects the specifications to code generation | Whether the generation scope, technologies, and constraints are clear |

Do not add requirements directly to the code if they are absent from the three-specification set. If you discover a gap in the specifications or a mismatch with the intended behavior during implementation, update the pre-specification note first, then carry the change through to the three-specification set and the implementation prompt.

<div class="page-break"></div>

# 3. Using Pre-Specification Notes at Different Scales

Use a single pre-specification note by default.

In practice, people can adequately review a single pre-specification note for an app with one or two screens. Maintaining more files carries a cost of its own, so there is no need to split the note for a small app.

Experience suggests that a pre-specification note is about 17% as long as the three-specification set. That makes it a manageable starting point for human review. Even if the three-specification set runs to the equivalent of 100 pages, the pre-specification note may fit into about 17 pages.

If the pre-specification note grows too large, split it instead of keeping one enormous document. Organize the notes by whole system, business domain, feature group, and individual screen or use case.

<aside class="callout callout-important">
<strong>Default Approach for Large-Scale Systems</strong>
<p>A single pre-specification note is usually sufficient. When it becomes difficult to navigate, split it instead of making it longer. People review the smaller, lightweight documents, and AI expands them into the detailed three-specification set.</p>
</aside>

## Choosing Between a Single Note and a Five-Part Note

| Approach | When it is suitable | How to decide |
| --- | --- | --- |
| Single pre-specification note | Small apps and medium-sized apps that are still easy to grasp as a whole | There are one or two screens, few use cases, and one person can review the entire app |
| Five-part pre-specification note | The pre-specification note is already large or is expected to become large | There are many input fields, business rules, UI details, representative examples, or exception conditions |

If a single note is sufficient, keep using it. The purpose of splitting a note is to keep it manageable for review.

## How to Split the Notes

```text
system/source_memo.md
  ↓
customer_management/source_memo.md
order_management/source_memo.md
billing/source_memo.md
  ↓
customer_search/source_memo.md
customer_edit/source_memo.md
customer_import/source_memo.md
```

| Level | What to document | What to produce in the specification set |
| --- | --- | --- |
| Whole system | Purpose, user types, major business domains, and external systems | An overall index and shared policies |
| Business domain | Business objectives, core data, shared rules, and out-of-scope items | A group of specifications for the domain |
| Feature group | Key operations, states, inputs and outputs, and open issues | A group of screens or use cases |
| Screen or use case | Inputs, displayed information, interactions, validation, and exceptions | A concrete three-specification set |

Document shared rules separately from rules specific to individual features. Permissions, dates, monetary amounts, allowed input characters, audit logs, and error presentation are easier to maintain as shared rules than as rules repeated for every screen.

## Using a Five-Part Pre-Specification Note

When the pre-specification note becomes large, or when you know from the outset that it will be large, use a five-part pre-specification note instead of a single `source_memo.md`.

The five-part pre-specification note serves as the source of truth and organizes the note by the following topics.

| File | Role |
| --- | --- |
| `index.md` | Overall structure, reading guide, generation guidelines, and where to find open issues |
| `shared.md` | Shared terminology, shared data, common errors, and shared display guidelines |
| `01_purpose_scope.md` | Purpose, users, app type, scope, and out-of-scope items |
| `02_input.md` | Input fields, input rules, initial values, and input errors |
| `03_business_logic.md` | Business rules, calculations, state changes, and exception conditions |
| `04_ui_operation.md` | Screens, displayed information, interactions, UI copy, and design guidelines |
| `05_test_examples.md` | Representative examples, expected results, boundary values, and what to test |

In this case, treat the notes under `five_source_memos/` as the source of truth without consolidating them back into a single `source_memo.md`. You can generate the three-specification set directly from the five-part pre-specification note.

```mermaid
flowchart TD
  Five[Five-part pre-specification note] --> UC[UC specification]
  Five --> UI[UI specification]
  Five --> BL[Business layer specification]
  UC --> Prompt[Implementation prompt]
  UI --> Prompt
  BL --> Prompt
  Prompt --> Code[Code generation]
```

When generating the three-specification set directly from the five-part pre-specification note, make clear where each part's content belongs.

| File in the five-part note | Where the content primarily goes |
| --- | --- |
| `index.md` | Overview of the three-specification set, source references, and open issues |
| `shared.md` | Data covered by the UC specification, shared UI elements in the UI specification, and terminology and common errors in the business layer specification |
| `01_purpose_scope.md` | UC goals, actors, scope, and out-of-scope items |
| `02_input.md` | UI input fields and business layer input and validation rules |
| `03_business_logic.md` | UC business rules and business layer processing rules and state changes |
| `04_ui_operation.md` | UI specification, UC basic flow, and the boundary between the UI and the business layer |
| `05_test_examples.md` | What to verify for the UC, plus representative examples, expected results, and what to test for the business layer |

<aside class="callout callout-important">
<strong>Direct Generation Verification Results</strong>
<p>A small verification exercise successfully generated the three-specification set directly from the five-part pre-specification note without going through a single source_memo.md. Success depends on creating a table that maps the five-part note to the three-specification set and checking for omissions, duplication, changes in meaning, and open issues that were dropped.</p>
</aside>

The verification example is located here.

```text
docs/three-key-code-generation/verification/five-source-to-specs/
```

<div class="page-break"></div>

# 4. Roles of the Three-Specification Set

The three-specification set breaks down a specification into documents that make it easier to implement.

## UC Specification

The UC specification describes user goals, usage scenarios, success conditions, alternative conditions, and exception conditions. During code generation, it explains why the screens or processing logic are needed.

## UI Specification

The UI specification describes screens, input fields, displayed information, interactions, and error displays. It provides the basis for generating screen components, events, and display states.

## Business Layer Specification

The business layer specification describes validation, calculations, persistence, updates, deletions, and state changes that are independent of the UI. It provides the basis for generating services, models, input validation, repositories, and similar components.

## Mapping Between the Specifications

| UC ID | UC | UI | Business layer |
| --- | --- | --- | --- |
| UC-001 | Search for customers | Customer search screen, Search button | Validate search criteria, search for customers |
| UC-002 | Update customer information | Customer edit screen, Save button | Validate input, determine whether the update is allowed, save |
| UC-003 | Export the customer list | List screen, Export CSV button | Select records for export, convert to CSV |

The three specifications are separate documents, so link them with a mapping table for implementation.

<div class="page-break"></div>

# 5. Checks Before Code Generation

Before generating code, check that the pre-specification note and the three-specification set are ready to use.

| Item | What to check | What to do if anything is missing |
| --- | --- | --- |
| Pre-specification note | Has it been reviewed, and have open issues been documented? | Do not proceed to the three-specification set |
| Three-specification set | Are the UC, UI, and business layer specifications all present? | Create the missing documents |
| Open issues | Are there any unresolved issues that affect implementation? | Review them before generating code |
| Out-of-scope items | Are features that should be left out explicitly identified? | Explicitly exclude anything AI might otherwise fill in |
| Implementation approach | Have the language, framework, persistence approach, and testing approach been decided? | The implementation prompt cannot be created yet |
| Generation scope | Will generation cover the entire system, a screen, a use case, or a processing operation? | Define the scope again |

<aside class="callout callout-warning">
<strong>When to Hold Off on Code Generation</strong>
<p>Do not proceed to code generation while decisions that affect implementation remain open, such as the persistence approach, input rules, state changes, or data model. If you generate code based on provisional decisions, record them in the specifications as provisional.</p>
</aside>

<div class="page-break"></div>

# 6. Choosing an Implementation Approach

The three-specification set describes what to build. The implementation approach describes how to build it.

Choose the implementation approach after creating the three-specification set. Avoid introducing framework-specific implementation details into the specifications too early.

| Item | Examples | What to keep in mind |
| --- | --- | --- |
| Language and framework | C++/Qt, Python, Web, CLI | Do not change the specifications to suit the technology |
| UI approach | Desktop, Web, CLI, API only | Decide how to represent the UI specification |
| Persistence approach | No persistence, JSON, SQLite, database, API | Decide on the approach before generating code |
| Testing approach | Unit tests, integration tests, UI checks, manual checks | Make the business layer easy to unit test |
| Build approach | CMake, npm, pytest, Makefile | Make it possible to verify the code immediately after generation |
| Features to leave out | No database, no QMainWindow, no settings persistence | Keep convenience features that fall outside the specifications from being added |

For example, even in a Qt implementation, not every screen needs a `QMainWindow`. Use it only when the screen needs the structure it provides, with menus, toolbars, a status bar, and a central widget.

<div class="page-break"></div>

# 7. Creating an Implementation Prompt

The implementation prompt connects the pre-specification note, the three-specification set, and the implementation approach to code generation.

The implementation prompt goes beyond a simple request. It governs generation by identifying the specifications AI must follow, the scope it may generate, the technologies it must use, and the features it must leave out.

## What to Include in the Implementation Prompt

| Item | Content |
| --- | --- |
| Pre-specification note to reference | Which `source_memo.md` to treat as the source of truth |
| Three-specification set to reference | Where to find the UC, UI, and business layer specifications |
| Implementation requirements | Language, framework, directory structure, and generation scope |
| UI requirements | Screens, inputs, displayed information, interactions, and error displays |
| Business processing requirements | Validation, calculations, state changes, persistence, and error types |
| Storage and persistence requirements | Persistence approach, existing APIs, and how to handle repositories |
| Testing requirements | What to test, testing approach, and representative examples |
| Prohibited changes | Adding features absent from the specifications, excessive abstraction, and implementing out-of-scope features |

## Short Prompt Example

```text
Treat the following pre-specification notes and three-specification set as the governing specifications, and implement only UC-001, Search for Customers.

- Pre-specification notes: customer_search/source_memo.md
- Use case specification: customer_search/01_usecase_spec.md
- UI specification: customer_search/02_ui_spec.md
- Business layer specification: customer_search/03_business_spec.md

Implementation approach:
- Use C++/Qt.
- Use QWidget.
- Separate business logic into a service class.
- Do not implement persistence in this iteration.

Do not add any search criteria, editing, deletion, or settings persistence beyond what the specifications describe.
```

<div class="page-break"></div>

# 8. Units of Code Generation

Decide on the unit of generation before generating code.

For large systems, dividing the work into units such as screens, use cases, or business operations makes the code easier to review than generating the whole system at once.

| Unit of generation | When to use it | Primary specifications |
| --- | --- | --- |
| Screen | You want to review how a screen is laid out and how it feels to use | UI specification |
| Use case | You want to implement the full sequence of actions that serves a user goal | Use case specification, UI specification, business layer specification |
| Business operation | You want to establish validation, calculations, or persistence first | Business layer specification |
| Test | You want to expand coverage of the specification in an existing implementation | Representative examples, expected results, test considerations |

A request that leaves the unit of generation undefined is risky. The AI may try to cover too much at once, introducing out-of-scope features and code structures that are difficult to review.

<div class="page-break"></div>

# 9. Start by Generating Small, Working Units

Avoid trying to generate the finished system in a single pass. First generate a small piece of working code, then expand it in stages, checking each change as you go.

```mermaid
flowchart LR
  A[Generate a minimal implementation] --> B[Build]
  B --> C[Run]
  C --> D[Test]
  D --> E[Check for differences from the specifications]
  E --> F[Add the next small unit]
  F --> B
```

## Workflow

1. Generate a minimal implementation that works.
2. Start with a single screen, use case, or business operation.
3. Build, run, and test the code as soon as it is generated.
4. Expand the scope while keeping the code working.
5. If something fails, revisit the specification, implementation prompt, and unit of generation for the last step.
6. Check for differences from the specifications at each stage.

<aside class="callout callout-important">
<strong>What to Revisit</strong>
<p>When something fails, avoid making ad hoc fixes to the code alone. Check whether the specification was ambiguous, the implementation prompt was too broad, or the unit of generation was too large.</p>
</aside>

<div class="page-break"></div>

# 10. Integrating Generated Code by Hand

For large systems, it is more practical to generate code as components and have people integrate them into the existing codebase or overall design than to have AI create the entire system.

Chapter 9 describes a development process that builds up the system in small, working units. This chapter describes how to use generated code as a component to integrate into a larger system.

## Components to Generate

| Component | Examples | What to check during review |
| --- | --- | --- |
| UI component | One screen, one dialog, or an input form | Does it fit the existing screen structure? |
| Use case component | One usage scenario | Does it connect the UI and business operations correctly? |
| Business component | Validation, calculation, search, or persistence | Are the business rules and tests correct? |
| Test component | Unit tests or tests for representative examples | Do the tests verify the expected results in the specifications? |

Define the responsibilities and boundaries of generated code clearly. For example, UI components handle display and input collection, services handle business operations, and repositories handle storage and retrieval.

Record changes made during integration in the specifications as well as in the code. If you change input fields to match an existing API, change the persistence method, or standardize error messages, carry those changes back to the pre-specification notes, the three-specification set, and the implementation prompt.

<div class="page-break"></div>

# 11. Generating UI Code

Generate UI code from the UI specification.

UI code lays out screen components, implements the user-facing inputs, displays, actions, and error messages as specified, and provides an entry point into the business layer.

## What to Consider When Generating UI Code

| Aspect | Details |
| --- | --- |
| Screen inventory | Which screens, dialogs, and tabs to create |
| Input fields | Labels, initial values, required fields, and allowed input ranges |
| Display elements | Lists, details, empty states, and states with no selection |
| Actions | Buttons, menus, shortcuts, and selection changes |
| Error display | Input errors, operation failures, and save failures |
| Boundary | Keep business rules in the UI to a minimum |

The UI receives input, forwards actions, and displays results. Put the core logic for input validation and state changes in the business layer.

## Example of Separating Responsibilities in Qt

```c++
class CustomerSearchWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CustomerSearchWidget(QWidget* parent = nullptr);

private slots:
    void onSearchClicked();

private:
    SearchCondition currentCondition() const;
    void showResults(const QList<Customer>& customers);
    void showError(const QString& message);

    CustomerSearchService* service;
};
```

In this example, the screen collects input, handles user actions, and displays results. It delegates search criteria validation and the customer search itself to `CustomerSearchService`.

<div class="page-break"></div>

# 12. Generating the Business Layer

The business layer implements core operations independently of the UI.

It covers data models, input validation, calculations, state changes, persistence, updates, deletion, and error types.

## Separation of Responsibilities

```mermaid
flowchart TD
  UI[UI] --> Service[Service]
  Service --> Validator[Validator]
  Service --> Model[Model]
  Service --> Repository[Repository]
  Repository --> Store[(Database / File / API)]
```

| Element | Role |
| --- | --- |
| Model | Represents the data used in business operations |
| Validator | Detects violations of input rules or business rules |
| Service | Executes the sequence of operations for a use case |
| Repository | Hides the details of accessing data stores and external APIs |
| Error | Represents error types independently of the UI |

Structure the business layer so it is testable. You should be able to test representative examples, boundary values, exceptional conditions, and state transitions without launching the UI.

## Example Validation Rules

| Type | Example |
| --- | --- |
| Required field | Customer name is required |
| Character count | Customer name must be 100 characters or fewer |
| Numeric range | Quantity must be at least 1 |
| Date range | The start date must be on or before the end date |
| State | Approved records cannot be edited |
| Duplicate | A customer ID that already exists cannot be registered |

<div class="page-break"></div>

# 13. Tracking Use Cases in Code

When generating code, treat traceability between the specifications and the code as a deliverable alongside the code itself.

Without a traceability table, it is difficult to determine which code implements each requirement, which requirements remain unimplemented, and whether the generated code goes beyond the specifications.

## Example Traceability Table

| UC ID | Pre-specification notes | Use case | UI action | Business operations | Code location | Test |
| --- | --- | --- | --- | --- | --- | --- |
| UC-001 | customer_search/source_memo.md | Search for customers | Search button | Validate search criteria, search for customers | CustomerSearchWidget / CustomerSearchService | CustomerSearchServiceTest |
| UC-002 | customer_edit/source_memo.md | Update a customer | Save button | Validate input, check whether the update is allowed, save | CustomerEditWidget / CustomerUpdateService | CustomerUpdateServiceTest |

In large systems, the traceability table serves as an index. Use the same ID to trace each use case across the pre-specification notes, the three-specification set, the implementation prompt, the code, and the tests.

<div class="page-break"></div>

# 14. Post-Generation Review

After generation, review code quality and verify that the code matches the specifications.

## Review Checklist

| Aspect | What to check |
| --- | --- |
| Build, run, and test | Is the generated code in a state where it can be verified? |
| Differences from the pre-specification notes | Does the code conflict with the upstream goals, scope exclusions, or open decisions? |
| Differences from the three-specification set | Does the code reflect the use case, UI, and business layer specifications? |
| Out-of-scope additions | Did the AI add convenience features on its own? |
| Unimplemented items | Are any requirements in the specifications missing from the code? |
| Test coverage | Do the tests cover representative examples, boundary values, and exceptional conditions? |
| Provisional decisions to record in the specifications | Are any decisions made during implementation documented only in the code? |

<aside class="callout callout-warning">
<strong>Out-of-Scope Additions</strong>
<p>Check for search criteria, editing or deletion features, settings persistence, authorization checks, and screen transitions that the specifications do not call for. If you decide to adopt an addition formally, update the pre-specification notes first.</p>
</aside>

After the review, classify each item as follows.

| Classification | Action |
| --- | --- |
| Matches the specifications | Record it as implemented in the traceability table |
| Specification gap | Update the pre-specification notes and carry the change into the three-specification set |
| Generation error | Revise the implementation prompt or the unit of generation |
| Out-of-scope addition | Remove it or update the specifications if you decide to adopt it formally |
| Unimplemented | Track it as the next unit of generation |

<div class="page-break"></div>

# Appendix A. Large-Scale System Case Studies Related to Use Cases, UI, and the Business Layer

This appendix introduces external case studies related to the approach described in the main text.

The case studies do not necessarily use the same terminology or structure as the main text. This appendix describes them using general terms appropriate to each case, such as use cases, UI, business layer, business rules, structured specifications, and model-driven development.

## What to Look For in the Case Studies

| Aspect | What to look for |
| --- | --- |
| Use cases | How user goals and business requirements are organized |
| UI | How screens and actions relate to business workflows |
| Business layer | How rules, validation, processing, and data access are separated |
| Reverse generation | How specifications and rules are extracted from existing code |
| Migration | How the extracted specifications support migration to another language or a new architecture |

## Using Use Cases to Define Large-Scale Requirements

One study examined business requirements and use case descriptions in large enterprises. It treats use cases as a way to organize user goals and scenarios in large-scale requirements specifications.

Reference: Adopting Use Case Descriptions for Requirements Specification  
https://arxiv.org/abs/2506.13303

## Connecting Use Cases and UI Design

One approach to specifying requirements for large-scale systems is to break the system down into domains or subsystems. In UI design, the approach considers how use cases interact with input fields and display elements.

Reference: How to Produce High-Quality Requirements Specifications Efficiently  
https://www.mesw.co.jp/business/report/pdf/mss_29_03.pdf

## Separating UI, Business Workflows, and Business Rules

The NTT DOCOMO case study on large-scale customer information management describes how separating business workflows from rules limited the scope of changes when developing new services. It provides a practical example of separating the UI, business workflows, and business rules.

Reference: Large-Scale Customer Information Management / NTT DOCOMO, INC.  
https://www.nau.co.jp/case/01/

## Extracting Business Rules and Requirements Documents from Legacy Code

In its case study for a state government agency, AveriSource reports analyzing at least 4.2 million lines of Model-204 code and documenting 11,000 business rules. The case illustrates how to extract business rules and requirements documents from existing code.

Reference: AveriSource Accelerates Business Rules Extraction and Modernization Project Delivery  
https://www.averisource.com/case-studies/averisource-accelerates-business-rules-extraction-and-modernization-project-delivery

## Using Structured Specifications to Migrate to Another Language

In its case study on modernizing a core legacy system, e-business describes reverse-generating business workflows and structured specifications from existing COBOL source code and using them to lay the groundwork for migrating to Java modules.

Reference: Core Legacy System Modernization  
https://www.e-business.co.jp/case/detail/001/

## Generating Code Through Model-Driven Development and Low-Code Platforms

Industry case studies on model-driven development and low-code platforms describe how requirements and models serve as upstream artifacts that feed into implementation and code generation. They illustrate an approach in which people review specifications or models before proceeding to implementation.

Reference: Model-driven development platform selection: four industry case studies  
https://link.springer.com/article/10.1007/s10270-020-00855-w

## Lessons to Apply to the Method in This Guide

- Divide large systems into business domains or groups of features so you can work on them one part at a time.
- Document user goals, screens, and business rules separately.
- Review information extracted from existing code before treating it as a finalized specification.
- Use a traceability table to connect specifications, code, and tests.
- When migrating to another language or a new architecture, using specifications as an intermediate step makes decisions easier than converting the code directly.
