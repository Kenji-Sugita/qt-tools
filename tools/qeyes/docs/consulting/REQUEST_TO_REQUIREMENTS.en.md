---
genpdf:
  format: book
  title: "request -> requirements Consulting Findings"
  date: 2026-04-22
---

# request -> requirements Consulting Findings

## Scope

This stage turns a request document into a requirements specification.

## Summary

- AI is well suited to structuring requests, extracting candidate requirements, and identifying ambiguities.
- People decide which requirements to adopt, set priorities, confirm details with the customer, and finalize acceptance criteria.
- Much of the work can be automated, but people remain responsible for confirming the customer's intent.

## Inputs

- `REQUEST.md`
- Notes on requests
- Customer constraints
- Existing templates
- Background information on existing products and code

## Outputs

- Initial draft of the requirements specification
- List of missing information
- List of clarification questions
- List of assumptions

## Role of AI

- Organize requests into functional requirements, non-functional requirements, constraints, and out-of-scope items
- Turn ambiguous wording into proposed clarification questions
- List potential gaps in the requirements by category
- Format the requirements to match the template

## Role of People

- Decide which requirements to adopt
- Confirm items that require customer agreement
- Set priorities and decide how to phase the rollout
- Finalize acceptance criteria

## When to Apply

- Requests and constraints are documented
- The team knows what existing assets are available and how they can be reused
- Someone is responsible for finalizing the requirements

## When It Does Not Apply

- Requests are fragmentary and the underlying assumptions are still unclear
- The plan is to finalize requirements without confirming them with the customer

## What Can Be Automated

- Structuring request documents
- Classifying candidate requirements
- Suggesting common non-functional requirements to consider
- Drafting questions about unclear points

## What Is Difficult to Automate

- Setting priorities in light of the customer's internal circumstances
- Deciding which requirements to cut given the budget and deadline
- Finalizing wording that affects contracts or the division of responsibilities

## Key Qt-Specific Considerations

- Whether the target uses `Qt Widgets` or `Qt Quick`
- Target operating systems and distribution method
- Availability of existing UI assets and any need for compatibility with existing settings

## Division of Responsibilities Between AI and Existing Automation Tools

- AI
  - Organize requests, draft clarification questions, and classify requirements
- People
  - Obtain customer agreement, set priorities, and finalize the scope

## Recommended LLMs and When to Use Them

- Models that excel at organizing long documents
  - Use them to structure requests and extract key points
- Models with strong review capabilities
  - Use them to identify potential gaps and detect contradictions
- Low-cost models
  - Use them for repeated rewording and drafting many clarification questions

## Prompt Design Guidelines

- Provide the source document and template together
- Specify fixed headings for the required outputs
- Require explicit labels wherever the model fills in gaps based on assumptions
- Ask for the requirements and the items that need confirmation in separate sections

## Adoption Stages

- PoC
  - Use one existing request document to validate the level of detail in the resulting requirements
- Limited rollout
  - Include a workflow for clarifying questions with the customer
- Full rollout
  - Standardize the requirements template and review criteria

## KPIs

- Time to produce the first requirements draft
- Rate at which clarification questions recur
- Number of major omissions found in requirements reviews

## Selling Points for Customer Proposals

- Significantly speed up the initial work of organizing requirements
- Identify potential gaps early
- Let people focus on reaching agreement with the customer and making decisions
