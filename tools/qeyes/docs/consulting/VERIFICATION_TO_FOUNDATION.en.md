---
genpdf:
  format: book
  title: "verification -> foundation Consulting Findings"
  date: 2026-04-22
---

# verification -> foundation Consulting Findings

## Scope

This covers the stage in which verification results and operational issues inform improvements to the project foundation and documentation practices.

## Summary

- AI is well suited to organizing measures to prevent recurrence, identifying where documents need updating, and outlining template improvements.
- People are responsible for turning proposals into operational rules, designing approval workflows, and judging whether the changes can be sustained.
- The scope for automation is moderate. Automation is particularly effective for drafting standardization proposals.

## Inputs

- Verification results documents
- Existing operational rules
- Templates
- Issue records

## Outputs

- List of improvements to the project foundation
- Proposed documentation updates
- Proposed template improvements
- Proposed revisions to operational rules

## Role of AI

- Classify issues by process stage
- Identify potential documentation changes to prevent recurrence
- Draft updates to templates and README files
- Identify areas affected by rule changes

## Role of People

- Decide which proposals to adopt as rules
- Weigh operating costs against expected benefits
- Design procedures to help the team adopt the changes
- Formally approve the updates

## When This Applies

- Issue records and verification results are retained by process stage
- Someone is responsible for incorporating measures to prevent recurrence into templates and rules

## When This Does Not Apply

- Defects are handled by individuals and lessons learned are never shared
- The team mistakenly assumes that documentation updates alone will improve operations

## What Can Be Automated

- Classifying issues and organizing possible causes
- Identifying documents that need updating
- Drafting template improvements
- Identifying the scope of impact of changes

## What Is Difficult to Automate

- Making the final selection of rules that fit how the organization works
- Designing approval workflows and assigning responsibilities
- Adjusting the level of detail so the process can be sustained

## Key Qt-Specific Considerations

- Classifying issues likely to recur because of differences between Qt versions or operating systems
- Defining rules for using `clazy`, `QTest`, and `Squish for Qt`
- Defining practices that limit `Qt Creator MCP server` to local assistance

## Recommended LLMs / When to Use Each

- Models strong at analysis and summarization
  - Use them to classify issues and organize proposed improvements
- Models suited to rigorous review
  - Use them to check the scope of impact and look for omissions
- Low-cost models
  - Use them to iterate on proposed template updates

## Division of Responsibilities Among AI, Existing Automation Tools, and People

- AI
  - Classifies issues, identifies documents that need updating, and drafts improvements
- `clazy` / `QTest` / `Squish for Qt`
  - Provide findings on issues likely to recur and insights from their use in practice
- `Qt Creator MCP server`
  - Provides additional observations from local builds and debugging to inform process improvements
- People
  - Decide which rules to adopt, establish them in practice, and assign responsibilities

## Prompt Design Guidelines

- Provide the issue, cause, countermeasure, and items to update as separate inputs
- Specify the document names and ask the model to list the affected sections
- Ask the model to distinguish immediate actions from permanent fixes
- Ask for a rationale for each proposal that requires a decision on adoption

## Rollout Stages

- PoC
  - Take a single incident through to a template update
- Limited rollout
  - Specify where to record measures to prevent recurrence for each process stage
- Full rollout
  - Keep the prompt library, failure case collection, and Qt-specific review criteria up to date

## KPIs

- Number of recurring defects of the same type
- Time until template updates are incorporated
- Number of deviations from operational rules

## Points to Emphasize in Customer Proposals

- Adopting generative AI can lead to ongoing process improvements beyond the initial rollout
- Improving documentation and templates can raise accuracy over time
- People can focus on operational rules and approvals
