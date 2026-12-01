---
genpdf:
  format: book
  title: How to Create Pre-Specification Notes and a Three-Specification Set from Code
  subtitle: A Guide to Reverse Generation for Extracting Specification Candidates with Evidence from the Current Implementation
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

This guide explains how to extract specification candidates from what existing code reveals about the current implementation, organize them in pre-specification notes, and develop them into a three-specification set.

The three-specification set is an established way to organize specifications for systems with a UI. Dividing the set into a use case (UC) specification, a UI specification, and a business-layer specification lets you address user goals, screens and interactions, and UI-independent processing separately.

This guide introduces the term *pre-specification notes*. In reverse generation, the findings from the code go into these notes before they enter the three-specification set. The notes distinguish facts established by the code, inferences, potential bugs, and open decisions.

<aside class="callout callout-important">
<strong>Premise of Reverse Generation</strong>
<p>Reverse generation does not recover the “correct specification.” It extracts observable current behavior with supporting evidence so that people can decide what to adopt.</p>
</aside>

## Intended Readers

- People investigating existing code whose specifications are no longer clear
- People who want to reconstruct specifications for a legacy system
- People who want to write specifications before modernization or migration to another language
- People who want to use AI to analyze code and organize the findings for human review

## Scope

This guide covers how to extract candidates for the current specification from code, organize them in pre-specification notes or five-part pre-specification notes, and develop them into a three-specification set after review.

Generating code from the three-specification set and migrating to another language are covered in separate guides.

<div class="page-break"></div>

# 2. How Reverse Generation Relates to Pre-Specification Notes

Reverse generation cannot recover a finished specification from code. Code can contain bugs, temporary workarounds, outdated requirements, unused logic, and constraints imposed by the implementation.

For that reason, organize the findings in pre-specification notes before creating the three-specification set.

```mermaid
flowchart TD
  Code[Existing Code] --> Extract[Extract Candidates for the Current Specification]
  Extract --> Memo[Pre-Specification Notes]
  Memo --> Review[Human Review and Adoption Decisions]
  Review --> Specs[Three-Specification Set]
  Specs --> Next[Use for Implementation, Migration, and Maintenance]
```

In the pre-specification notes, record separately the behavior evident in the current implementation, candidates for adoption into the specification, inferences, potential bugs, open decisions, and evidence in the code.

| Category | How to Handle It |
| --- | --- |
| Behavior evident in the current implementation | Record it as a fact established by the code |
| Candidates for adoption into the specification | Treat them as candidates pending human review |
| Inferences | Label them explicitly as inferences and keep them separate from the formal specification |
| Potential bugs | List them separately as items to verify |
| Open decisions | Record where each decision will be reflected once made |
| Evidence in the code | Record the file, class, function, and line number |

Only carry forward into the three-specification set what a person has approved for adoption.

<div class="page-break"></div>

# 3. Basic Principles of Reverse Generation

The most important principle of reverse generation is to distinguish facts established by the code from inferences.

For example, it is a fact that there is a search button and that clicking it calls `searchCustomers()`. The statement “The user wants to find a customer” involves an inference. Inferences are useful when clearly labeled as such.

## Basic Principles

| Principle | What It Means |
| --- | --- |
| Distinguish facts from inferences | Keep what the code shows separate from what you infer from names |
| Treat the result as a draft | The output of reverse generation is a draft for review |
| Plan for human review | People decide what to adopt, revise, or reject |
| Assign confidence levels | Use levels such as high, medium, and low to indicate the strength of the evidence |
| Preserve evidence from the code | Record source locations so the evidence can be checked later |

### Example Confidence Levels

| Confidence | Example |
| --- | --- |
| High | The button, event binding, and function it calls are clear |
| Medium | The processing logic exists, but permissions or exception conditions are unclear |
| Low | The inference rests solely on a screen name, function name, or comment |

Reverse generation organizes candidate specifications supported by evidence from the current code so that people can review them. Plausibility alone is insufficient.

<div class="page-break"></div>

# 4. Inputs for Reverse Generation

Reverse generation traces screens, events, called code, data, and external inputs and outputs in order. Its scope extends beyond any one piece of UI code.

| Input | What to Examine |
| --- | --- |
| UI code | Screen structure, input fields, displayed items, buttons, and menus |
| Event handlers | Processing triggered by user actions |
| Services / manager classes / repositories | Business logic and access to persistent storage |
| Models | Data structures, state, and data used for display |
| Database access | Searches, inserts, updates, deletes, and transactions |
| API calls | External integrations, data sent and received, and failure handling |
| File I/O | CSV, JSON, settings, logs, imports, and exports |
| Configuration files | Initial values, thresholds, connection endpoints, and feature toggles |
| Screen definition files | `.ui`, QML, resource files, `.rc`, and others |

