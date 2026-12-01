---
genpdf:
  format: book
  title: "Pipeline Success Rate Estimate"
  date: 2026-04-15
---

# Pipeline Success Rate Estimate

In its current state, the document generation chain has a roughly `60%` to `80%` chance of running to completion without a major breakdown.

## Estimates by Stage

- `request -> requirements`
  - `80%` to `90%`
- `requirements -> architecture`
  - Around `80%`
- `architecture -> design`
  - `75%` to `85%`
- `design -> implementation`
  - `50%` to `70%`
- `implementation -> verification`
  - `60%` to `75%`

## Why the Overall Success Rate Is Lower

- Later stages leave more room for interpretation
- The code structure is still underspecified
- Templates for `implementation` and `verification` are not yet in place
- The distinctions between the verification output files are still defined only in broad terms

## How to Improve the Success Rate

- Add a template for `implementation`
- Add templates for `verification`
- Specify the inputs and outputs of each stage more precisely
- Run the pipeline end to end once and fix the points where it gets stuck

## Current Assessment

Upstream document generation generally succeeds, but around `70%` is still a reasonable estimate for overall success through completion of the application.

One end-to-end run followed by fixes should make it relatively easy to bring the success rate into the `80%` range.
