---
genpdf:
  format: slides
  title: AI Workflow for Qt Development
  subtitle: Use the three-document set to structure specifications, and divide the application scope and code generation into smaller units
  author: SRA, Inc.
  version: 0.1.0
  date: 2026-05-28
  font_size: 20px
  page_numbers: true
  table:
    header_background: "#e8f1ff"
    header_color: "#1f2937"
    border_color: "#cbd5e1"
    border_width: "1px"
    stripe: true
    stripe_background: "#f8fafc"
    cell_padding: "0.35em 0.55em"
    font_size: "0.85em"
    compact: true
    align: left
    header_align: center
    cell_align: left
---

<style>
.page.cover .title { font-size: 48px; margin-top: 88px; }
.page.cover .subtitle { font-size: 34px; }
body > table { width: calc(100% - 40mm); table-layout: fixed; }
table th, table td { overflow-wrap: anywhere; white-space: normal; }
</style>

# 1. Today's Takeaway

Applying AI to Qt development requires breaking the work down in 3 ways.

!dot{scale=0.88}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.05, nodesep=0.65, ranksep=0.75];
  node [shape=box, style="rounded,filled", fillcolor="#eef2ff", color="#7c3aed", fontname="Hiragino Sans", fontsize=20, margin="0.18,0.11"];
  edge [color="#333333", arrowsize=0.8];

  Spec [label="Split the\nspecifications"];
  Target [label="Divide the\napplication scope"];
  Code [label="Break up\ncode generation"];

  Spec -> Target -> Code;
}
```

Avoid applying the workflow to an entire large system in one pass.

Apply the workflow to each unit that can be reviewed individually.

Use the three-document set for parts with a UI and other specification methods for parts without a UI.

<div class="page-break"></div>

# 2. Why Break the Work Down?

AI can fill gaps with plausible details.

| What tends to get mixed together in Qt development | Risks when generating with AI |
| --- | --- |
| UI components, signals and slots | The UI looks plausible but behaves differently than intended |
| Input validation, state changes | Exceptions or boundary values are overlooked |
| Calculations, persistence, external integrations | AI makes provisional decisions on open issues |
| Behavior inherited from existing code | Bugs become part of the specification |

Breaking the work down makes the AI output easier for people to review.

<div class="page-break"></div>

# 3. The Three-Document Set Is Central to the Workflow

The three-document set is the main way to review different aspects of the specifications for features with a UI.

| Document | What it covers | What it maps to in Qt |
| --- | --- | --- |
| Use-case specification | User goals, scenarios, success criteria | Interaction flows, screen transitions |
| UI specification | Screens, input, display, interactions, error messages | Widget, Dialog, Signal/Slot |
| Business-layer specification | Validation, calculations, persistence, state changes | Service, Model, Validator |

The set provides a basis for separating UI code from business logic.

This workflow primarily targets Qt apps with a UI.
Use other specification methods for libraries and core logic that have no UI.

<div class="page-break"></div>

# 4. Use Other Specification Methods for Parts Without a UI

Use the three-document set where it fits.

| What to specify | Suitable specification methods |
| --- | --- |
| Screens and user interactions | Three-document set, pre-specification notes |
| Business logic invoked by the UI | Business-layer specification from the three-document set |
| Libraries without a UI | Header definitions, VDM-SL |
| Calculations, transformations, algorithms | Preconditions, postconditions, invariants |
| Operations where boundary values matter | Representative examples, boundary values, property-based checks |

For large systems, choose a specification method that suits each unit.

<div class="page-break"></div>

# 5. Write Pre-Specification Notes Before the Three-Document Set

Creating the three-document set directly from the requirements takes considerable effort.

!dot{scale=0.86}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.05, nodesep=0.55, ranksep=0.7];
  node [shape=box, style="rounded,filled", fillcolor="#eef2ff", color="#7c3aed", fontname="Hiragino Sans", fontsize=18, margin="0.18,0.10"];
  edge [color="#333333", arrowsize=0.8];

  Req [label="Requirements"];
  Memo [label="Pre-specification\nnotes"];
  Three [label="Three-document set"];
  Prompt [label="Implementation\nprompt"];
  Code [label="Qt code\ngeneration"];

  Req -> Memo -> Three -> Prompt -> Code;
}
```

The pre-specification notes serve as a lightweight source of truth for the purpose, users, inputs, what the UI displays, rules, exclusions, and open issues.

<div class="page-break"></div>

# 6. requirement.txt and Requirements Review

`requirement.txt` is the recommended template for organizing the initial requirements.