## Inputs by GUI Framework

| Aspect | Qt | Motif | MFC |
| --- | --- | --- | --- |
| Screen units | `QWidget`, `QDialog`, `QMainWindow` | Widget hierarchy, `XmForm`, `XmDialogShell` | `CDialog`, `CView`, `CFrameWnd` |
| Screen definitions | `.ui`, QML | Resource files, UIL | `.rc`, dialog resources |
| Event entry points | Signals / slots, `connect()` | `XtAddCallback()` | Message maps |
| Input fields | `QLineEdit`, `QComboBox` | `XmTextField`, `XmToggleButton` | Edit Control, Combo Box |
| Lists | `QTableView`, `QListView` | `XmList` | `CListCtrl` |

Keep code elements and API names as written in the original. In explanatory prose, use Japanese terms wherever possible for concepts such as slots, callbacks, and input validation.

<div class="page-break"></div>

# 5. Choosing the Unit of Reverse Generation by Project Size

Choose the unit of analysis before starting reverse generation. Analyzing a large existing codebase all at once can produce more material than people can review.

Start with individual screens by default. If there are only one or two screens and the inputs and business rules are easy to grasp, a single pre-specification note for the reverse generation review is sufficient. Additional files have a cost, so keep small projects together when practical.

| Size | Recommended Unit | Where to Record the Findings |
| --- | --- | --- |
| Small | Individual screen | Pre-specification notes for the reverse generation review |
| Medium | Screen or group of features | Pre-specification notes, split into five parts if needed |
| Large | Group of screens, group of features, or business domain | Five-part pre-specification notes and a traceability table |

Avoid reverse-generating the entire system in one pass. Establish a pattern with a representative screen and apply it elsewhere in units that people can review.

<div class="page-break"></div>

# 6. Start by Grouping the Code by Screen

In a system with a UI, users often begin with a screen, dialog, menu, tab, form, or button. Identify the screen entry points before tracing business logic or database operations.

## Screen Inventory

| Screen ID | Screen Name | Code Location | Main Actions | Main Events |
| --- | --- | --- | --- | --- |
| UI-001 | Customer Search | `CustomerSearchWidget.cpp` | Search, clear, view details | `onSearchClicked`, `onClearClicked` |
| UI-002 | Edit Customer | `CustomerEditDialog.cpp` | Save, cancel | `onSaveClicked` |

## What to Look for in Each Framework

| Aspect | Qt | Motif | MFC |
| --- | --- | --- | --- |
| Main screen | `QMainWindow` | `XmMainWindow` | `CFrameWnd` |
| Dialog | `QDialog` | `XmDialogShell` | `CDialog` |
| Tabs | `QTabWidget` | A structure equivalent to `XmNotebook` | PropertySheet / PropertyPage |
| Menu | `QMenu`, `QAction` | `XmRowColumn`, menu widget | Menu resource, `ON_COMMAND` |

The screen inventory provides a starting point for linking UI specification candidates, UC candidates, and business specification candidates in later steps.

<div class="page-break"></div>

# 7. Create UI Specification Candidates First

Starting reverse generation with the UC or business-layer specification can lead to overinterpreting the business purpose. Screen names, input fields, displayed items, actions, screen transitions, and error displays are relatively easy to identify in UI code. Start by creating UI specification candidates.

## What to Extract

| Item | Details |
| --- | --- |
| Screen name | Class name, filename, and screen title |
| Possible purpose of the screen | Purpose that can be inferred from the screen name or actions |
| Input fields | Input controls, choices, initial values, and input restrictions |
| Displayed items | Labels, lists, details, and status indicators |
| Actions | Buttons, menus, shortcuts, and selection changes |
| Input checks | UI restrictions and candidate business validation rules |
| Screen transitions | Opening dialogs, opening detail screens, and navigation back |
| Error displays | Message boxes, errors shown near fields, and status messages |
| Evidence in the code | File, class, function, and line number |

For Qt, look at `QLineEdit`, `QComboBox`, `QCheckBox`, `QTableView`, and `QMessageBox`. For Motif, look at `XmTextField`, `XmToggleButton`, `XmList`, and `XmMessageBox`. For MFC, look at Edit Control, Combo Box, Check Box, List Control, and `MessageBox`.

UI specification candidates capture user-facing behavior visible in the code and the evidence for it. Treat them as provisional until they are formally adopted.

<div class="page-break"></div>

# 8. Create UC Candidates from Events

Use the actions and events recorded in the UI specification candidates to create UC candidates. Keep the original intent of each use case open to review. Use buttons, menus, shortcuts, and event handlers as starting points for identifying possible user goals.

## Example Event Entry Points

