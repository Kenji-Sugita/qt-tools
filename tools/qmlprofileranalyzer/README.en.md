# qmlprofileranalyzer

This directory contains the command-line QML Profiler trace analyzer and the sources and samples used to develop it. See the [English user guide](USER_GUIDE.en.md) for command options and worked examples. [日本語](README.md)

## Trace formats

The Qt `qmlprofiler` CLI saves XML in the same format as `.qtd`. Qt Creator reads and writes both `.qtd` and `.qzt`, with `.qzt` as its default extension. A `.qzt` file is a `QDataStream` binary stream whose individual blocks are compressed by `qCompress()`.

The implementation started with the `.qtd`/CLI XML reader, then the binary `.qzt` reader, with export for Qt Creator interoperability as needed. Today both formats are accepted at the command line. In `--help`, `<trace.qtd|trace.qzt>` denotes either input format.

## Directory contents

| Path | Contents |
|---|---|
| [Format notes](docs/FORMAT.en.md) | Key properties of the trace formats |
| [Sources (Japanese)](docs/SOURCES.md) | Local references, Qt Creator checkout information and web sources |
| [Implementation plan (Japanese)](docs/IMPLEMENTATION_PLAN.md) | Implementation order and scope |
| [Trace comparison guide](docs/TRACE_COMPARISON_GUIDE.en.md) | Comparing first visits with repeat visits |
| [references/qtdeclarative/](references/qtdeclarative/) | Relevant sources from Qt's profiler implementation |
| [references/qtcreator/](references/qtcreator/) | Relevant Qt Creator trace reader and writer sources |
| [Sample guide](samples/README.en.md) | A minimal trace and the QML for a runnable demo |
| [scripts/generate_demo_trace.sh](scripts/generate_demo_trace.sh) | Capture a trace from the QML demo |
| [scripts/generate_executable_demo_trace.sh](scripts/generate_executable_demo_trace.sh) | Capture a trace from the executable demo |
| [src/](src/) | CLI source |
| [demos/](demos/) | Source for the executable demo |

## Build

Set `CMAKE_PREFIX_PATH` to your Qt installation. The source guide uses this macOS example:

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH=/usr/local/qt/Qt/6.11.0/macos
cmake --build build
ctest --test-dir build --output-on-failure
```

## Start with a trace

1. Run `summary` to see the overall size and shape of the trace.
2. Run `hotspots` to find the expensive operations.
3. Run `ranges` to inspect parent/child relationships and `selfTime`.

```bash
./build/qmlprofileranalyzer summary trace.qzt
./build/qmlprofileranalyzer hotspots trace.qzt
./build/qmlprofileranalyzer ranges trace.qzt
```

Use `events` and `types` when you need that level of detail. To compare hotspots in two traces by `groupKey`:

```bash
./build/qmlprofileranalyzer compare before.qzt after.qzt
```

To convert between the formats:

```bash
./build/qmlprofileranalyzer convert input.qzt output.qtd
./build/qmlprofileranalyzer convert input.qtd output.qzt
```

## Try the demos

Use the minimal trace to inspect a summary and list event types:

```bash
./build/qmlprofileranalyzer summary samples/minimal.qtd
./build/qmlprofileranalyzer types samples/minimal.qtd
```

Capture a live QML trace with `qml` and `qmlprofiler --attach`. The demo uses the `qml` runtime and does not use `qmlscene`. Additional events associated with `default.qml` can come from the runtime.

```bash
scripts/generate_demo_trace.sh
./build/qmlprofileranalyzer summary samples/generated/autotrace.qtd
```

The executable demo starts `localizedclockdemo` and attaches `qmlprofiler`. It stops automatically after about 15 seconds and is closer to a deployed application than the standalone QML example. See the [executable demo procedure](docs/EXECUTABLE_DEMO_PROCEDURE.en.md) and the other `docs/EXECUTABLE_DEMO_*` records.

```bash
scripts/generate_executable_demo_trace.sh
./build/qmlprofileranalyzer summary samples/generated/localizedclockdemo.qtd
```

## Reader behavior

[Reader tests](tests/test_qtdreader.cpp) cover valid and malformed input. The reader skips `event`, `range` and `note` entries whose required attributes are missing. Binary fixtures test ranges, point events and notes.

The `events` command displays raw events. For `.qzt` traces, `events-aggregated` adds comparison labels and groups `PixmapCache`, `SceneGraph`, `MemoryAllocation` and `DebugMessage` events into rows that are easier to compare with Qt Creator.

## Reading the implementation

1. [Trace format notes](docs/FORMAT.en.md)
2. [Qt Creator's trace file implementation](references/qtcreator/qmlprofiler/qmlprofilertracefile.cpp)
3. [Qt's profiler data implementation](references/qtdeclarative/qmlprofilerdata.cpp)
4. [Qt's profiler client definitions](references/qtdeclarative/qqmlprofilerclientdefinitions_p.h)
