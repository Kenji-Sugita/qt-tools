---
genpdf:
  format: book
  title: "design -> implementation Consulting Findings"
  date: 2026-04-22
---

# design -> implementation Consulting Findings

## Scope

This stage turns detailed design documents into implementation files and build configurations.

## Summary

- AI can help turn design documents into code that follows the chosen approach to UI development.
- People are responsible for implementation quality, appropriate use of libraries, maintainability, and consistency with existing behavior.
- Automation can offer significant gains, but generated code should be reviewed before adoption.

## Inputs

- Detailed design documents
- Existing code
- Existing build configuration
- Qt version in use
- Target operating systems
- List of known defects
- Coding standards
- Implementation guidelines
- Resource management guidelines
- Build guidelines

## Outputs

- Initial source code drafts
- Build definitions
- Resource reference definitions
- `QTest` / Squish scripts added or updated as needed
- List of implementation considerations

## Role of AI

- Map the detailed design to classes, functions, and event handlers
- Generate code scaffolding that follows the chosen approach to UI development
- Draft rendering code as needed
- Add or update unit and GUI tests as needed
- Show how the design maps to the code and explain the mappings

## Role of People

- Review code quality and conformance to the design
- Verify that Qt APIs are used appropriately
- Verify platform differences and behavior in exceptional cases
- Manage refactoring and the scope of changes

## When to Apply

- The detailed design specifies the Qt version, modules in use, and target operating systems
- Existing code and known defects are available for reference
- The build procedure and kit in use are known

## When It Does Not Apply

- Code generation begins before the design is finalized
- The division of responsibilities between existing and newly generated code is unclear

## What Can Be Automated

- Generating class scaffolding
- Drafting event handlers and settings persistence code
- Generating initial build definitions
- Adding or updating `QTest` / Squish scripts as needed
- Creating a traceability table linking the design documents to the code

## What Is Difficult to Automate

- Fine-tuning based on observed runtime behavior
- Making final adjustments to performance and rendering quality
- Optimizing code structure in light of existing coding conventions and project-specific constraints

## Key Qt-Specific Considerations

- `QObject` ownership and parent-child destruction
- Lifetimes of objects involved in signal / slot connections and boundaries between their responsibilities
- Updating the UI while respecting thread affinity
- Rendering responsibilities and update triggers for the chosen UI technology
- `QSettings` keys, compatibility, and the granularity of persisted settings
- Build consistency, including integration with `moc` / `uic` / `rcc`

## Recommended LLMs and When to Use Them

- Models with strong coding capabilities
  - Use them to generate implementation scaffolding and patches
- Models that maintain consistency across long documents
  - Use them to check conformance to the design documents
- Low-cost models
  - Use them to clean up comments or suggest minor changes

## Division of Responsibilities Between AI and Existing Automation Tools

- AI
  - Generate class scaffolding, event handlers, proposed patches, and design-to-code traceability tables
- `Qt AI Assistant`
  - Help suggest and review Qt and QML code, and add or update unit tests and supporting code as needed
- `GitHub Copilot plugin for Qt Creator`
  - Assist with code completion and boilerplate generation in `Qt Creator`
- `Qt Creator MCP server`
  - Call `build`, `run_project`, `debug`, and `list_issues` in the `Qt Creator` context to support the local implementation loop
  - This feature was only recently released, so limit its use to basic IDE operations for now
  - Future improvements are expected to bring more advanced code understanding and IDE integration
- `clazy`
  - Detect Qt-specific anti-patterns and flag API usage issues
- `clang-tidy`
  - Perform general C++ static analysis
- People
  - Decide which APIs to use, assess maintainability, and make final adjustments to behavior in exceptional cases

## Prompt Design Guidelines

- Provide the relevant design sections in separate inputs for each code generation target
- State the required technologies, prohibited technologies, and persistence policy as fixed constraints
- Ask for changes as a diff against the existing code
- Ask for the rationale behind the generated code and a list of aspects it cannot guarantee
- Feed build errors and entries from `Qt Creator`'s `Issues` pane back into the prompt to shorten the correction loop

## Adoption Stages

- PoC
  - Validate the code generation and build correction loop on one feature
- Limited rollout
  - Use `Qt Creator MCP server` with static analysis in a limited part of the project
- Full rollout
  - Standardize design granularity, prompts, analysis rules, and review criteria

## KPIs

- First-attempt build success rate
- Number of iterations required to clear `Qt Creator` `Issues`
- Number of findings from `clazy` / `clang-tidy`
- Number of discrepancies between the design and the implementation

## Selling Points for Customer Proposals

- Significantly reduce initial implementation effort
- Make it easier to trace the design through to the code
- Let people focus on quality assurance and final adjustments
