# QZT Evaluation Work Instructions

## Purpose

This document provides operational instructions for using
`qmlprofileranalyzer` to prepare an evaluation document when a `.qzt` file and its corresponding source code are available.

Example deliverables:

- `..._QZT_EVALUATION.md`
- `..._QZT_PROCEDURE.md`, if needed

## Required Inputs

Minimum requirements:

1. A `.qzt` file
2. The corresponding source code

Helpful additional inputs:

- Results from inspecting the trace in Qt Creator
- The corresponding `.qml` and `.js` files, and `.cpp` files if needed
- The focus of the evaluation
  - Verifying compatibility
  - Identifying costly operations
  - Checking for differences from Qt Creator

## General Approach

- Start by reading the entire `.qzt` file
- Then use `types` and `events` to relate source locations to what the events represent
- Cross-check against the Qt Creator display if needed
- Finally, document costly and inexpensive operations, your interpretation, and any limitations

## Procedure

### 1. Verify That the Inputs Match

Check the following:

- Whether the `.qzt` file can be read
- Whether the source code comes from the branch or version associated with the `.qzt` file
- Whether file names and line numbers match reasonably closely

### 2. Collect Overall Statistics

```bash
./build/qmlprofileranalyzer summary <trace.qzt>
```

Record the following fields:

- `file format`
- `traceDuration`
- `eventTypes`
- `events`
- `ranges`
- `pointEvents`
- `notes`
- `longestRange`

### 3. Retrieve Event Type Information

```bash
./build/qmlprofileranalyzer types <trace.qzt>
```

Review the following:

- `Creating`
- `Binding`
- `Javascript`
- `HandlingSignal`
- `PixmapCache`
- `details`
- `file=...:line:column`

### 4. Review Raw Events and Aggregate Rows

```bash
./build/qmlprofileranalyzer events <trace.qzt>
./build/qmlprofileranalyzer events-aggregated <trace.qzt>
```

Review the following:

- `events` if you need raw events
- `# aggregates`
- `events-aggregated` if you need to compare aggregates
- Aggregate rows for operations such as image loading
- `SceneGraph` aggregates by frame type
- `MemoryAllocation` summaries by allocation type
- `DebugMessage` summaries by level
- The corresponding raw events

### 5. Map Events to the Source Code

Check the following:

- Which source code the line numbers in `summary` and `types` refer to
- Whether `details` matches what the code does
- Whether costly operations occur in initialization, updates, or application logic

### 6. Compare with Qt Creator

If needed:

- Open the `.qzt` file using `Load QML Trace`
- Select an event and compare the following with the `qmlprofileranalyzer` output:
  - Name
  - Duration
  - Additional attributes

### 7. Write the Evaluation

Include at least the following:

1. Overall assessment
2. Key observations
3. Longest range
4. Next most costly operations
5. Points of agreement with Qt Creator
6. Remaining differences
7. Relatively inexpensive areas
8. Relatively costly areas
9. Observations for `SceneGraph`, `MemoryAllocation`, and `DebugMessage`, if needed
10. Conclusion
11. Suggested improvements

## Recommended Structure for the Evaluation Document

- `Scope`
- `Overall Assessment`
- `Key Observations`
- `Interpretation`
- `Assessment by Code Unit`
- `Conclusion`
- `Suggested Improvements`

## Notes

- If the `.qzt` file and source code come from different versions, the line numbers may no longer map correctly
- Qt Creator and `qmlprofileranalyzer` use different display models
- The evaluator interprets the observations and writes the evaluation manually

## Related Documents

- [QZT Evaluation Procedure](SAMEGAME_QZT_PROCEDURE.en.md)
- [Samegame QZT Evaluation](SAMEGAME_QZT_EVALUATION.en.md)
