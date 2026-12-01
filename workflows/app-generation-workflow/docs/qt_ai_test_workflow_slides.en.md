---
genpdf:
  format: slides
  title: "Applying AI to Qt Development and Testing"
  subtitle: "Use the three-document set to classify tests and separate automated and manual testing"
  author: "SRA, Inc."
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

When working with AI-generated code, break the testing into parts as well.

!dot{scale=0.86}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.05, nodesep=0.60, ranksep=0.70];
  node [shape=box, style="rounded,filled", fillcolor="#eef2ff", color="#7c3aed", fontname="Hiragino Sans", fontsize=19, margin="0.17,0.10"];
  edge [color="#333333", arrowsize=0.8];

  Three [label="Classify tests using the\nthree-document set"];
  AutoManual [label="Separate automated\nand manual tests"];
  AI [label="AI helps identify what\nto test and write test code"];
  Human [label="People decide what to\nadopt and assess safety"];

  Three -> AutoManual -> AI -> Human;
}
```

Use tests to find where AI-generated output differs from the specification, not to establish trust in that output.

<div class="page-break"></div>

# 2. The Purpose of Testing

AI can produce working code, but that code may not meet the specification.

| What to look for | Example |
| --- | --- |
| Missing implementation | The code omits behavior required by the specification |
| Unspecified additions | AI adds a convenience feature |
| Provisional decisions | AI makes a decision on an open issue |
| Missing boundary cases | The code fails to handle 0, empty values, upper limits, or lower limits |
| Missing exception handling | The code overlooks error conditions, save failures, or invalid input |

Tests help identify discrepancies between the specification and the implementation.

<div class="page-break"></div>

# 3. The Three-Document Set Provides a Framework for Classifying Tests

The three-document set gives you a way to organize test cases.

| Specification | Test category | What to verify |
| --- | --- | --- |
| Use-case specification | Scenario tests | User goals, success conditions, and exception conditions |
| UI specification | UI tests | Screens, input, displayed content, interactions, and error displays |
| Business-layer specification | Logic tests | Validation, calculations, saving, and state changes |

Grouping test cases gives structure to what would otherwise be a flat list.

This makes it easier to spot gaps, duplication, and uneven coverage.

<div class="page-break"></div>

# 4. Separate Automated and Manual Tests

Don't try to automate everything.

| Type | Best suited for | Examples |
| --- | --- | --- |
| Automated tests | Checks that verify the same result for the same input | Validation, calculations, transformations, saving, and boundary values |
| Manual tests | Checks that require human observation and judgment | Appearance, interaction feel, wording, and legibility |
| Partial automation | Checks where the steps can be automated but a person must evaluate the result | UI interactions, error displays, and screen transitions |

Classify tests using the three-document set, then decide for each category whether to test automatically or manually.

<div class="page-break"></div>

# 5. Mapping the Three-Document Set to Automated and Manual Tests

Decide up front how you will verify each specification.

| Specification | Automated tests | Manual tests |
| --- | --- | --- |
| Use-case specification | Main scenarios and exception flows | Whether the workflow feels natural to users |
| UI specification | Input controls, screen transitions, and error triggers | Appearance, wording, and interaction feel |
| Business-layer specification | Validation, calculations, saving, and state changes | Generally few |
| Specification for functionality without a UI | Preconditions, postconditions, and invariants | Generally few |

The business layer and functionality without a UI lend themselves to automated testing.

<div class="page-break"></div>

# 6. Where AI Can Help with Testing

Use AI to list, generate, and compare. Leave decisions to people.

| Stage | What AI does | What people decide |
| --- | --- | --- |
| Specification review | Lists what to test, gaps, and ambiguities | Which aspects to test |
| Test design | Develops representative cases, boundary cases, and error cases | Whether the expected results are correct |
| Test code generation | Writes unit tests and UI interaction tests | Which tests to keep, revise, or remove |
| Implementation review | Lists discrepancies between the specification and the implementation | Whether to revisit the specification or fix the code |
| Regression checks | Identifies what a change affects and which tests to rerun | Whether to release |

People decide what to adopt, make business judgments, assess safety, and remain accountable.

<div class="page-break"></div>

# 7. Testing Functionality with a UI

Use the UI specification and the use-case specification to guide testing of functionality with a UI.

| What to verify | Main verification methods |
| --- | --- |
| Screen rendering | Manual checks and screenshot review |
| Input | Automated tests and some manual checks |
| Button interactions | UI interaction tests and manual checks |
| Error displays | Automated checks that errors are triggered and manual review of the wording |
| State changes | Use-case scenario tests |

Don't rely solely on UI tests to verify business rules.

Use automated tests at the business layer to verify business rules.

<div class="page-break"></div>

# 8. Testing the Business Layer

Structure the business layer so it is easy to test automatically.

| Area | What to test |
| --- | --- |
| Validation | Required values, ranges, formats, and duplicates |
| Calculations | Representative cases, fractional values, and boundary values |
| Saving | Success, failure, conflicts, and restoration |
| State changes | Transition conditions, prohibited states, and exceptions |
| Errors | Error types, causes, and whether recovery is possible |

Make it possible to test representative cases and boundary values without launching the UI.

<div class="page-break"></div>

# 9. Testing Libraries Without a UI

For functionality without a UI, use additional specification techniques alongside the three-document set.

| Specification technique | What to use in tests |
| --- | --- |
| Header definitions | Functions, types, return values, and errors |
| VDM-SL | Preconditions, postconditions, and invariants |
| Representative examples | Inputs and expected results |
| Boundary values | 0, empty values, upper limits, lower limits, and invalid values |
| Property-based specification | Properties that must always hold |

Libraries and core logic lend themselves to automated testing.

<div class="page-break"></div>

# 10. Break Down What You Test in Large Systems

Avoid designing tests for the entire system as a single unit.

| Unit | What to test |
| --- | --- |
| Business domain | Business rules, common exceptions, and representative scenarios |
| Application | Groups of screens, permissions, and user flows |
| Screen | Input, displayed content, interactions, and errors |
| Use case | Success conditions, alternative conditions, and exception conditions |
| Business logic | Validation, calculations, saving, and state changes |
| Library without a UI | Preconditions, postconditions, and invariants |
| Batch processing and external integrations | Inputs and outputs, failures, retries, and consistency |

For each unit, link the specification, implementation, and tests.

<div class="page-break"></div>

# 11. A Test Set for Each Unit

Treat tests as project artifacts and maintain their links to related work.

!dot{scale=0.80}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.05, nodesep=0.35, ranksep=0.45];
  node [shape=box, style="rounded,filled", fillcolor="#eef2ff", color="#7c3aed", fontname="Hiragino Sans", fontsize=15, margin="0.12,0.08"];
  edge [color="#333333", arrowsize=0.7];

  Unit [label="Unit"];
  Memo [label="Pre-specification\nnotes"];
  Three [label="Three-document set"];
  Prompt [label="Implementation\nprompt"];
  Code [label="Implementation\ncode"];
  Test [label="Test\ncode"];
  Review [label="Review\nrecord"];

  Unit -> Memo -> Three -> Prompt -> Code -> Test -> Review;
}
```

