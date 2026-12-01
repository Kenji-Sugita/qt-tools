---
genpdf:
  format: book
  title: "architecture -> design Consulting Findings"
  date: 2026-04-22
---

# architecture -> design Consulting Findings

## Scope

This covers the process of breaking down a high-level design document into a set of detailed design documents.

## Summary

- AI can help turn architectural components into concrete specifications for the UI, rendering, state management, settings, and event handling.
- People decide the interaction specifications and rendering behavior, determine how exceptional cases should be handled, and judge whether the documentation is divided appropriately.
- The scope for automation is moderate. It is particularly effective for splitting design documents and adjusting their level of detail.

## Inputs

- High-level design document
- UI requirements
- Rendering requirements
- Approach to using Qt

## Outputs

- Initial drafts of the detailed design documents
- UI design
- Rendering design
- An organized description of state transitions and settings

## Role of AI

- Expand the responsibilities identified in the high-level design into detailed designs.
- Address screens, interactions, and rendering separately.
- Use a consistent level of design detail suited to the chosen UI technology.
- Identify candidate settings and data to persist.

## Role of People

- Judge whether the design has been divided appropriately, with complete coverage and no unnecessary divisions.
- Check that the interaction specifications produce a consistent user experience.
- Make decisions that minimize platform differences.
- Set a level of detail that is practical for implementation.

## When This Applies

- The high-level design defines the division of responsibilities and the main constraints.
- The issues involving the UI, rendering, settings, and state can be identified.

## When This Does Not Apply

- The high-level design is too abstract to provide a basis for detailed design.
- The process defaults to generic UI design and overlooks Qt-specific constraints.

## What Can Be Automated

- Proposing an outline for the detailed design documents
- Identifying screen and rendering considerations
- Organizing states, events, and settings
- Making cross-references between designs explicit

## What Is Difficult to Automate

- Making final decisions about the look and feel
- Deciding whether to adopt subtle rendering requirements
- Optimizing how design documents are divided for day-to-day use

## Key Qt-Specific Considerations

- Rendering responsibilities and update triggers for the chosen UI technology
- The level of detail needed for interactions such as input events, dragging, and double-clicking
- High DPI, transparency, always-on-top behavior, and platform differences
- Deciding what to persist and what to keep transient

## Recommended LLMs and When to Use Them

- A model that excels at structuring and decomposition
  - Use it to divide the material into detailed design documents.
- A model that excels at describing UIs
  - Use it to specify interactions and organize screen elements.
- A model suited to rigorous review
  - Use it to detect inconsistencies between designs.

## Division of Responsibilities Between AI and Existing Automation

- AI
  - Divides the material into detailed design documents, organizes UI, rendering, and settings considerations, and makes cross-references between designs explicit.
- People
  - Make final decisions about the UI experience, rendering behavior, platform differences, and the level of implementation detail.

## Prompt Design

- Ask the model to expand each responsibility in the high-level design individually.
- Ask it to produce separate sections for the UI, rendering, and settings.
- Ask it to identify what is out of scope for the design.
- Specify the Qt assumptions and prohibitions at the start.

## Adoption Stages

- PoC
  - Use one screen or feature to validate the level of detail.
- Limited rollout
  - Apply the division between UI, rendering, and settings on a real project.
- Full rollout
  - Standardize detailed design templates and review criteria.

## KPIs

- Time to draft the initial detailed design
- Number of inconsistencies flagged between designs
- Number of designs sent back for revision during implementation

## Selling Points for Customer Proposals

- Teams can move quickly from a high-level design to specifications detailed enough to implement.
- Dividing the material into separate documents makes it easier to review.
- People can focus on the quality of the user experience and on validating the design.
