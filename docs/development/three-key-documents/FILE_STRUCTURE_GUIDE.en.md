---
genpdf:
  format: book
  title: File Structure Guide for Large-Scale Systems
  subtitle: Organizing Use-Case, UI, and Business Specifications by Unit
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

This guide explains how to organize the three-specification set—use-case, UI, and business specifications—when working on a large system.

When applying the three-specification set to a large-scale system, break the system down into business domains, applications, screens, features, batch jobs, external integrations, and similar units instead of treating the entire system as a single specification. When working in separate units, it is important to keep track of how the pre-specification notes, five-part pre-specification notes, three-specification sets, prompts, generated outputs, review records, and decision records relate to one another.

This guide shows how to organize files when applying the following three methods in a project.

- Generate code from a three-specification set
- Create a three-specification set from existing code
- Use a three-specification set for migration

The three companion guides explain how to carry out each method. This guide explains where to put the files for those methods within a project and what units to use to manage them.

## Scope of This Guide

This guide covers working artifacts such as specifications, investigation findings, prompts, review records, and migration records. The directory structure of the implementation itself is outside its scope.

Organize the implementation code according to the target language, framework, and constraints of the existing project. Make sure you can trace how the units on the specification side correspond to the implementation.

<div class="page-break"></div>

# 2. Principles for Organizing Files

For a large-scale system, plan to work in separate units and choose a structure that keeps the relationships between files traceable. Getting the structure perfect from the outset is less important.

## Plan to Work in Separate Units

Create each three-specification set for a unit that people can review. A single three-specification set for an entire system, an entire business operation, or a very large application makes review, revision, and regeneration difficult.

Use the following guidelines to choose the basic units.

| Target | Recommended breakdown |
| --- | --- |
| Features with a UI | Screens, groups of screens, or interaction flows |
| Business processing | Business functions or groups of business rules |
| Batch processing | Jobs, input files, or output files |
| External integrations | External systems, data exchanged, or integration operations |
| Migration work | Features to migrate or mappings between the migration source and target |

## Distinguish Specification Units from Implementation Units

A specification unit is a unit that people can understand and review. An implementation unit follows the structure of the program.

The two may coincide, but they do not always do so. For example, a single screen specification may translate into multiple classes. Conversely, several screens may use a single shared class.

On the specification side, prioritize ease of review over implementation convenience.

## Keep Generated Outputs, Review Records, and Decision Records Separate

Putting everything in the same directory makes it difficult to distinguish official specifications, working notes, generated outputs, and decision history.

Keep at least the following types of files separate.

- Pre-specification notes
- Three-specification sets
- Prompts
- Generated outputs
- Review records
- Unverified items
- Decision records

## Start Small and Split as Needed

For one or two screens, a single pre-specification note is often enough. Too many files can make review harder.

Use five-part pre-specification notes if you know from the start that the scope will be large or if a single pre-specification note has become difficult to read.

<div class="page-break"></div>

# 3. Shared Top-Level Structure

In projects that use all three methods, separate the types of work at the top level.

```text
project/
  shared/
  specs/
  reverse/
  migration/
  generated/
  reviews/
  prompts/
```

The directories you need will vary by project. When starting small, create only the ones you need.

## Shared Information in `shared/`

Put information used by all three methods in `shared/`.

```text
shared/
  system_overview.md
  terminology.md
  domain_list.md
  application_list.md
  screen_list.md
  external_systems.md
```

When shared information is duplicated in multiple places, some copies can be missed during updates. Keep terminology, business domains, screen lists, external system lists, and similar information in `shared/` wherever possible.

## What Goes in `specs/`

Put the official specifications you are developing in `specs/`. This is the main working area when generating code from a three-specification set.

```text
specs/
  applications/
  domains/
  batches/
  integrations/
```

## What Goes in `reverse/`

Put investigation findings and candidate specifications for recovering specifications from existing code in `reverse/`.

```text
reverse/
  legacy-system-a/
  legacy-system-b/
```

The three-specification sets here are candidate specifications recovered from code. Promote them to official specifications after review.

## What Goes in `migration/`

Put the migration sources, targets, differences, migration plans, and comparison tests in `migration/`.

