# App Name — pre-specification notes

Use these notes to gather material before creating the three-document set.
You can wait until later to divide the material into the use-case specification, UI specification, and business-layer specification.

## Purpose

Describe the purpose of the app you want to build.

-

## Users

Identify who will use this app, including their roles and user groups.

-

## App Type

Choose the 1 category that best fits this app.
If the app fits multiple categories, choose 1 primary purpose and describe the other aspects in the notes.
If the right category is unclear at first, make a provisional choice.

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

Describe the information users enter, the data the app handles, and the fields it records.

-

## Input Rules

Describe the rules that must be followed, including input restrictions and business constraints.
Keep implementation constraints such as build compatibility, code generation policies, and portability out of this section. Record them separately in `implementation_constraints.md` if needed.

-

## What to Display

Describe the information, lists, summaries, statuses, and results you want to show users.

-

## User Actions

Describe the actions users take.

-

## States and Processing Flow

Describe UI and data states, how user actions change those states, and how processing proceeds from start to finish.
If the app has no state management, write “None.”

-

## Interaction Details

Complete this section if the app involves complex actions, editing tools, shape or object manipulation, gameplay, dragging, shortcuts, or state transitions.
If this section does not apply, write “None.”

### Actions by State

For each state, describe what happens when users click, drag, double-click, press Enter or Esc, or perform actions with modifier keys.
If actions are likely to conflict, also specify which takes precedence.

| State | Action | Behavior | Priority and notes |
| --- | --- | --- | --- |
|  |  |  |  |

### Interaction Targets

Complete this section if behavior depends on which part of the same object the user clicks.
Examples include endpoints, bend points, midpoints, interiors, boundaries, closing segments, and blank areas.

| Target | Action | Behavior |
| --- | --- | --- |
|  |  |  |

### Reversible and Repeatable Actions and State Transitions

Describe cases where users can return to a previous state or repeat an action, such as when creating, editing, deleting, closing, opening, extending, canceling, using Undo/Redo, or resuming after saving or loading.

-

### Differences Across Operating Systems and Input Devices

Describe any behavior that may differ by operating system or input device, such as shortcuts, modifier keys, right-clicking, touch, or pen input.

-

## Representative Examples and Expected Results

Provide representative examples to check in tests or reviews once the specifications are written.
Be as specific as possible about the inputs, actions, expected display, and expected processing results.

| Example | Inputs and actions | Expected results |
| --- | --- | --- |
|  |  |  |

## Design Guidelines

Describe the intended look and feel, what should be most prominent on screen, and how errors should be displayed.

-

## Out of Scope

List features you will not build and any other areas outside the scope of this effort.

-

## Open Issues

List decisions still pending and anything you want to verify before implementation.
At the end of each open issue, add a 1-line note identifying the section where the decision should be recorded once it is made.

- Open issue: `<decision to make>`. Section to update after the decision: `<section name>`

If you determine there are no open issues, write `- None`.
Once you resolve an open issue, remove it from this list and record the decision in the appropriate section.
