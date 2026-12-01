# Executable Demo Procedure

## Purpose

This document describes the standard procedure for generating a trace with the `localizedclockdemo` executable and reproducing results like those in `docs/EXECUTABLE_DEMO_OUTPUTS.md` and `docs/EXECUTABLE_DEMO_EVALUATION.md`.

## Prerequisites

### Working Directory

Run the commands below from this directory:

```bash
cd /path/to/qt-tools/tools/qmlprofileranalyzer
```

### Required Commands

- `cmake`
- `qmlprofiler`
- `build/localizedclockdemo`

### Runtime Requirements and Behavior

- `localizedclockdemo` is an executable demo built with `QGuiApplication + QQmlApplicationEngine`
- `localizedclockdemo` exits automatically after about 15 seconds
- Launch it with `-qmljsdebugger=...` and capture the trace with `qmlprofiler --attach`
- Attaching may fail under sandbox or permission restrictions
- Run outside the sandbox if necessary

## Step 1. Build

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH=/usr/local/qt/Qt/6.11.0/macos
cmake --build build
```

The build produces the following executables:

- `build/qmlprofileranalyzer`
- `build/localizedclockdemo`

## Step 2. Generate the Trace

```bash
scripts/generate_executable_demo_trace.sh
```

Default output path and approximate completion time:

- `samples/generated/localizedclockdemo.qtd`
- About 15 seconds

## Step 3. Analyze the Trace

### summary

```bash
./build/qmlprofileranalyzer summary samples/generated/localizedclockdemo.qtd
```

### types

```bash
./build/qmlprofileranalyzer types samples/generated/localizedclockdemo.qtd | sed -n '1,30p'
```

### events

```bash
./build/qmlprofileranalyzer events samples/generated/localizedclockdemo.qtd | sed -n '1,160p'
```

## Step 4. What to Look For

### 4.1 Overall Counts

Check the following fields in `summary`:

- `eventTypes`
- `events`
- `ranges`
- `pointEvents`
- `notes`

Observed in this run:

- `eventTypes=37`
- `events=441`
- `ranges=106`
- `pointEvents=335`
- `notes=0`

### 4.2 Longest Range

Check the following field in `summary`:

- `longestRange`

Observed in this run:

- `idx=13`
- `type=Main.qml:43`
- `duration=472956334`

### 4.3 Corresponding Line of Code

Corresponding source file:

- `demos/localizedclock/Main.qml`

Observed in this run:

- `Main.qml:43`
- `Text { text: qsTr("Locale: %1").arg(Qt.locale().name) }`

### 4.4 Repeated Updates

Check these entries in the per-type section of `summary`:

- `Main.qml:56`
- `Main.qml:32`

Observed in this run:

- `Main.qml:56`
  - `count=15`
  - `totalDuration=82430122`
- `Main.qml:32`
  - `count=16`
  - `totalDuration=1747374`

### 4.5 Main Event Types

Check for the following near the start of the `types` output:

- `Compiling`
- `Creating`
- `Binding`
- `Javascript`
- `MemoryAllocation`
- `SceneGraph`
- `AnimationFrame`
- `DebugMessage`

## Step 5. What to Include in the Evaluation

When writing `docs/EXECUTABLE_DEMO_EVALUATION.md`, include at least the following.

1. Whether the demo is suitable as a standalone executable
2. The longest range and its location in the code
3. How binding, JavaScript, and timer updates appear in the trace
4. In what ways this demo is closer to real-world use than the `qml` demo
5. How to account for environmental noise such as font warnings

## Known Caveats

### 1. The Executable Demo Depends on the Environment

- Attaching may fail
- If the connection fails, check permissions, ports, and sandbox restrictions

### 2. The Build Must Enable QML Debugging

- `localizedclockdemo` is built with `QT_QML_DEBUG`
- Without it, the executable ignores `-qmljsdebugger=...`

### 3. Font Warnings

- Font warnings may indicate factors that affect the duration for `Text`

## Related Documents

- `docs/EXECUTABLE_DEMO_OUTPUTS.md`
- `docs/EXECUTABLE_DEMO_RESULTS.md`
- `docs/EXECUTABLE_DEMO_EVALUATION.md`
- `docs/EXECUTABLE_DEMO_PLAN.md`