| Framework | Entry Point | How to Create a UC Candidate |
| --- | --- | --- |
| Qt | `connect(searchButton, &QPushButton::clicked, ...)` | Use the search button to create a candidate for “Perform a search” |
| Motif | `XtAddCallback(searchButton, XmNactivateCallback, ...)` | Use the callback to identify a candidate action |
| MFC | `ON_BN_CLICKED(IDC_SEARCH, &CSearchDlg::OnSearch)` | Use the message map to identify a candidate action |

## UC Candidate Table

| UC Candidate | Evidence | Confidence |
| --- | --- | --- |
| Search for customers | A search button and search logic exist | High |
| Delete a customer | A delete button exists, but the permission check is unclear | Medium |
| Approve a customer | Inferred from the screen name. The processing logic has yet to be verified | Low |

Avoid reading too much into the code about business purpose. Ambiguous names such as `executeButton` and `processData()` reveal little about that purpose.

<div class="page-break"></div>

# 9. Extract Business Specification Candidates from the Code the UI Calls

UI code alone gives an incomplete picture of business rules and persistence. Trace the code from event handlers through services, manager classes, models, repositories, database access, API calls, and file I/O.

```mermaid
flowchart LR
  UI[UI Action] --> Handler[Event Handler]
  Handler --> Service[Service or Manager Class]
  Service --> Validation[Input Validation]
  Service --> Store[Persistence or External Integration]
  Service --> Error[Error Handling]
```

## What to Extract

| Item | What to Examine |
| --- | --- |
| Slots / callbacks | UI event entry points, input retrieval, and display updates |
| Services | The flow of business processing |
| Input validation | Required values, ranges, formats, and what the current state allows |
| Database operations | Searches, inserts, updates, deletes, and transactions |
| File processing | CSV, JSON, settings, logs, imports, and exports |
| Error handling | Exceptions, return values, messages, logs, and rollbacks |
| State changes | Unprocessed, being edited, saved, approved, and complete |

This step produces provisional business specification candidates based on what the code reveals. The finished specification comes later.

<div class="page-break"></div>

# 10. Organize the Findings in Pre-Specification Notes

Organize the findings extracted as UI specification candidates, UC candidates, and business specification candidates in the pre-specification notes. For large projects, use five-part pre-specification notes.

## Categories to Record

| Category | What to Record |
| --- | --- |
| Behavior evident in the current implementation | Facts established by the code |
| Candidates for adoption into the specification | Items that appear suitable for adoption and are pending a human decision |
| Inferences | Findings inferred from screen names, function names, or comments |
| Potential bugs and items to verify | Behavior that is questionable as a requirement |
| Boundary checks | Numbers, dates, empty values, NULL, states, and permissions |
| Open decisions | Items that require a business decision or a decision about adoption |
| Evidence in the code | File, class, function, and line number |

The pre-specification notes are where you sort what you learned from the code before turning it into a specification. Once the findings are organized, people decide what to adopt and carry forward into the three-specification set.

<div class="page-break"></div>

# 11. Create a UC / UI / Business-Layer Traceability Table

Reverse generation requires more than separate documents. Use a traceability table to track which UI action gave rise to each UC candidate, which business operation the action invokes, and where the supporting evidence is in the code.

| UC ID | UI Screen | UI Action | Business Operation | Code Location | Confidence | Items to Verify |
| --- | --- | --- | --- | --- | --- | --- |
| UC-001 | Customer Search | Search button | `CustomerService::searchCustomers` | `CustomerSearchWidget::onSearchClicked` | High | Upper limit on search criteria |
| UC-002 | Customer Details | Delete button | `CustomerService::deleteCustomer` | `CustomerDetailWidget::onDeleteClicked` | Medium | Whether deletion is logical or physical |

The traceability table makes it easier for people to review the findings and decide what to adopt, revise, or reject.

<div class="page-break"></div>

# 12. Handle Unknown Requirements

Code reveals only some requirements. Business purpose, exceptional business scenarios, permissions, operational constraints, and design intent are often difficult to determine from code alone.

## What the Code Can and Cannot Readily Reveal

| Category | Examples |
| --- | --- |
| What the code reveals | Screen layout, input fields, displayed items, button actions, and the code they call |
| What is hard to determine from the code | Original business purpose, exceptional business scenarios, the rationale behind permissions, and operational constraints |
| Items to record as inferences | Possible purposes inferred from screen names, function names, or comments |
| Items to confirm with people | Deletion method, whether approved data can be edited, and boundary values |
| Open decisions | Unresolved matters that affect the three-specification set or implementation |
| Potential bugs | Unusual boundary values, discrepancies between comments and implementation, and unused branches |

Leave gaps open for human judgment. Instruct the AI to identify unknowns, inferences, open decisions, and potential bugs explicitly.

<div class="page-break"></div>

# 13. Reverse Generation Review

The purpose of the reverse generation review is to evaluate findings from the code before they become part of the formal specification.

