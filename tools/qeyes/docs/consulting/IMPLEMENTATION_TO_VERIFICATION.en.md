---
genpdf:
  format: book
  font_size: 8pt
  title: "implementation -> verification Consulting Findings"
  date: 2026-04-22
---

# implementation -> verification Consulting Findings

## Scope

This stage uses implementation deliverables and test assets to prepare verification documentation and define what to check.

## Summary

- AI can help identify what to test, how to verify it, and which error cases to cover based on the implementation.
- People are responsible for quality criteria, acceptance decisions, verification on actual hardware, and failure triage.
- Much of the work can be automated, but people retain responsibility for confirming verification results and deciding whether to ship.

## Inputs

- Implementation deliverables
- Detailed design documents
- Requirements specification
- Test considerations and acceptance criteria
- Existing `QTest` / Squish scripts or scripts added or updated during implementation
- Verification templates
- List of known defects
- Build logs
- Runtime logs

## Outputs

- Verification checklist
- Draft test procedures
- List of gaps that require additional test code
- List of potential defects
- Draft verification results document

## Role of AI

- Compare the implementation with the design and create a checklist
- List checks for normal cases, error cases, and boundary values
- Organize operating steps into reproducible procedures
- Draw up a comprehensive list of checks to perform when a test fails

## Role of People

- Determine importance and priority
- Verify actual behavior
- Confirm whether defects can be reproduced and isolate their causes
- Make the final acceptance decision

## When to Apply

- Implementation deliverables and deviations from the design are traceable
- The runtime environments and target operating systems are available
- Someone is responsible for maintaining tests or making quality decisions

## When It Does Not Apply

- There is no environment for verification on actual hardware, and acceptance decisions rely solely on logs
- Regression automation begins before the GUI scenarios are finalized

## What Can Be Automated

- Identifying what to test
- Drafting test procedures
- Organizing regression checks based on changes to the implementation
- Formatting verification results documents

## What Is Difficult to Automate

- Assessing defects that depend on the hardware or environment
- Making final quality judgments about look and feel
- Signing off on the adequacy of defect fixes

## Key Qt-Specific Considerations

- Rendering differences across Windows, macOS, and Linux
- High DPI, font differences, text clipping, and IMEs
- Focus transitions, differences between input devices, and multiple displays
- Repaint timing, flicker, and transparency
- Saving settings with `QSettings` and restoring them after a restart
- Timing differences in signal / slot interactions and event-driven processing

## Recommended LLMs and When to Use Them

- Models with strong review capabilities
  - Use them to identify what to test and check that coverage is comprehensive
- Models that handle long documents well
  - Use them to compare the design with the implementation
- Low-cost models
  - Use them to format procedures and prepare documentation

## Division of Responsibilities Between AI and Existing Automation Tools

- AI
  - Identify what to test, draft procedures, summarize failure logs, and document the conditions needed to reproduce failures
- `GitHub Copilot plugin for Qt Creator`
  - Provide code completion for tests and supporting code
  - The validity of the test checks themselves still requires review
- `QTest`
  - Perform unit-level checks of logic, widgets, and signal / slot behavior
- `Squish for Qt`
  - Run GUI regression tests and acceptance-oriented checks of settings dialogs and user workflows
- `Squish AI Assistant`
  - Help improve Squish scripts, analyze failures, and interpret runner / server logs
- `Qt Creator MCP server`
  - Support local reproduction and triage through `build`, `debug`, and `list_issues`
  - Use it in a supporting role for now, since the server is new and primarily offers basic functionality
  - It could become more valuable for triage as it gains access to more context and can operate on more targets
- `CTest` / Sanitizers
  - Provide deterministic test execution and detect runtime errors
- People
  - Select critical scenarios, verify behavior on actual hardware, and make acceptance decisions

## Prompt Design Guidelines

- Provide the requirements, design, and implementation changes together
- Ask for separate checks for normal cases, error cases, and boundary values
- Ask for a dedicated section for items that require the tester's judgment
- Always require a record of unverified items
- Feed Squish failure logs and entries from `Qt Creator`'s `Issues` pane back into the prompt and ask for separate lists of possible causes and additional checks

## Testing Across Stages

- `design`
  - Define what to test, the acceptance criteria, and critical scenarios
- `implementation`
  - Add or update test code, such as `QTest` or Squish scripts
- `verification`
  - Use the implementation deliverables and test assets prepared during implementation to run tests, record results, file defects, and make acceptance decisions

## Adoption Stages

- PoC
  - Automate one small unit-level check with `QTest` and one key GUI scenario with `Squish for Qt`
- Limited rollout
  - Trial the maintenance workflow with `Squish AI Assistant` and log analysis
- Full rollout
  - Standardize the division of responsibilities among `QTest`, `Squish for Qt`, `Qt Creator MCP server`, and CI

## KPIs

- Number of missed test checks
- Time spent analyzing GUI regression failures
- `Squish` script maintenance time
- Number of defects caused by OS differences
- Percentage of defects that cannot be reproduced

## Selling Points for Customer Proposals

- Reduce gaps in test coverage
- Make it easier to keep verification aligned with implementation changes
- Let people focus on critical checks and acceptance decisions
