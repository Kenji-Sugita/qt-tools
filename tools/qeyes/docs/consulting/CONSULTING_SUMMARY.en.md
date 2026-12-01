---
genpdf:
  format: book
  title: "Summary of Consulting Findings"
  date: 2026-04-22
---

# Summary of Consulting Findings

## Purpose

Based on `CONSULTING.md`, this summary outlines how to use generative AI at each stage of Qt application development and where people should intervene.

## Scope

- `request -> requirements`
- `requirements -> architecture`
- `architecture -> design`
- `design -> implementation`
- `implementation -> verification`
- `verification -> foundation`

## Overall Summary

- In the early stages, generative AI is effective at structuring documents, suggesting additional points to consider, and flagging potential omissions.
- In the middle stages, generative AI can help map specifications to design elements and break designs down to the appropriate level of detail.
- In the later stages, generative AI can speed up the drafting of code, test considerations, verification procedures, and operational documentation.
- People should set priorities, decide what to adopt, finalize specifications, reach agreement with customers, and make final acceptance decisions.
- Improving accuracy depends on establishing stable input documents, using templates, working one stage at a time, and making review criteria explicit.

## When This Applies

- Each stage has the inputs it needs to proceed.
- The Qt version, modules in use, target operating systems, and build method are clear at the stages that need them.
- Someone is responsible for reviewing and finalizing the generated outputs.
- For maintenance projects, the team can consult existing code, known issues, build logs, and other maintenance information.

## When This Does Not Apply

- Requests or designs are communicated mainly by word of mouth and lack documentation.
- The Qt version or target environment is unclear.
- The workflow assumes that AI output will be adopted without review.
- Confidential data or logs cannot be sent to an external LLM, and no alternative workflow is in place.

## How to Use AI at Each Stage

- `request -> requirements`
  - Use AI primarily to organize requests and identify missing information.
- `requirements -> architecture`
  - Use AI to help translate requirements into responsibilities, components, and boundaries.
- `architecture -> design`
  - Use AI to help turn module responsibilities into UI, rendering, state, and input/output specifications.
- `design -> implementation`
  - Translate the design into an implementation and the necessary test assets in line with the chosen UI technology. Use `Qt AI Assistant`, `GitHub Copilot plugin for Qt Creator`, and `Qt Creator MCP server` to support the implementation cycle.
- `implementation -> verification`
  - Treat identifying what to test, writing test code, and carrying out verification as separate activities. Combine `QTest` for unit-level testing, `Squish for Qt` for GUI regression testing, and `Squish AI Assistant` for maintenance and analysis.
- `verification -> foundation`
  - Use AI to help turn verification results into measures that prevent recurring operational issues, improve documentation, and strengthen the development foundation.

## Common Areas Requiring Human Intervention

- Confirming the intent behind customer requests and business requirements
- Judging feasibility, cost, and priorities
- Assessing whether Qt-specific designs are sound and deciding how to handle platform differences
- Making final decisions on security, quality assurance, and readiness to ship
- Turning practices into organizational rules and establishing them in day-to-day work

## Key Qt-Specific Considerations

- `QObject` parent-child relationships and ownership
- Signal/slot connection lifetimes and boundaries of responsibility
- Thread affinity and event loop constraints
- High DPI, fonts, IMEs, input devices, and OS differences
- Build consistency involving `QSettings`, the resource system, and `moc` / `uic` / `rcc`

## Division of Responsibilities Between AI and Existing Automation

- AI
  - Organizes documents, breaks down designs, drafts code, identifies what to test, and summarizes logs.
- `Qt AI Assistant`
  - Provides official development assistance focused on Qt and QML.
- `GitHub Copilot plugin for Qt Creator`
  - Provides general-purpose code completion in `Qt Creator`.
- `Qt Creator MCP server`
  - Helps with `build`, `run`, `debug`, and inspection of `Issues` in the local `Qt Creator` environment.
  - It is a new feature and currently focuses on basic operations.
  - For now, keep it in a limited supporting role, with the expectation that its capabilities and integrations will expand.
- `QTest`
  - Verifies logic, widgets, and signal/slot behavior primarily at the unit level.
- `Squish for Qt`
  - Covers GUI regression testing and checks scenarios relevant to acceptance testing.
- `Squish AI Assistant`
  - Helps improve Squish scripts, analyze failures, and interpret logs.
- `clazy` / `clang-tidy` / `CTest` / Sanitizers
  - Cover Qt-specific warnings, static analysis, deterministic tests, and runtime checks.
- People
  - Decide what to adopt, handle exceptions, apply quality standards, and decide whether to ship.

## Recommended Approach

- Establish a fixed set of input documents for each stage and specify what information goes to the next stage.
- Split generation and review into stages and keep each generation request manageable.
- Require generated outputs to state their rationale, assumptions, and open issues.
- Have people focus on decisions, exceptions, and approvals.
- Limit `Qt Creator MCP server` to obtaining local build and debug context. Keep CI and remote execution in their existing roles.
- `Qt Creator MCP server` has just been released, so use only its basic capabilities for supplementary tasks for the time being.

## Adoption Stages

- PoC
  - Measure the impact of document generation, implementation generation, and verification assistance on one stage or feature.
- Limited rollout
  - Apply `QTest` or `Squish for Qt` to selected features and establish Qt-specific review criteria in practice.
- Full rollout
  - Standardize templates, prompts, KPIs, review rules, log collection, and Qt Creator workflows.

## KPIs

- Time to produce an initial document draft
- First-attempt build success rate
- Number of findings from `clazy` / `clang-tidy`
- Regeneration rate
- Number of missed test considerations
- Time to analyze GUI regression failures
- Number of critical defects detected before release

## Key Points for Customer Proposals

- Generative AI is suited to partial automation that relies on human judgment. The overall process still requires human involvement.
- Well-defined document templates and disciplined reviews improve repeatability and quality.
- AI can provide consistent support from the earliest stages through the final stages, even in Qt development that involves UI and rendering.
- The benefits include lower effort, fewer omissions, standardized review criteria, and more consistent proposal quality.