## Review Criteria

| Aspect | What to Check |
| --- | --- |
| Behavior evident in the current implementation | Is there evidence in the code? |
| Behavior to adopt into the specification | Has a person approved it for adoption? |
| Potential bugs | Have they been kept out of the formal specification? |
| Boundary checks | Check `>` versus `>=`, empty values, 0, 1, maximum and minimum values, and similar cases |
| Open decisions | Have you distinguished decisions needed before creating the three-specification set from those that can wait until just before implementation begins? |
| Adoption decision record | Who approved the item and why? |

The reverse generation review determines whether behavior evident in the current implementation should become part of the formal specification. Only findings that pass review go into the three-specification set.

<div class="page-break"></div>

# 14. Create the Three-Specification Set from the Pre-Specification Notes

Create the three-specification set from the pre-specification notes that passed the reverse generation review. At this stage, the reviewed notes supersede the code as the authoritative source.

If you use five-part pre-specification notes, you can keep them in that form without merging them back into a single `source_memo.md`. Use the five notes as the authoritative source and develop the UC specification, UI specification, and business-layer specification directly from them.

| Destination | Main Contents |
| --- | --- |
| UC specification | Users, goals, use cases, basic flows, alternative flows, and exception flows |
| UI specification | Screen inventory, input fields, displayed items, actions, and error displays |
| Business-layer specification | Terminology, data models, validation, calculations, persistence, state changes, and error types |

Inferences and potential bugs identified during reverse generation need an explicit adoption decision before they can enter the formal specification.

<div class="page-break"></div>

# 15. Applying the Method to Large Systems

For a large system, establish a pattern with a representative screen and apply it across individual screens or groups of features.

## Procedure

1. Choose one representative screen.
2. Extract UI specification candidates, UC candidates, and business specification candidates.
3. Create a traceability table.
4. Organize the findings in pre-specification notes.
5. Have people review the findings.
6. Apply the pattern to other screens.

Avoid reverse-generating the entire system in one pass. In large projects, the traceability table serves as an index. Use the same IDs to track the pre-specification notes, the three-specification set, the code, the tests, and the implementation being migrated to.

<div class="page-break"></div>

# 16. Example Prompts for Reverse Generation

Asking the AI simply to “write a specification” can lead it to mix facts established by the code, inferences, potential bugs, and formal requirements. Specify the output format, how to preserve evidence, and how to handle inferences and items that have yet to be verified.

## Prompt for Extracting Findings from UI Code

```text
From the UI code below, extract only what can be determined about the current implementation.
Explicitly label any inferences as “Inference.”
Always include the supporting evidence from the code.

Output format:
1. Screen overview
2. UI component inventory
3. Input fields
4. Displayed items
5. List of actions
6. Error displays
7. Evidence in the code
8. Unknowns
```

## Prompt for Tracing Events

```text
Using the event bindings, slots, callbacks, and message maps below as starting points,
trace each UI action to the code it calls.

Organize the output by UI action, called code, inputs, outputs, error handling,
evidence in the code, confidence level, and items to verify.
```

## Entry Points for Investigating Qt / Motif / MFC Code

| Framework | Entry Points to Specify in the Prompt |
| --- | --- |
| Qt | `connect()`, signals / slots, `.ui`, QML, model / view |
| Motif | `XtAddCallback()`, widget hierarchy, resource files, UIL |
| MFC | Message maps, DDX/DDV, `.rc`, Document/View |

<div class="page-break"></div>

# Appendix A. Related Examples of Extracting Specifications from Code

This appendix presents external case studies that illustrate similar approaches to extracting specifications or business rules from code. Their terminology and procedures may differ from those used in this guide.

## What to Look for in the Case Studies

Read these case studies with an eye to how teams extract specification candidates from code, review them, and use the findings in the next phase.

| Aspect | What to Examine |
| --- | --- |
| Business rule extraction | How business rules are extracted from code |
| Structured specifications | What types of specification documents are produced from existing code |
| Modernization | How the extracted findings are used in migration or redesign |

## Related Case Studies

- AveriSource reports that it analyzed a large Model-204 codebase and documented its business rules.  
  https://www.averisource.com/case-studies/averisource-accelerates-business-rules-extraction-and-modernization-project-delivery

- In its case study on modernizing a legacy core business system, E-Business describes how it reverse-generated business workflows and structured specifications from existing COBOL source code, laying the groundwork for a migration to modular Java.  
  https://www.e-business.co.jp/case/detail/001/

## Lessons That Apply to This Guide

- Treat findings extracted from code as material for review before turning them into a finished specification.
- Handle business rules, the UI, and data access separately.
- Preserve evidence from the code.
- Have people decide what to adopt.
- Divide large projects into manageable units.
- Use the extracted findings as groundwork for modernization or reimplementation.
