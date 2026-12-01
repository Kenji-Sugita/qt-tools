# Demo Procedure

## Purpose

This document describes the standard procedure for rerunning the `qmlprofileranalyzer` demo and reproducing results like those in `docs/DEMO_OUTPUTS.md` and `docs/DEMO_EVALUATION.md`.

The procedure reproduces the following:

- The minimal demo analysis results
- Trace generation and analysis results for the runtime demo
- The evaluation of the runtime demo’s profiling results

## Prerequisites

### Working Directory

Run the commands below from this directory:

```bash
cd /path/to/qt-tools/tools/qmlprofileranalyzer
```

All relative paths in this document are resolved from this directory.

### Required Commands

- `cmake`
- `qmlprofiler`
- `qml`

Default paths:

- `/usr/local/qt/Qt/6.11.0/macos/bin/qmlprofiler`
- `/usr/local/qt/Qt/6.11.0/macos/bin/qml`

### Environment Dependencies

The runtime demo uses `qml` and `qmlprofiler --attach`. Depending on the environment, it may get stuck waiting for a connection or for a port to start listening.

Points to keep in mind:

- Font warnings may appear
- The runtime demo may fail under sandbox or permission restrictions
- If needed, rerun with elevated privileges to verify that the demo works
- The `qml` runtime may add `default.qml` events to the trace

## Step 1. Build

### configure

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH=/usr/local/qt/Qt/6.11.0/macos
```

### build

```bash
cmake --build build
```

### Verification

The build produces the following executable:

- `build/qmlprofileranalyzer`

## Step 2. Minimal Demo

### 2.1 summary

```bash
./build/qmlprofileranalyzer summary samples/minimal.qtd
```

### 2.2 types

```bash
./build/qmlprofileranalyzer types samples/minimal.qtd
```

### 2.3 notes

```bash
./build/qmlprofileranalyzer notes samples/minimal.qtd
```

### What to Verify in the Minimal Demo

- The analyzer can read `.qtd` / XML
- It can interpret `trace`, `eventData`, `profilerDataModel`, and `noteData`
- It can read `Binding`, `Event`, and `DebugMessage`
- It can read one note

### Expected Observations

- `eventTypes=3`
- `events=3`
- `ranges=1`
- `notes=1`
- The longest range is `root width binding`

Corresponding saved output:

- `docs/DEMO_OUTPUTS.md`

## Step 3. Runtime Demo

### 3.1 Generate the Trace

```bash
scripts/generate_demo_trace.sh
```

Default output path:

- `samples/generated/autotrace.qtd`

### 3.2 summary

```bash
./build/qmlprofileranalyzer summary samples/generated/autotrace.qtd
```

### 3.3 types

```bash
./build/qmlprofileranalyzer types samples/generated/autotrace.qtd | sed -n '1,20p'
```

### What to Verify in the Runtime Demo

- Running QML produces a `.qtd` trace
- `qmlprofileranalyzer` can read the generated trace
- The trace includes `Compiling`, `Creating`, `Binding`, `Javascript`, `MemoryAllocation`,
  `SceneGraph`, `AnimationFrame`, and `DebugMessage`

### Expected Observations

- `eventTypes=26`
- `events=423`
- `ranges=24`
- `pointEvents=399`
- `notes=0`
- The longest range is `AutoTrace.qml:35`
- Additional `default.qml:*` events appear

Corresponding saved output:

- `docs/DEMO_OUTPUTS.md`

## Step 4. Write the Evaluation

Base `docs/DEMO_EVALUATION.md` primarily on the following observations.

### 4.1 Identify the Longest Range

Output to use:

- `summary samples/generated/autotrace.qtd`

Field to inspect:

- `longestRange`

Observed in this run:

- `idx=12`
- `type=AutoTrace.qml:35`
- `duration=508066625`

### 4.2 Locate the Corresponding Line of Code

File to use:

- `samples/qml/AutoTrace.qml`

Line to inspect:

- Line `35`

Observed in this run:

- A `Text` element

### 4.3 Identify Other Operations with High Durations

Output to use:

- `summary samples/generated/autotrace.qtd`
- `events samples/generated/autotrace.qtd` as needed

Items to inspect:

- `per-type`
- High `totalDuration` values
- High `maxDuration` values

Examples from this run:

- `AutoTrace.qml:0`
  - Corresponds to `Compiling`
- `AutoTrace.qml:4`
  - `Window`
- `AutoTrace.qml:17`
  - `Rectangle`
- `AutoTrace.qml:26`
  - `NumberAnimation`
- `AutoTrace.qml:43`
  - `Timer`

### 4.4 Treat Warnings as Environmental Factors

What to look for in the trace generation output:

- Font family alias warnings

Interpretation:

- These warnings suggest that factors beyond the QML logic itself may contribute to the measured workload
- The long duration for `Text` in particular may reflect font handling and initialization for the first render

## Step 5. What to Include in `DEMO_EVALUATION.md`

Include at least the following in the evaluation.

1. Overall assessment
- Whether the demo is lightweight
- Whether many of the events are auxiliary events

2. Main observations
- Longest range
- Other operations with high durations

3. Interpretation
- Whether the trace captures the main events
- Whether any factors make the results difficult to use directly for performance evaluation

4. Assessment by code location
- Low-cost sections
- Relatively costly sections

5. Conclusion
- Whether the demo is sufficient for verifying functionality
- Whether it is sufficient for performance benchmarking

## Known Caveats

### 1. The Runtime Demo Depends on the Environment

- Depending on the environment, `generate_demo_trace.sh` may get stuck waiting
- If the connection fails, check permissions, ports, and sandbox restrictions

### 2. Additional Events from the `qml` Runtime

- The trace may include `Compiling` / `Creating` events for `default.qml`
- As a result, counts may differ from earlier results obtained with `qmlscene`

### 3. Font Warnings

- Font warnings may indicate factors that affect the results for `Text`

### 4. Output Values Vary by Environment

- Durations and event counts may vary somewhat across environments
- Focus on trends in the evaluation

## Related Documents

- `docs/DEMO_OUTPUTS.md`
- `docs/DEMO_EVALUATION.md`
- `samples/README.md`
- `README.md`
