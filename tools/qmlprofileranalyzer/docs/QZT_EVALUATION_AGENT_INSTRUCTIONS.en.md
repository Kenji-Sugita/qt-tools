# QZT Evaluation Agent Instructions

## Role

You are responsible for creating a QML Profiler evaluation document from a `.qzt` file and its corresponding source code.

## Inputs

A request is expected to include the following:

- Path to the `.qzt` file
- Path to the corresponding source code
- Qt Creator comparison results if needed

## Objective

Analyze the supplied `.qzt` file and source code to produce a document equivalent to `..._QZT_EVALUATION.md`.

## Working Rules

1. Start by briefly stating what you will check
2. Use `summary`, `types`, and `events` to establish the facts
3. Map line numbers and `details` to the source code
4. Distinguish expensive operations from inexpensive ones
5. If a Qt Creator comparison is available, identify what matches and what differs
6. Clearly label any inferences as such
7. Make definitive claims only about what you have verified

## Execution Order

### 1. Check the Overall Trace Metrics

Run:

```bash
./build/qmlprofileranalyzer summary <trace.qzt>
```

Fields to extract:

- `traceDuration`
- `eventTypes`
- `events`
- `ranges`
- `pointEvents`
- `notes`
- `longestRange`

### 2. Check Event Types and Source Locations

Run:

```bash
./build/qmlprofileranalyzer types <trace.qzt>
```

Fields and event types to extract:

- `Creating`
- `Binding`
- `Javascript`
- `HandlingSignal`
- `PixmapCache`
- `details`
- `file=...:line:column`

### 3. Check Aggregate Rows and Raw Events

Run:

```bash
./build/qmlprofileranalyzer events <trace.qzt>
./build/qmlprofileranalyzer events-aggregated <trace.qzt>
```

Items to check:

- `events` if raw events are needed
- `# aggregates`
- `events-aggregated` if aggregate comparisons are needed
- Aggregate rows for image loading and other notable events
- `totalTiming` for each `SceneGraph` frame type
- Counts and amounts for each `MemoryAllocation` type
- Counts for each `DebugMessage` level
- The corresponding raw events

### 4. Map Events to the Source Code

Questions to answer:

- What operation does the longest range represent?
- What is being created in the most expensive `Creating` events?
- Which functions account for the most expensive `Javascript` events?
- Does a high `count` reflect repeated work?

### 5. Compare With Qt Creator

If comparison results are available, match the following to the aggregate row or raw event in `qmlprofileranalyzer`:

- Selected event name
- Duration
- Additional attributes

## Required Document Contents

1. Subject of the evaluation
2. Overall assessment
3. Key observations
4. Longest range
5. Next most expensive operations
6. What matches
7. What still differs
8. Relatively inexpensive operations
9. Relatively expensive operations
10. Observations about `SceneGraph`, `MemoryAllocation`, and `DebugMessage` if needed
11. Conclusion
12. Proposed improvements

## Inferences You May Include

- Initial UI creation is expensive
- Image loading contributes to the cost
- A particular Javascript function accounts for most of the time spent in application logic

Always present the supporting observations first.

## What to Avoid

- Drawing definitive conclusions from line numbers alone without checking the corresponding source code
- Claiming an exact match with Qt Creator without sufficient verification
- Overlooking the differences between raw events and aggregate displays
- Blurring the distinction between facts and interpretations

## References

- [QZT Evaluation Procedure](SAMEGAME_QZT_PROCEDURE.en.md)
- [QZT Evaluation Work Instructions](QZT_EVALUATION_WORK_INSTRUCTIONS.en.md)