!dot{scale=0.82}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.05, nodesep=0.55, ranksep=0.75];
  node [shape=box, style="rounded,filled", fillcolor="#eef2ff", color="#7c3aed", fontname="Hiragino Sans", fontsize=18, margin="0.18,0.10"];
  edge [color="#333333", fontname="Hiragino Sans", fontsize=15, arrowsize=0.8];

  Req [label="requirement.txt"];
  Review [label="Requirements\nreview"];
  Fix [label="Clarifying questions\nProposed additions"];
  Memo [label="Pre-specification\nnotes"];

  Req -> Review;
  Review -> Fix [label="Gaps found"];
  Fix -> Req;
  Review -> Memo [label="OK"];
}
```

Resolve any gaps that affect implementation or generation of the three-document set before proceeding.

<div class="page-break"></div>

# 7. Use 5 Pre-Specification Notes for Large Specifications

When the pre-specification notes grow large, split them into separate files to avoid 1 unwieldy document.

| Note | What it covers |
| --- | --- |
| `01_purpose_scope.md` | Purpose, users, scope, exclusions |
| `02_input.md` | Input fields, input rules |
| `03_business_logic.md` | Business rules, calculations, state changes |
| `04_ui_operation.md` | Screens, display, interactions, UI text |
| `05_test_examples.md` | Representative examples, expected results, boundary values |

The purpose of splitting the notes is to keep them manageable for review.

<div class="page-break"></div>

# 8. Divide the Application Scope in Large Systems

Apply the workflow separately to each unit.

| Unit | Examples | How to apply the workflow |
| --- | --- | --- |
| Business domain | Billing, inventory, customer management | Organize the domain specifications |
| App | Admin interface, user interface | Set app-level guidelines |
| Screen or group of screens | Search screen, edit screen | Use the three-document set for the UI and associated use cases |
| Feature with a UI | Search, editing, summary screens | Use the three-document set workflow |
| Feature without a UI | Libraries, calculations, transformations | Use header definitions, VDM-SL, or similar methods |
| Batch processing or external integration | CSV import, API integration | Choose a method suited to the work |

Avoid using 1 three-document set for the entire system.

<div class="page-break"></div>

# 9. How Features With and Without a UI Relate to Shared Information

For large systems, choose specification methods based on what each unit does.

!dot{scale=0.84}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.05, nodesep=0.50, ranksep=0.65];
  node [shape=box, style="rounded,filled", fillcolor="#eef2ff", color="#7c3aed", fontname="Hiragino Sans", fontsize=17, margin="0.16,0.09"];
  edge [color="#333333", arrowsize=0.75];

  System [label="Large\nsystem"];
  UI [label="Features\nwith a UI"];
  NoUI [label="Features\nwithout a UI"];
  Shared [label="Shared information"];
  Three [label="Three-document set\nworkflow"];
  Formal [label="Header definitions\nVDM-SL, etc."];
  Common [label="Terminology\nData types\nErrors\nRules"];
  Review [label="Review\nintegration points"];

  System -> UI -> Three -> Review;
  System -> NoUI -> Formal -> Review;
  System -> Shared -> Common -> Review;
}
```

Always review integration points, even when units use different specification methods.

<div class="page-break"></div>

# 10. Run the Workflow for Each Unit

!dot{scale=0.78}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.05, nodesep=0.35, ranksep=0.45];
  node [shape=box, style="rounded,filled", fillcolor="#eef2ff", color="#7c3aed", fontname="Hiragino Sans", fontsize=15, margin="0.12,0.08"];
  edge [color="#333333", arrowsize=0.7];

  Unit [label="Unit"];
  Req [label="requirement.txt"];
  Memo [label="Pre-specification\nnotes"];
  Three [label="Three-document set"];
  Prompt [label="Implementation\nprompt"];
  Code [label="Qt code\ngeneration"];
  Review [label="Post-generation\nreview"];

  Unit -> Req -> Memo -> Three -> Prompt -> Code -> Review;
}
```

Manage rules that apply across units separately as shared information.

<div class="page-break"></div>

# 11. Where AI Contributes

AI creates, transforms, lists, and compares information. People make the decisions.

| Stage | What AI does | What people decide |
| --- | --- | --- |
| Requirements review | Identifies gaps and ambiguities and proposes clarifying questions | What to formalize as requirements |
| Pre-specification notes | Organizes requirements into a lightweight source of truth | Purpose, exclusions, open issues |
| Three-document set | Develops the use-case specification, UI specification, and business-layer specification | Business decisions, UI guidelines, safety |
| Implementation prompt | Organizes generation scope and technical constraints | Implementation approach, priorities |
| Code generation | Generates code and tests within the specified scope | What to accept, revise, and integrate |
| Post-generation review | Lists discrepancies, missing implementations, and additions outside the specification | Whether to incorporate the additions into the specification or remove them |

People remain accountable for safety, business decisions, and what to accept.

<div class="page-break"></div>

# 12. Manage Consistency Across Units

In large systems, maintaining consistency across units becomes more important than generating code for individual units.

| What to manage | Purpose |
| --- | --- |
| Shared terminology | Use the same terms with the same meanings |
| Shared UI guidelines | Reduce inconsistencies across screens |
| Shared errors | Standardize error displays and exception handling |
| Shared business rules | Avoid duplicate or conflicting implementations |
| Integration with specifications for features without a UI | Align data types, errors, and boundary conditions |
| Traceability matrix | Track the relationships among specifications, code, and tests |

Preserve the links between specifications when dividing the work.

<div class="page-break"></div>

# 13. Generate Code in Small Increments

Within each unit, generate code in even smaller increments.

| Generation unit | Primary references | When to use it |
| --- | --- | --- |
| Screen | UI specification | Check the screen layout and how it feels to use |
| Use case | Use-case specification, UI specification, business-layer specification | Get a complete sequence of interactions working |
| Business operation | Business-layer specification | Establish how validation, calculations, and persistence should work |
| Feature without a UI | Header definitions, VDM-SL | Generate a library |
| Test | Representative examples, expected results | Expand verification of the specification |

Leaving the unit of generation undefined makes a request risky.

<div class="page-break"></div>

# 14. Get a Small Part Working, Review It, Then Expand

!dot{scale=0.82}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.05, nodesep=0.45, ranksep=0.5];
  node [shape=box, style="rounded,filled", fillcolor="#eef2ff", color="#7c3aed", fontname="Hiragino Sans", fontsize=17, margin="0.15,0.09"];
  edge [color="#333333", arrowsize=0.75];

  Min [label="Minimal setup"];
  Build [label="Build"];
  Run [label="Run"];
  Test [label="Test"];
  Diff [label="Compare with specification"];
  Next [label="Next unit"];

  Min -> Build -> Run -> Test -> Diff -> Next;
  Next -> Build [constraint=false];
}
```

