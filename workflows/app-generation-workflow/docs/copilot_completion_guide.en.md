---
genpdf:
  format: book
  title: "Guide to GitHub Copilot Code Completion"
  subtitle: "Supporting Human-Written Code in an AI Workflow"
  author: SRA, Inc.
  version: 0.1.0
  date: 2026-05-29
  font_size: 12pt
  page_numbers: true
  copyright: 2026 SRA, Inc. All rights reserved.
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

<style>
@media print { table { break-inside: avoid; } }
</style>

# Guide to GitHub Copilot Code Completion

This document explains where to use GitHub Copilot code completion in an AI-assisted application generation workflow.

In this workflow, AI produces intermediate deliverables such as pre-specification notes, the three-document set, implementation prompts, and test considerations.
People respond to review findings, make final decisions, write the code that AI does not generate, and make detailed implementation fixes.

GitHub Copilot supports the implementation work that people do.
People make specification decisions and use Copilot to turn those decisions into code quickly, in line with the surrounding code.

## 1. Overview

The AI workflow and GitHub Copilot serve distinct roles.

| Role | Who does the work | What they do |
| --- | --- | --- |
| Specification | AI and people | Organize requirements and create the pre-specification notes and three-document set |
| Review | AI and people | Identify contradictions, open issues, assumptions, and gaps in the implementation |
| Decision-making | People | Decide which specification proposals to adopt, respond to review findings, and make business decisions |
| Code completion | Copilot and people | Implement fixes and fill in missing code as directed by people |
| Verification | AI and people | Run tests, review the code, and check it against the specifications |

The workflow follows this sequence.

```text
Pre-specification notes
  -> Three-document set
  -> Implementation prompt
  -> AI-generated code
  -> Review
  -> A person decides how to make the fixes
  -> Implement the fixes with Copilot code completion
  -> Verify the changes through testing and another review
```

Copilot is used primarily after a person decides how to make the fixes.

## 2. Basic Principles

Specification decisions stay with people.
Copilot helps write code based on established specifications, responses to review findings, test considerations, and patterns in the existing code.

Follow these principles when using Copilot.

- Make specification decisions yourself.
- Decide which review findings to act on.
- Treat Copilot completions as suggestions.
- Always read the completed code.
- Check the code against the specifications, the three-document set, and the tests.
- If a completion gets too large, break it into smaller pieces and check each one.

Copilot infers context from the file being edited, nearby code, comments, function names, and test names.
A short comment or a descriptive function name can help Copilot suggest code that better matches your intent.

## 3. Addressing Review Findings

Once a person decides how to address a review finding, use Copilot to help implement the fix.

| Type of finding | Task for Copilot | What to verify |
| --- | --- | --- |
| Missing boundary checks | Add checks for lower and upper limits, 0, and empty values | Do the conditions match the specification? |
| Insufficient input validation | Add validation functions or error messages | Are the error conditions and messages correct? |
| Missing state transitions | Add updates to button, screen, or internal state | Is the previous state restored wherever required? |
| Weak error handling | Add exception handling, return value checks, or logging | Are any errors silently swallowed? |
| Insufficient tests | Add test cases that follow the existing format | Can the tests actually catch the issue raised in the review? |

When responding to review findings, people determine what the fix should accomplish.
Use completion only after deciding which condition to add or how the behavior should change.

## 4. Writing Code That AI Does Not Generate

AI-generated code may still contain unimplemented sections, TODOs, or project-specific wiring that needs to be added.
People implement these parts after examining the surrounding code.

Copilot is well suited to the following tasks.

- Write the bodies of unimplemented functions.
- Complete TODOs using existing patterns.
- Write Qt signal/slot connections.
- Connect UI components to data models.
- Update state after screen transitions.
- Write routine code for saving, loading, and initialization.

Leave a TODO unimplemented if its intended behavior is still undecided in the specification.
First, return to the pre-specification notes or the three-document set and treat it as an open issue.

## 5. Implementing Routine UI Code

UI development with Qt and similar frameworks involves a lot of routine code.
Copilot can often complete this code in the style of the surrounding implementation.

| Area | Suitable tasks for completion |
| --- | --- |
| Widget initialization | Set up input fields, buttons, labels, and tables |
| Layout | Add components that fit the existing layout |
| Display updates | Reflect model values on screen |
| Input retrieval | Read values from UI components |
| Enabled and disabled states | Enable or disable components based on application state |
| Messages | Display input errors, completion notices, and confirmation prompts |

When implementing the UI, check both its appearance and the results of user actions against the specification.
If completion adds UI components, check that the UI specification covers every added component and action.

## 6. Implementing Business Rules