A traceability matrix shows which tests verify each specification.

<div class="page-break"></div>

# 12. Run and Test in Small Increments

Start by testing a small part of the system.

!dot{scale=0.82}
```dot
digraph G {
  graph [rankdir=LR, bgcolor="transparent", margin=0.05, nodesep=0.45, ranksep=0.5];
  node [shape=box, style="rounded,filled", fillcolor="#eef2ff", color="#7c3aed", fontname="Hiragino Sans", fontsize=17, margin="0.15,0.09"];
  edge [color="#333333", arrowsize=0.75];

  Min [label="Minimal configuration"];
  Build [label="Build"];
  Auto [label="Automated\ntests"];
  Manual [label="Manual\nchecks"];
  Diff [label="Discrepancies with the specification"];
  Next [label="Next unit"];

  Min -> Build -> Auto -> Manual -> Diff -> Next;
  Next -> Build [constraint=false];
}
```

If a test fails, revisit the specification or prompt as well as the code.

<div class="page-break"></div>

# 13. Post-Generation Review and Test Results

Passing tests do not guarantee that the implementation meets the specification.

| Classification | Action |
| --- | --- |
| Meets the specification | Record the requirement as implemented in the traceability matrix |
| Incomplete specification | Return to the pre-specification notes and update them |
| Generation error | Revise the implementation prompt or adjust the unit of generation |
| Unspecified addition | Remove it or update the specification if you formally adopt it |
| Missing implementation | Track it as the next unit to generate |
| Incorrect expected test result | Check the specification before correcting the test |

Use test results to classify discrepancies between the specification and the implementation.

<div class="page-break"></div>

# 14. What to Avoid

Don't leave testing entirely to AI either.

| What to avoid | Why |
| --- | --- |
| Treating AI-generated tests alone as sufficient | AI may have guessed the expected results too |
| Putting expected results into tests without support from the specification | This locks in AI's provisional decisions |
| Verifying business rules solely through UI tests | Gaps in the logic can go unnoticed |
| Skipping boundary values | Conditions prone to failure go untested |
| Fixing test failures solely by changing the code | Discrepancies among the specification, prompt, and tests can persist |

Stop, break the problem down, and return to the specification.

<div class="page-break"></div>

# 15. What This Approach Improves

Classifying tests using the three-document set makes it easier to see what the test suite covers.

| Benefit | How it helps |
| --- | --- |
| Easier to understand the test suite | Tests are grouped by use case, UI, and logic |
| Easier to spot gaps, duplication, and uneven coverage | You can see which specifications the tests verify |
| Clearer decisions about what to automate | Logic, boundary-value, and regression tests can be automated |
| Clearer decisions about what to check manually | People can check appearance, interaction feel, and wording |
| Traceability from specification to code | A traceability matrix links specifications, implementation, and tests |

You can use AI to generate tests that are tied to the specification.

<div class="page-break"></div>

# 16. Summary

Break testing into parts as well.

```text
Classify tests using the three-document set
  Use-case tests, UI tests, logic tests

Separate automated and manual tests
  Automated: validation, calculations, transformations, boundary values
  Manual: appearance, interaction feel, wording, legibility

Use AI to help with testing
  List, generate, and compare
```

People decide what to adopt, assess safety, and remain accountable.
