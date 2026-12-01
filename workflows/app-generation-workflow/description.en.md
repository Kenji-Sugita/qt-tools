**About This Workflow**

This workflow is a harness that controls AI output through pre-specification
notes, a three-document set, reviews, and implementation prompts instead of letting AI write code freely.

# Motivation

- When asked to write code directly, AI fills in gaps on its own
- When requirements are ambiguous, AI makes provisional decisions on open issues
- Using generated output without reviewing it is risky
- Keeping the specifications, UI, and business rules separate makes them easier to check
- As the project grows, generating everything in one pass becomes impractical
- Decisions that require human judgment need to be distinguished from work that AI can assist with

# Benefits

- Break AI output into intermediate deliverables that can be reviewed
- Make open issues visible
- Feed findings back into the specifications
- Separate implementation from review

# Summary

When I created this workflow, I wasn't thinking of it as an AI harness.
Because letting AI write code freely is risky, I designed the workflow to control AI output in stages
using pre-specification notes, a three-document set, reviews, and implementation prompts. In hindsight,
it could be described as a document-driven AI harness.
