---
genpdf:
  format: book
  title: "requirements -> architecture Consulting Findings"
  date: 2026-04-22
---

# requirements -> architecture Consulting Findings

## Scope

This stage turns the requirements specification into a high-level design document.

## Summary

- AI can help break requirements down into responsibilities, components, and candidate interfaces.
- People assess whether the architecture is appropriate and make decisions about technology choices, responsibility boundaries, and future extensibility.
- A moderate amount of work can be automated. AI is best used to improve the quality of design decisions.

## Inputs

- Requirements specification
- Structural information about existing code or products
- Existing architecture guidelines
- Qt development constraints

## Outputs

- Initial draft of the high-level design document
- Component list
- Proposed division of responsibilities
- List of technical issues to consider

## Role of AI

- Break requirements down into functional responsibilities
- Organize candidate components and proposed dependencies
- Present multiple architecture options that follow the chosen technology approach, such as `Qt Widgets` / `Qt Quick`
- Suggest additional design considerations for non-functional requirements

## Role of People

- Choose the architecture to adopt
- Finalize responsibility boundaries and dependency directions
- Assess implementation maintainability and whether the complexity is justified
- Adjust the design to account for Qt-specific constraints

## When to Apply

- The requirements specification lays out acceptance criteria and constraints
- The conditions for carrying forward existing assets are understood

## When It Does Not Apply

- Requirements priorities or scope have yet to be finalized
- The team proceeds on the assumption that it will replace the existing architecture without examining it

## What Can Be Automated

- Deriving candidate responsibilities from requirements
- Drafting architecture diagrams and module lists
- Identifying design considerations that have been overlooked
- Organizing comparisons of alternatives

## What Is Difficult to Automate

- Selecting a design that fits the organization's development capabilities
- Defining responsibility boundaries in light of future maintenance arrangements
- Making final decisions about performance and portability trade-offs

## Key Qt-Specific Considerations

- Whether to use `Qt Widgets` or `Qt Quick`, and whether to allow both in the same application
- Ownership and lifetime management centered on `QObject`
- Signal / slot boundaries and how to achieve loose coupling
- Division of responsibilities between the GUI thread and worker threads
- Where to place responsibilities for facilities such as `QSettings` and the Qt resource system

## Recommended LLMs and When to Use Them

- Models with strong reasoning capabilities
  - Use them to break down responsibilities and compare alternatives
- Models that maintain consistency across long documents
  - Use them to check alignment with the requirements
- Low-cost models
  - Use them to describe diagrams and tables in prose or format comparison tables

## Division of Responsibilities Between AI and Existing Automation Tools

- AI
  - Use the requirements to organize candidate responsibilities, architecture options, and comparisons of alternatives
- People
  - Make the final decisions about architecture selection, responsibility boundaries, future maintainability, and how to address Qt constraints

## Prompt Design Guidelines

- Provide the requirements and design template together
- Ask for roles, inputs, outputs, and dependencies in a fixed format
- Provide evaluation criteria before asking for multiple options
- Keep open issues separate from finalized design decisions

## Adoption Stages

- PoC
  - Assess the accuracy of the responsibility breakdown and architecture comparison for one feature
- Limited rollout
  - Compare architecture options and compile review criteria on a project that includes existing assets
- Full rollout
  - Standardize the architecture evaluation template and review criteria

## KPIs

- Time to draft architecture options
- Number of discrepancies with requirements identified in review
- Number of times the selected architecture needs redesign

## Selling Points for Customer Proposals

- Move from requirements to design faster
- Assemble alternatives for comparison quickly
- Let people focus on making design decisions