```text
migration/
  motif-to-qt/
  mfc-to-qt/
  qt-major-upgrade/
```

## What Goes in `generated/`

Put code and intermediate artifacts produced from prompts in `generated/`. After incorporating them into the official implementation repository, keep as much as you need to trace where they came from.

## What Goes in `reviews/`

Put review records that span multiple units in `reviews/`. Reviews of individual units can go in their respective directories.

## What Goes in `prompts/`

Put shared prompts used in multiple places in `prompts/`. Put prompts specific to a unit under that unit.

<div class="page-break"></div>

# 4. How to Choose Units

Each unit is the scope of one three-specification set. If units are too large, they become impossible to review. If they are too small, managing the relationships between them becomes cumbersome.

## By Business Domain

Divide the system into business domains such as sales, inventory, billing, authentication, and customer management.

Business domains are a good starting point for mapping out the entire system. A three-specification set for a whole business domain tends to get too large, so subdivide the domain into screens, features, and batch jobs.

## By Application

Divide the system by application, such as an admin console, a user-facing interface, an internal tool, or a group of batch jobs.

For systems with a UI, organizing screens under their respective applications makes the structure easier to manage.

## By Screen

A screen is the basic unit for UI specifications. Use one pre-specification note for a single screen or for about two closely linked screens.

## By Feature

Use features as the units for processes with no screen or for business functions used by multiple screens.

## By Batch Job or External Integration

Divide batch processing by job and external integrations by external system and data exchanged.

## When a Single Pre-Specification Note Is Enough

Use a single pre-specification note as long as people can read and review it comfortably. In practice, one file is often enough for one or two screens.

```text
user-list/
  source_memo.md
  three_key/
    usecase.md
    ui.md
    business.md
```

## When to Use Five-Part Pre-Specification Notes

Use five-part pre-specification notes if you know from the start that the scope will be large or if a single file has become difficult to review.

```text
order-entry/
  five_source_memos/
    index.md
    shared.md
    01_purpose_scope.md
    02_input.md
    03_business_logic.md
    04_ui_operation.md
    05_test_examples.md
  three_key/
    usecase.md
    ui.md
    business.md
```

You can create the three-specification set directly from the five-part pre-specification notes without merging them back into a single note.

<div class="page-break"></div>

# 5. File Structure for Generating Code from a Three-Specification Set

When generating code from a three-specification set, start with the specification you are developing. The main working directory is `specs/`.

## Basic Structure for New Development

```text
specs/
  applications/
    admin-console/
      screens/
        user-list/
          source_memo.md
          three_key/
            usecase.md
            ui.md
            business.md
          prompts/
            generate_three_key.md
            generate_code.md
          generated/
          reviews/
```

This structure keeps the pre-specification note, three-specification set, prompts, generated outputs, and review records for a screen or group of screens close together.

## Using a Single Pre-Specification Note

For small units, use `source_memo.md`.

```text
customer-search/
  source_memo.md
  three_key/
    usecase.md
    ui.md
    business.md
```

`source_memo.md` is where people first write down what they intend to build. Generate the three-specification set from this file, review the set, and then proceed to code generation.

## Using Five-Part Pre-Specification Notes

For large units, use `five_source_memos/`.

```text
inventory-adjustment/
  five_source_memos/
    index.md
    shared.md
    01_purpose_scope.md
    02_input.md
    03_business_logic.md
    04_ui_operation.md
    05_test_examples.md
  three_key/
    usecase.md
    ui.md
    business.md
```

In this case, put the generated three-specification set in the same location as before.

## Where to Put the Three-Specification Set

Put the three-specification set in `three_key/` under its unit.

```text
three_key/
  usecase.md
  ui.md
  business.md
```

Keep the filenames short and consistent so the files are easy to recognize as a three-specification set.

## Where to Put Generation Prompts and Generated Outputs

Put prompts in `prompts/` and generated outputs in `generated/`.

```text
prompts/
  generate_three_key.md
  generate_code.md
generated/
  iteration-001/
  iteration-002/
```

If you run generation multiple times, give each iteration a number. Make it possible to distinguish the output as generated from the version eventually incorporated into the implementation repository.

