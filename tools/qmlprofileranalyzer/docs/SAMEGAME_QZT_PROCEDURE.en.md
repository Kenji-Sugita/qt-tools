# QZT Evaluation Procedure

## Purpose

This document describes the standard procedure for producing an analysis like `docs/SAMEGAME_QZT_EVALUATION.en.md` when you have a `.qzt` file and the source code for the application it traced.

Use this procedure to reproduce the following:

- Overall statistics for the `.qzt` file
- A comparison of Qt Creator and `qmlprofileranalyzer`
- An assessment of which operations are expensive or inexpensive, based on the corresponding source code

The procedure applies to `.qzt` traces in general and uses `samegame.qzt` as a worked example.

## Prerequisites

### Working Directory

Run the commands below from the following directory.

```bash
cd /path/to/qt-tools/tools/qmlprofileranalyzer
```

### Required Inputs

You need at least two inputs:

1. A `.qzt` file
2. The source code for the application recorded in the `.qzt` file

General requirements:

- The source code must be from the same codebase and revision lineage as the code recorded in the `.qzt` file.
- Line numbers and filenames should closely match those in the trace.

Example inputs:

- [samegame.qzt](../tests/data/samegame.qzt)
- [samegame.qml](https://github.com/qt/qtdeclarative/blob/v6.10.2/examples/quick/tutorials/samegame/samegame3/samegame.qml)
- [samegame.js](https://github.com/qt/qtdeclarative/blob/v6.10.2/examples/quick/tutorials/samegame/samegame3/samegame.js)
- [Block.qml](https://github.com/qt/qtdeclarative/blob/v6.10.2/examples/quick/tutorials/samegame/samegame3/Block.qml)
- [Button.qml](https://github.com/qt/qtdeclarative/blob/v6.10.2/examples/quick/tutorials/samegame/samegame3/Button.qml)

### Required Tools

- `cmake`
- `qmlprofileranalyzer`
- `Qt Creator`, if needed

### Build

If you have yet to build `qmlprofileranalyzer`, run the following commands.

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH=/usr/local/qt/Qt/6.11.0/macos
cmake --build build
```

The build produces the following executable:

- `build/qmlprofileranalyzer`

## Step 1. Review Overall `.qzt` Statistics

```bash
./build/qmlprofileranalyzer summary <trace.qzt>
```

Review these fields:

- `file format`
- `traceDuration`
- `eventTypes`
- `events`
- `ranges`
- `pointEvents`
- `notes`
- `longestRange`
- `per-type`

Example observations from this trace:

- `file format: qzt/binary`
- `traceDuration: 20455310588`
- `eventTypes=126`
- `events=10097`
- `ranges=7433`
- `pointEvents=2664`
- `notes=0`
- `longestRange: idx=26 type=samegame.qml:65 duration=86627292`

These fields show:

- The overall size of the trace
- The ratio of ranges to point events
- Where to start investigating the most expensive operation
- Which entries in `per-type` to review later

## Step 2. Map Event Type Information to Source Locations

```bash
./build/qmlprofileranalyzer types <trace.qzt>
```

Typical entries to review include:

- `type=Creating`
- `type=Binding`
- `type=Javascript`
- `type=HandlingSignal`
- `type=PixmapCache`
- `details=...`
- `file=...:line:column`

The entries to focus on in a `.qzt` trace depend on the application being traced.

Examples from samegame:

- `samegame.qml:8`
- `samegame.qml:19`
- `samegame.qml:46`
- `samegame.qml:65`
- `samegame.js:33`
- `samegame.js:65`
- `samegame.js:82`
- `samegame.js:110`
- `Block.qml:16`
- `Button.qml:35`

Use the line numbers and `details` values to locate the corresponding source code.

## Step 3. Review High-Level Aggregates in the `events-aggregated` Output

```bash
./build/qmlprofileranalyzer events-aggregated <trace.qzt> | sed -n '1,24p'
```

If the `.qzt` file contains events eligible for aggregation, verify that `# aggregates` appears at the top of the output.
For traces without image loading, scene graph activity, or memory allocations, treat this section as reference material.

Example observations from this trace:

```text
# aggregates
4670477111  aggregate=PixmapCacheLoad  type=background.jpg:0  duration=18490692  file=background.jpg  width=909 height=600
7963661406  aggregate=PixmapCacheLoad  type=redStone.png:0  duration=211723  file=redStone.png  width=40 height=40
7963989359  aggregate=PixmapCacheLoad  type=blueStone.png:0  duration=99380  file=blueStone.png  width=40 height=40
7964621528  aggregate=PixmapCacheLoad  type=greenStone.png:0  duration=113709  file=greenStone.png  width=40 height=40
```

The aggregates generally provide:

- Start timestamps for image-loading events
- Time taken to finish loading
- Filenames
- Width and height
- `totalTiming` for each `SceneGraph` frame type
- Counts and cumulative amounts for each `MemoryAllocation` type

In samegame, the `background.jpg` row corresponds to the `Image Loaded` entry shown in Qt Creator.

## Step 4. Compare with Qt Creator

To open a `.qzt` file in Qt Creator, use `Load QML Trace`.

Typical fields to review include:

- Name of the selected event
- Filename
- Duration
- Additional information as needed, such as width and height, text, or amount

Example from samegame:

- `Image Loaded`
- `File: background.jpg`
- `Width: 909 px`
- `Height: 600 px`
- `Duration: 18.5 ms`

For samegame, the corresponding raw events and aggregate row in `qmlprofileranalyzer` are:

- `4670477111  idx=79  type=background.jpg:0`
  - `cacheEventType=3`
- `4688967803  idx=80  type=background.jpg:0  height=600 width=909`
  - `cacheEventType=0`
- `4688967803  idx=81  type=background.jpg:0`
  - `cacheEventType=4`
- `4670477111  aggregate=PixmapCacheLoad  type=background.jpg:0  duration=18490692  file=background.jpg  width=909 height=600`

Check whether:

- The event names and meanings match
- The filenames match
- The durations are approximately the same
- The width and height or other attributes match, where relevant

## Step 5. Identify Expensive Operations

Review the `per-type` section of `summary` for large `totalDuration` and `maxDuration` values.

Typical entries to look for include:

- The highest `maxDuration`
- High `totalDuration` values
- `Javascript` entries with a high `count` and a high total duration
- Recurring `Binding` entries
- `Creating` entries concentrated at initialization

Example observations from samegame:

- `samegame.qml:65`
  - `Creating`
  - `QtQuick/Text`
  - `maxDuration=86627292`
- `samegame.qml:8`
  - `Creating`
  - `QtQuick/Rectangle`
  - `totalDuration=30315700`
- `samegame.qml:46`
  - `Creating`
  - `Dialog.qml`
  - `totalDuration=30056009`
- `Dialog.qml:7`
  - `Creating`
  - `QtQuick/Rectangle`
  - `totalDuration=30041217`
- `Dialog.qml:23`
  - `Creating`
  - `QtQuick/Text`
  - `totalDuration=30008406`
- `samegame.js:33`
  - `Javascript`
  - `createBlock`
  - `count=204`
  - `totalDuration=16898553`

General interpretation:

- High `Creating` durations reflect the cost of creating the initial UI
- Frequent `Javascript` events reflect game logic or update operations
- A high `count` indicates a repeated operation

## Step 6. Identify Inexpensive Operations

Look for entries in `per-type` with a short duration per occurrence, even if they occur multiple times.

Example observations from samegame:

- `samegame.js:65`
  - `handleClick`
  - `count=9`
  - `totalDuration=2376956`
- `samegame.js:110`
  - `shuffleDown`
  - `count=9`
  - `totalDuration=1197271`
- `Block.qml:16`
  - Binding and JavaScript events for `source`
  - Many occurrences, each with a short duration

## Step 7. Map the Findings to Source Code

Locate the line numbers identified in the analysis in the application's source code.

Typical files to review include:

- The main QML file
- Related QML components
- Related JavaScript files
- C++ startup code, if needed

Files for samegame:

- [samegame.qml](https://github.com/qt/qtdeclarative/blob/v6.10.2/examples/quick/tutorials/samegame/samegame3/samegame.qml)
- [samegame.js](https://github.com/qt/qtdeclarative/blob/v6.10.2/examples/quick/tutorials/samegame/samegame3/samegame.js)
- [Block.qml](https://github.com/qt/qtdeclarative/blob/v6.10.2/examples/quick/tutorials/samegame/samegame3/Block.qml)
- [Button.qml](https://github.com/qt/qtdeclarative/blob/v6.10.2/examples/quick/tutorials/samegame/samegame3/Button.qml)

Example source mappings:

- `samegame.qml:65`
  - Creation of a `Text` item
- `samegame.qml:19`
  - Background `Image`
- `samegame.qml:46`
  - Creation of `Dialog.qml`
- `samegame.js:33`
  - `createBlock`
- `samegame.js:82`
  - `floodFill`
- `samegame.js:110`
  - `shuffleDown`
- `Block.qml:16`
  - `source` binding

## Step 8. Write the Evaluation

Include at least the following in the evaluation.

1. Overall assessment
- Whether the `.qzt` file can be read successfully
- Whether the results can be compared with Qt Creator

2. Key observations
- Overall trace size
- Longest range
- The next most expensive operations
- A representative `PixmapCache` example

3. Interpretation
- Whether initial UI creation or game logic is more expensive
- Where the results agree with Qt Creator
- Where the results still differ

4. Assessment by source location
- Relatively inexpensive operations
- Relatively expensive operations

5. Conclusion
- Whether the `.qzt` reader behaves as expected
- How useful the trace is as a sample for comparison with Qt Creator

[SAMEGAME_QZT_EVALUATION.en.md](SAMEGAME_QZT_EVALUATION.en.md) contains the worked evaluation for samegame.

## Known Caveats

### 1. The Source Code Must Match the `.qzt` Trace

- Using samegame source code with different line numbers makes the source locations in the evaluation inaccurate.
- More generally, using a different version of the source code leads to mismatches.
- The samegame reference for this evaluation is `Qt-6.10.2/quick/tutorials/samegame/samegame3`.

### 2. Qt Creator and `qmlprofileranalyzer` Present Events Differently

- Qt Creator presents events as high-level aggregates.
- `qmlprofileranalyzer` primarily outputs raw events.
- The tool adds aggregate rows only for `PixmapCache` to make comparison easier.

### 3. The Evaluation Is Written Manually

The procedure calls for reviewing and summarizing the following:

- `summary` output
- `types` output
- `events` output
- Observations from Qt Creator
- Mappings to source code

## Related Documents

- [SAMEGAME_QZT_EVALUATION.en.md](SAMEGAME_QZT_EVALUATION.en.md)
- [STATUS.md](STATUS.md)
- [README.en.md](../README.en.md)