Use Copilot for business rules such as calculations, validation, and state changes only once the specifications are finalized.

Copilot is well suited to the following tasks.

- Implement finalized formulas in code.
- Implement upper and lower limits, rounding rules, and digit-count limits.
- List the conditions that cause input errors.
- Build result objects.
- Follow the structure of existing Validator or Service code.

Copilot can suggest plausible but incorrect implementations of business rules.
Always verify rounding, handling of fractional amounts, negative numbers, cases with 0 records, empty values, date boundaries, currencies, and unit conversions.

## 7. Writing Test Code

Copilot is well suited to adding test cases that follow the format of existing tests.
The three-document set makes it easier to classify the tests.

| three-document set | Test category | Task for Copilot |
| --- | --- | --- |
| Use-case specification | Scenario tests | Add tests for normal scenarios, error scenarios, and representative flows |
| UI specification | UI tests and manual verification | Add code that checks inputs, what the UI displays, and button states |
| Business-layer specification | Logic tests | Add tests for boundary values, calculations, validation, and state changes |

Copilot can help with the following test code tasks.

- Create skeletons for tests of normal scenarios.
- Add tests for error scenarios.
- Parameterize boundary-value tests.
- Create mocks and stubs that follow existing patterns.
- Add regression tests for issues raised during review.

For each completed test, check the test name, input values, and expected values.
A test that locks in an expected value that conflicts with the specification can preserve a bug.

## 8. Refactoring

Fixes made after review may benefit from a little code cleanup.
Copilot can help with mechanical refactoring that follows existing patterns.

Copilot is well suited to the following tasks.

- Break up a long function into smaller functions.
- Move duplicate condition checks into a shared function.
- Rename variables to follow existing naming conventions.
- Add a new class that follows the structure of similar classes.
- Complete include or import statements.

Specification changes can easily slip into a refactoring.
Reject any Copilot suggestion that changes behavior.
Check that the tests verify the same behavior before and after the refactoring.

## 9. Writing Documentation

Copilot can also help write short explanations that accompany code.

Copilot is well suited to the following tasks.

- Write function comments.
- Document how review findings were addressed.
- Explain what a test case is intended to verify.
- Briefly explain constraints.
- Add to a README or development notes.

Keep specification decisions with people when using Copilot to write documentation.
Check the suggested explanations against the specifications and implementation.

## 10. Decisions to Keep with People

Keep the following tasks with people.

| Task | Reason |
| --- | --- |
| Making specification decisions | Copilot may infer a plausible specification from the surrounding code |
| Deciding whether to act on review findings | A person must decide whether to accept a finding |
| Resolving open issues | Filling open issues in with completions turns provisional choices into specifications |
| Making security decisions | Assessing security requires context and accountability |
| Interpreting business rules | Business rules require knowledge beyond what the code contains |
| Judging whether testing is sufficient | Test sufficiency depends on the specifications and risks |

Copilot can provide powerful code completion. People make the decisions.
People are responsible for deciding which suggestions to accept.

## 11. Recommended Workflow

Use Copilot in the following sequence.

1. Read the three-document set and the review findings.
2. Decide how to make the fixes.
3. Define a small scope for the change.
4. Make your intent explicit in function names, comments, and test names.
5. Get a completion from Copilot.
6. Read the suggested code.
7. Check it against the specifications, tests, and review findings.
8. Have AI review the diff if needed.
9. Run the tests.

If a Copilot completion gets too large, break the work down by function, condition, or test case.
Generating and checking small pieces makes mistakes easier to spot.

## 12. Common Mistakes

| Mistake | What happens | How to prevent it |
| --- | --- | --- |
| Accepting completions as-is | The code can include conditions or operations outside the specification | Always check the code against the specification |
| Using completion before the specification is finalized | Unresolved decisions get embedded in the code | Resolve open issues first |
| Accepting a large completion all at once | The change becomes harder to review | Use completion in small increments |
| Making fixes without tests | You cannot verify that the changes are correct | Add regression tests |
| Letting Copilot make business decisions | The implementation can look plausible while getting the rules wrong | Have people make the decisions |

## 13. Summary

GitHub Copilot is a code completion tool that helps people write code faster within the AI workflow.

Use the pre-specification notes and the three-document set to define what to build, and use the review to decide what to fix.
Then use Copilot to help implement the fixes people have decided on, and verify the changes through testing and review.

The following division of responsibilities matters.

```text
AI helps write specifications, transform work products, and identify what to review.
People decide what to accept, exercise judgment, and take responsibility.
Copilot helps turn people's decisions into code.
```

This division of responsibilities makes it easier to use Copilot's code completion while reducing premature specification decisions and missed issues during review.