## Where to Put Review Records

Put review records in `reviews/`.

```text
reviews/
  source_memo_review.md
  three_key_review.md
  code_generation_review.md
```

If a review reveals a gap in the specification, address it in the pre-specification note or the five-part pre-specification notes instead of editing the code directly.

## Recommended Template

```text
feature-name/
  README.md
  source_memo.md
  three_key/
    usecase.md
    ui.md
    business.md
  prompts/
    generate_three_key.md
    generate_code.md
  generated/
  reviews/
```

For a large unit, use `five_source_memos/` in place of `source_memo.md`.

<div class="page-break"></div>

# 6. File Structure for Creating a Three-Specification Set from Code

When creating a three-specification set from code, start by investigating the existing code. The main working directory is `reverse/`.

## Basic Structure for Investigating Existing Code

```text
reverse/
  legacy-admin/
    targets/
      user-list/
        code_inventory.md
        behavior_notes.md
        assumptions.md
        unresolved.md
        recovered_source_memo.md
        three_key/
          usecase.md
          ui.md
          business.md
        reviews/
```

When recovering specifications from code, treat the initial results as candidates. Keep facts verified from the code, inferences, and unverified items separate.

## Where to Put the Investigation Inventory

In `code_inventory.md`, record the files, classes, functions, screens, configuration files, and other items to investigate.

```text
code_inventory.md
```

Use this file to track which code you have read and which parts you have yet to read.

## Where to Record Verified Facts

In `behavior_notes.md`, record behavior you could verify from the code.

```text
behavior_notes.md
```

Keep verified facts separate from inferences.

## Where to Put Inferences and Unverified Items

Put inferences in `assumptions.md` and unverified items in `unresolved.md`.

```text
assumptions.md
unresolved.md
```

If you include inferences or unverified items directly in the three-specification set, they may later be treated as part of the official specification.

## Where to place recovered pre-specification notes

Organize the information gathered from the code in `recovered_source_memo.md`.

```text
recovered_source_memo.md
```

These notes are similar to ordinary pre-specification notes, but they come from existing code. A human reviewer decides whether they can be adopted as the current specification.

## Where to place the recovered three-specification set

Place the recovered three-specification set in `three_key/`.

```text
three_key/
  usecase.md
  ui.md
  business.md
```

The three-specification set here is still a candidate specification. After review, promote it to `specs/` or `migration/current/`.

## Where to place review records

```text
reviews/
  code_reading_review.md
  recovered_spec_review.md
```

During review, distinguish what the code confirms, what remains an inference, and what will be adopted as part of the specification.

## Recommended template

```text
reverse/
  legacy-system/
    targets/
      target-name/
        code_inventory.md
        behavior_notes.md
        assumptions.md
        unresolved.md
        recovered_source_memo.md
        three_key/
          usecase.md
          ui.md
          business.md
        prompts/
          code_to_notes.md
          notes_to_three_key.md
        reviews/
```

<div class="page-break"></div>

# 7. Directory structure for migration using the three-specification set

For migration, keep the current specification, target specification, differences, migration plan, and comparison tests separate. Store them primarily in `migration/`.

## Basic structure for migration work

```text
migration/
  motif-to-qt/
    order-entry/
      current/
        three_key/
          usecase.md
          ui.md
          business.md
      target/
        source_memo.md
        three_key/
          usecase.md
          ui.md
          business.md
      migration_plan.md
      compatibility.md
      comparison_tests.md
      decisions.md
```

`current/` holds the specification before migration, and `target/` holds the intended specification after migration. Keep a separate three-specification set for each so that neither overwrites the other.

## Where to place the current specification

Place the pre-migration specification in `current/`.

```text
current/
  source_memo.md
  three_key/
    usecase.md
    ui.md
    business.md
```

If the current specification was recovered from existing code, review the artifacts in `reverse/` before placing the specification in `current/`.

## Where to place the target specification

Place the intended specification for the migrated system in `target/`.

```text
target/
  source_memo.md
  three_key/
    usecase.md
    ui.md
    business.md
```

When defining the target specification, identify what will carry over from the current specification as-is, what will be retired or improved, and what will be adapted to the target framework.