If an increment fails, look beyond the code when deciding what to fix.

Check where the scope was too broad, whether in the specification, the implementation prompt, or the unit of generation.

<div class="page-break"></div>

# 15. Post-Generation Review and Specification Updates

Post-generation review checks both code quality and consistency with the specification.

| Review area | What to check |
| --- | --- |
| Build, execution, and testing | Can the code be built, run, and tested? |
| Alignment with the pre-specification notes | Is the implementation consistent with the objectives, scope exclusions, and open issues? |
| Alignment with the three-document set | Does the implementation reflect the use-case specification, UI specification, and business-layer specification? |
| Alignment with the specification for non-UI functionality | Does the implementation match the header definitions, VDM-SL, and boundary conditions? |
| Additions outside the specification | Has AI added any convenience features? |
| Provisional decisions made during implementation | Have those decisions been fed back into the specification? |

Update the specification before formally adopting any changes.

<div class="page-break"></div>

# 16. What to Avoid

Avoid approaches that are likely to fail.

| What to avoid | Why |
| --- | --- |
| Using 1 three-document set for the entire system | The resulting set is too large to review. |
| Generating code while open issues remain | AI makes provisional decisions. |
| Adopting AI assumptions as formal specifications | Misinterpretations become part of the specification. |
| Using only the three-document set for a library without a UI | The specification method is a poor fit. |
| Fixing only the generated code | The specification and code fall out of sync. |

Stop, break the work into smaller units, and take changes back to the specification.

<div class="page-break"></div>

# 17. Applications and Limitations

This approach also applies to work on existing code.

| Application | How to use it |
| --- | --- |
| Understanding existing code | Draft a specification for the current behavior based on the code. |
| Migration | Use the three-document set as the basis for designing for the migration target. |
| Porting to another language | Change the implementation approach while preserving the specification. |
| Library generation | Generate code from header definitions or formal specifications. |

Limitations:

- Experience to date is mainly with small projects
- On large projects, defining the units of work and managing shared rules are important
- Use a complementary method for non-UI functionality
- Review is needed to distinguish potential bugs from behavior to adopt in the specification

<div class="page-break"></div>

# 18. Benefits of This Approach

Breaking the work into units makes it possible to decide where to use AI and where human judgment is needed.

| Benefit | How it works |
| --- | --- |
| AI assumptions are easier to spot | Check for them during requirements review, specification review, and post-generation review. |
| Reviews can cover a smaller scope | Review each unit individually. |
| The relationship between specifications and code is traceable | Link the three-document set, prompts, and tests. |
| The approach can scale to large systems | Apply it at the level of individual units within the system. |
| UI and non-UI functionality can use different methods | Use the three-document set alongside other specification methods. |

Keep AI code generation within manageable units.

<div class="page-break"></div>

# 19. Summary

Breaking the work into units is central to applying AI to Qt development.

```text
Break down the specifications
  Three-document set, pre-specification notes, pre-specification notes divided into 5 parts

Break down the scope of application
  UI components, non-UI components, business domains, applications, screens, features

Break down code generation
  By screen, use case, business operation, non-UI feature, or test
```

Use the three-document set for UI components, alongside methods such as header definitions and VDM-SL for non-UI components.
