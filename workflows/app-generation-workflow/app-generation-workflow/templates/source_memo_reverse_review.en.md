# App Name — Pre-specification Notes for Reverse-Generation Review

Use this note to collect source material when reconstructing pre-specification notes from an existing implementation, a previously generated three-document set, or code.
When creating notes from a standard requirements `.txt` file, use `source_memo.md` instead of this template.

In reverse generation, behavior inferred from the implementation may differ from what the specification should require.
Record behavior inferred from the current implementation, behavior to adopt as part of the specification, and potential bugs and items to verify in separate sections.

## Reference Sources

List the files, three-document sets, code, and run results you consulted when preparing this note.

-

## Purpose

Describe the purpose of the app under review.
If the purpose inferred from the implementation or three-document set differs from the purpose to adopt in the specification, record each in its corresponding section below.

-

## Users

Describe who uses the app, including their roles and user groups.

-

## App Type

Select the 1 type that best fits this app.
If several types apply, choose 1 primary purpose and record the other characteristics in the notes.
If you cannot classify the app confidently yet, make a provisional selection.

- [ ] Data entry, calculation, and results display app
- [ ] Data management app
- [ ] Viewer app
- [ ] Editor app
- [ ] Conversion tool
- [ ] Game / interactive app
- [ ] Other:

Notes:

-

## User Goals

Describe what users want to accomplish with this app.

-

## Input Fields and Data

Describe what information users enter, what data the app handles, and what fields it records.

-

## Input Rules

Document the applicable rules, input constraints, and business constraints.
During reverse generation, be cautious about treating boundary values and exception handling found in the implementation as definitive rules in this section.
Record behavior that has yet to be confirmed as part of the formal specification under “Behavior Inferred from the Current Implementation” or “Potential Bugs and Items to Verify.”

-

## What to Display

Describe the information, lists, summaries, states, and results to show users.

-

## User Actions

List the actions users perform.

-

## States and Process Flow

Describe screen and data states, how user actions change those states, and how processing proceeds from start to finish.
If the app has no state management, write “None.”

-

## Detailed Interaction Review

Complete this section if the app involves complex actions, editing tools, shape or object manipulation, gameplay, dragging, keyboard shortcuts, or state transitions.
If this section does not apply, write “None.”
During reverse generation, distinguish actions inferred from the current implementation from actions to adopt in the specification.
Record behavior that has yet to be confirmed as part of the formal specification under “Potential Bugs and Items to Verify.”

### Actions by State

For each state, describe what happens when users click, drag, double-click, press Enter or Esc, or perform an action with a modifier key.
If actions may conflict, specify their order of precedence.

| State | Action | Current Behavior | Adoption Decision | Precedence and Notes |
| --- | --- | --- | --- | --- |
|  |  |  |  |  |

### Interaction Targets

Complete this section if clicking different parts of the same object produces different behavior.
Examples include endpoints, bend points, intermediate points, interiors, boundaries, closing segments, and blank areas.

| Target | Action | Current Behavior | Adoption Decision |
| --- | --- | --- | --- |
|  |  |  |  |

### Reversible Actions and State Transitions

Complete this section when users can return to a previous state or perform an action again. Cover applicable cases such as creating, editing, deleting, closing, opening, extending, canceling, undoing or redoing, and resuming after saving or loading.

-

### OS and Input Device Differences

Complete this section if behavior may vary by OS or input device, such as with keyboard shortcuts, modifier keys, right-clicking, touch, or pen input.

-

## Representative Examples and Expected Results

List representative examples to verify through testing or review after the specification is written.
During reverse generation, also identify the rule behind each expected result so you can check whether that result follows from the input or processing rules.

| Example | Inputs and Actions | Expected Result | Supporting Rule | Status |
| --- | --- | --- | --- | --- |
|  |  |  |  |  |

Use status values such as `Adopted`, `Needs Verification`, `Potential Bug`, or `Inconsistency`.

## Design Guidelines

Describe the intended look and feel, what to prioritize on screen, and how to display errors.

-

## Out of Scope

List features that will not be built and areas outside the scope of this effort.

-

## Behavior Inferred from the Current Implementation

Describe the behavior you can infer from the existing implementation, the previously generated three-document set, and run results.
The behaviors recorded here are provisional until confirmed as part of the formal specification.

-

## Behavior to Adopt in the Specification

Record behavior that a person has reviewed and approved for inclusion in the formal specification.
Move behavior inferred from the current implementation into this section only after it has been approved for adoption.

-

## Potential Bugs and Items to Verify

Review behavior inferred from the implementation, representative examples, and statements in the three-document set. Record anything that seems questionable as a specification requirement, uses an unexpected boundary value, or conflicts with another section.

-

## Boundary Value Checks

List boundary values where specification errors are likely to arise.
For any item that does not apply, write “None.”
The table below gives examples of what to check. Use only the entries relevant to the app under review.
Add rows for any boundary values specific to the app.

| Check | Current Behavior | Adoption Decision | Notes |
| --- | --- | --- | --- |
| 0 |  |  |  |
| 1 |  |  |  |
| Empty string |  |  |  |
| Negative numbers |  |  |  |
| Minimum value |  |  |  |
| Maximum value |  |  |  |
| Date boundaries |  |  |  |
| Quantity and monetary amount boundaries |  |  |  |
| Age and duration boundaries |  |  |  |
| Value exactly at the upper limit |  |  |  |
| Rounding |  |  |  |
| Other |  |  |  |

## Open Issues

Record decisions still pending and anything you want to verify before implementation.
At the end of each open issue, add 1 line naming the section where the decision should be recorded once it is made.

- Open issue: `<decision to make>`. Section to update after the decision: `<section name>`

If you determine there are no open issues, write `- None`.
Once you resolve an open issue, remove it from this list and record the decision in the appropriate section.