## Where to record differences

```text
compatibility.md
```

Record the differences between the current and target specifications, the compatibility requirements to preserve, and the changes that are acceptable.

## Where to place the migration plan

```text
migration_plan.md
```

Record the migration sequence, the approach to phasing the migration, what will be replaced, and the risks.

## Where to place comparison tests

```text
comparison_tests.md
```

Record tests that compare the same inputs, operations, and state transitions before and after migration.

## Where to record decisions

```text
decisions.md
```

Record decisions made during migration so that their rationale can be traced later. In particular, for Motif-to-Qt or MFC-to-Qt migrations and major Qt version upgrades, record how you chose equivalent components and structures in the target environment.

## Recommended template

```text
migration/
  migration-name/
    target-name/
      current/
        three_key/
          usecase.md
          ui.md
          business.md
      target/
        source_memo.md
        three_key/
          usecase.md
          ui.md
          business.md
      prompts/
        current_to_target.md
        generate_target_code.md
      migration_plan.md
      compatibility.md
      comparison_tests.md
      decisions.md
```

<div class="page-break"></div>

# 8. Directory structure when combining all three approaches

Large systems may use all three approaches at once. Use `specs/` for new development, `reverse/` for investigating existing code, and `migration/` for migration work.

## 8.1 Why combining the approaches adds complexity

A three-specification set can serve different purposes when the approaches are combined.

```text
specs/.../three_key/
reverse/.../three_key/
migration/.../current/three_key/
migration/.../target/three_key/
```

Each directory has the name `three_key/`, but its purpose depends on where it is stored.

| Location | Meaning |
| --- | --- |
| `specs/.../three_key/` | Official specification for what will be built |
| `reverse/.../three_key/` | Candidate specification recovered from code |
| `migration/.../current/three_key/` | Current specification before migration |
| `migration/.../target/three_key/` | Target specification for after migration |

Without a clear distinction, you may treat a specification that is still being inferred as official, or accidentally overwrite the current or target specification.

## 8.2 Basic guidelines for combining the approaches

Store each approach’s artifacts separately and centralize common information in `shared/`.

```text
project/
  shared/
  specs/
  reverse/
  migration/
```

Define how candidate specifications are reviewed and promoted to official specifications.

```mermaid
flowchart LR
  Code[Existing code] --> Reverse[Candidate specification in reverse]
  Reverse --> Review[Review]
  Review --> Specs[Official specification in specs]
  Review --> Current[Current specification in migration/current]
```

## 8.3 Pattern 1: Recovering specifications after new development

Code generation starts from the three-specification set. As manually edited code or older implementations become part of the codebase, you may need to reconstruct the specification from the code.

```text
project/
  specs/
    new-feature-a/
      source_memo.md
      three_key/
  reverse/
    new-feature-a-current-code/
      code_inventory.md
      behavior_notes.md
      recovered_source_memo.md
      three_key/
```

In this case, keep the official specification in `specs/`. Use `reverse/` to investigate differences, and review the recovered specification before adopting it as official.

Apply the findings as follows.

```text
Findings from reverse
  -> Review
  -> Update the pre-specification notes or three-specification set in specs
  -> Regenerate if needed
```

## 8.4 Pattern 2: Recovering the specification for an existing system before adding features

Create a three-specification set from the existing code and use that specification as the basis for new features.

```text
project/
  reverse/
    legacy-system/
      recovered_source_memo.md
      three_key/
  specs/
    enhanced-system/
      source_memo.md
      three_key/
```

Use `reverse/` to preserve a record of where the current specification came from. Keep the official specification going forward in `specs/`.

To adopt the recovered specification as official, review it before promoting it to `specs/`. Clearly identify new additions as extensions to the specification and keep them distinct from the recovered material.

## 8.5 Pattern 3: Recovering specifications and migrating in parallel

Recover the current specification from the code while defining the target specification, as in a Motif-to-Qt or MFC-to-Qt migration.

```text
project/
  reverse/
    motif-order-entry/
      code_inventory.md
      recovered_source_memo.md
      three_key/
  migration/
    motif-to-qt/
      order-entry/
        current/
          three_key/
        target/
          three_key/
        migration_plan.md
        comparison_tests.md
```

In this case, use `reverse/` to understand the current system and `migration/` to make migration decisions. Place only the reviewed current specification in `current/`.

Place the target specification, adapted to the destination environment such as Qt, in `target/`. Update the current and target specifications in separate files.

## 8.6 Pattern 4: Combining new development, existing code investigation, and migration

Large overhaul projects often use code generation for new modules, recover specifications from existing modules, and migrate the parts selected for migration.

```text
project/
  shared/
    terminology.md
    domain_list.md
    screen_list.md
  specs/
    new-admin-console/
      screens/
  reverse/
    old-billing/
      modules/
  migration/
    mfc-to-qt/
      customer-management/
```

In this case, organize the approaches into separate top-level directories and store terminology and business domain information in `shared/`. Use consistent names for the units of work where possible.

For example, if a unit named `customer-management` appears in both `specs/` and `migration/`, using the same name makes it easier to track the correspondence.

## 8.7 Pattern 5: Using recovered specifications to regenerate code in another language or framework

Create a three-specification set from existing code and use it to migrate to another language or GUI framework.

```text
project/
  reverse/
    legacy-app/
      recovered_source_memo.md
      three_key/
  migration/
    legacy-to-new/
      current/
        three_key/
      target/
        source_memo.md
        three_key/
      generated/
      comparison_tests.md
```

Keep the recovered `three_key/` fixed as the current specification. Create a separate `target/` for the target specification.

Editing the current specification in place to turn it into the target specification makes it impossible to tell what was preserved and what changed.

## 8.8 Directory structures to avoid when combining approaches

When combining approaches, avoid the following.

- Placing specifications that are still being recovered directly in `specs/`
- Using the same three-specification set to overwrite both `current/` and `target/`
- Mixing assumptions into official specifications
- Scattering artifacts from each approach across individual screen directories
- Defining the same shared terms in multiple places

Mixing assumptions into official specifications is particularly risky. Put information inferred from the code that you cannot confirm in `assumptions.md` or `unresolved.md`.

## 8.9 Choosing how to combine the approaches

Choose the primary directory based on where the work starts.

| Main focus of the work | Primary location |
| --- | --- |
| New development | `specs/` |
| Investigation of existing code | `reverse/` |
| Migration | `migration/` |
| A mix of approaches | Define `shared/` and the units of work first |

When combining approaches, agree on the common units of work first. If business domain, screen, or feature names vary by approach, it becomes harder to trace how they correspond later.

<div class="page-break"></div>

# 9. Naming conventions

Choose file and directory names that will stay clear over the long term.

## Naming directories

Use directory names that identify what they contain.

```text
user-list/
order-entry/
motif-to-qt/
mfc-to-qt/
```

Use the same name when the same subject appears under multiple approaches.

## Naming files

Use the following names by default for the three-specification set.

```text
three_key/
  usecase.md
  ui.md
  business.md
```

Use the following name by default for pre-specification notes.

```text
source_memo.md
```

Use a distinct name for recovered pre-specification notes.

```text
recovered_source_memo.md
```

## Using chapter or screen numbers

Add numbers when reading order matters.

```text
01_purpose_scope.md
02_input.md
03_business_logic.md
04_ui_operation.md
05_test_examples.md
```

Use numbering to preserve the intended order and avoid splitting files up unnecessarily.

## When to Use Japanese and English Names

Use alphanumeric characters for directory and file names by default so they are easy to handle with tools. Use Japanese in the body text and headings.

## Whether to Include Dates or Version Numbers in File Names

Normally, omit dates and version numbers from file names. Track history through version control.

You may include dates in files distributed externally or in snapshots used for comparison.

<div class="page-break"></div>

# 10. Working and Distribution Layouts

Keep the working layout separate from the distribution layout.

## Organize Working Files Separately and Keep Distribution Simple

In the working layout, keep chapters, prompts, review records, and generated output separate. In the distribution layout, organize files around the finished documents so readers can easily find what they need.

## Where to Put PDF and Markdown Files

In the working layout, treat Markdown as the authoritative source and generate PDFs for review or distribution.

```text
docs/
  USER_GUIDE.md
  USER_GUIDE.pdf
```

## Top-Level Directory for ZIP Distribution

Include a top-level directory in the ZIP archive so recipients can tell what they downloaded when they extract it.

```text
threekeydoctolargesystem/
  USER_GUIDE.md
  USER_GUIDE.pdf
```

## What to Include and Exclude in Distribution Packages

Include the finished documents readers need.

Include the following.

- User guide
- Individual guides
- Necessary figures and tables
- PDF
- Markdown

Exclude the following.

- Review records from work in progress
- Temporary generated output
- Unverified notes
- Intermediate files for internal review

<div class="page-break"></div>

# 11. Layouts to Avoid

In large systems, a disorganized layout can cause confusion later in the process. Avoid the following layouts.

## Using a Single Three-Specification Set for the Entire System

A single three-specification set for the entire system becomes too large to review. It also makes it hard to tell which parts of the system a change will affect.

## Mixing Generated Output and Specifications in the Same Location

Putting generated code, generation logs, and specifications in the same location makes it unclear which files are authoritative.

## Mixing Assumptions into Official Specifications

Reverse generation involves making assumptions. Record them in `assumptions.md` or `unresolved.md` and keep them separate from the official specifications.

## Mixing Current and Target Specifications

During migration, keep the current and target specifications separate. Overwriting the current specifications erases the differences.

## Keeping Prompts Only in the Body Text

Prompt examples in the body text are useful for explanation. Store the prompts used in actual work in `prompts/` so they are easier to reuse, review, and update.

<div class="page-break"></div>

# 12. Examples of Starting with a Minimal Layout

There is no need to build a large directory structure from the start. Start small and expand as needed.

## Small Layout Organized by Screen

```text
specs/
  user-list/
    source_memo.md
    three_key/
      usecase.md
      ui.md
      business.md
```

For one or two screens, a layout like this is often sufficient.

## Medium-Sized Layout Organized by Business Function

```text
specs/
  inventory/
    stock-adjustment/
      five_source_memos/
      three_key/
      prompts/
      reviews/
```

If the function involves multiple screens or rules, use five-part pre-specification notes.

## Gradual Expansion for a Large System

```text
project/
  shared/
  specs/
    applications/
    domains/
    batches/
    integrations/
  reverse/
  migration/
```

For a large system, add directories as each area comes into scope.

<div class="page-break"></div>

# 13. Recommended Templates

This chapter provides minimal templates for setting up directories.

## Code Generation Template

```text
specs/
  target-name/
    README.md
    source_memo.md
    three_key/
      usecase.md
      ui.md
      business.md
    prompts/
      generate_three_key.md
      generate_code.md
    generated/
    reviews/
```

## Reverse Generation Template

```text
reverse/
  legacy-system/
    targets/
      target-name/
        code_inventory.md
        behavior_notes.md
        assumptions.md
        unresolved.md
        recovered_source_memo.md
        three_key/
          usecase.md
          ui.md
          business.md
        prompts/
        reviews/
```

## Migration Template

```text
migration/
  migration-name/
    target-name/
      current/
        three_key/
          usecase.md
          ui.md
          business.md
      target/
        source_memo.md
        three_key/
          usecase.md
          ui.md
          business.md
      prompts/
      migration_plan.md
      compatibility.md
      comparison_tests.md
      decisions.md
```

## Shared Information Template

```text
shared/
  system_overview.md
  terminology.md
  domain_list.md
  application_list.md
  screen_list.md
  external_systems.md
```

## Distribution Template

```text
threekeydoctolargesystem/
  USER_GUIDE.md
  USER_GUIDE.pdf
  FILE_STRUCTURE_GUIDE.md
  FILE_STRUCTURE_GUIDE.pdf
  three-key-code-generation/
    three-key-code-generation-guide.md
    three-key-code-generation-guide.pdf
  three-key-reverse-generation/
    three-key-reverse-generation-guide.md
    three-key-reverse-generation-guide.pdf
  three-key-migration/
    three-key-migration-guide.md
    three-key-migration-guide.pdf
```

Include only finished documents in the distribution package. Exclude review records from work in progress and intermediate output.
