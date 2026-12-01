---
genpdf:
  format: book
  title: Sample Trace Analysis Report
  subtitle: Analyzing Sample Traces with qmlprofileranalyzer
  author: qmlprofileranalyzer
  version: 1.0
  date: 2026-05-08
  font_size: 11pt
  page_numbers: true
  copyright: ""
  table:
    header_background: "#e8f1ff"
    header_color: "#1f2937"
    border_color: "#cbd5e1"
    border_width: "1px"
    stripe: true
    stripe_background: "#f8fafc"
    cell_padding: "0.35em 0.55em"
    font_size: "0.82em"
    compact: true
    header_align: center
    cell_align: left
---

# 1. Purpose

This report uses `qmlprofileranalyzer` to analyze the QML Profiler traces under `samples`. It describes each sample, identifies its main hotspots, highlights caveats when interpreting `ranges` output, and explains how to read comparisons between traces.

# 2. Scope

Traces analyzed

- `samples/minimal.qtd`
- `samples/generated/autotrace.qtd`
- `samples/generated/localizedclockdemo.qtd`

Commands used

```bash
./build/qmlprofileranalyzer summary samples/minimal.qtd
./build/qmlprofileranalyzer hotspots samples/minimal.qtd
./build/qmlprofileranalyzer summary samples/generated/autotrace.qtd
./build/qmlprofileranalyzer hotspots samples/generated/autotrace.qtd
./build/qmlprofileranalyzer ranges samples/generated/autotrace.qtd
./build/qmlprofileranalyzer summary samples/generated/localizedclockdemo.qtd
./build/qmlprofileranalyzer hotspots samples/generated/localizedclockdemo.qtd
./build/qmlprofileranalyzer ranges samples/generated/localizedclockdemo.qtd
./build/qmlprofileranalyzer events-aggregated samples/generated/localizedclockdemo.qtd
./build/qmlprofileranalyzer compare samples/generated/autotrace.qtd samples/generated/localizedclockdemo.qtd
```

Qt issued a warning about switching from the `C` locale to `UTF-8`. The analysis commands completed successfully.

# 3. Overall Summary

| trace | duration | events | ranges | pointEvents | notes | longest range |
| --- | ---: | ---: | ---: | ---: | ---: | --- |
| `samples/minimal.qtd` | 800 ns | 3 | 1 | 2 | 1 | `root width binding`, 40 ns |
| `samples/generated/autotrace.qtd` | 1,727,701,542 ns | 423 | 24 | 399 | 0 | `AutoTrace.qml:35`, 508,066,625 ns |
| `samples/generated/localizedclockdemo.qtd` | 15,499,169,084 ns | 441 | 106 | 335 | 0 | `Main.qml:43`, 472,956,334 ns |

As expected for a fixed sample, `minimal.qtd` is small and serves to verify functionality. `autotrace.qtd` and `localizedclockdemo.qtd` were captured from running demos. Both contain a mix of short initialization operations and long wait-related ranges.

!mermaid{align=center scale=0.85}
```mermaid
flowchart LR
  Minimal["minimal.qtd\nFixed minimal trace"] --> Check["Verify output format"]
  Auto["autotrace.qtd\nDemo run with qml"] --> Runtime["Includes events from the qml runtime"]
  Clock["localizedclockdemo.qtd\nStandalone demo executable"] --> Practical["Verify under more realistic conditions"]
  Check --> Report["summary / hotspots / ranges"]
  Runtime --> Report
  Practical --> Report
```

Figure 1 shows the role of each trace. `minimal.qtd` is used to verify functionality, `autotrace.qtd` to analyze a demo with the `qml` runtime included, and `localizedclockdemo.qtd` to verify behavior under conditions closer to those of a standalone executable.

| trace | traceDuration | totalTime | longestRange | longestRange ms |
| --- | ---: | ---: | --- | ---: |
| `samples/minimal.qtd` | 800 ns | 260 ns | `root width binding` | 0.000040 |
| `samples/generated/autotrace.qtd` | 1,727,701,542 ns | 518,638,710 ns | `AutoTrace.qml:35` | 508.07 |
| `samples/generated/localizedclockdemo.qtd` | 15,499,169,084 ns | 569,050,834 ns | `Main.qml:43` | 472.96 |

# 4. `samples/minimal.qtd`

## 4.1 Purpose

This minimal trace is suitable for basic checks of the reader and of summary, hotspot, and note handling. With 3 events, 1 range, and 1 note, the analysis results are easy to inspect by eye.

## 4.2 Main Results

- `traceDuration`: 800 ns
- `totalTime`: 260 ns
- `longestRange`: `root width binding`, 40 ns
- The only hotspot is a `Binding` at `samples/qml/AutoTrace.qml:17`
- `outlier`, `burst`, `image`, and `compilingNote` are all `no`

## 4.3 Assessment

This trace is intended solely for checking the output format. The `groupKey` in `hotspots` is `type=Binding|file=samples/qml/AutoTrace.qml|line=17|column=13`, so the trace can also be used to verify basic comparison key behavior.

# 5. `samples/generated/autotrace.qtd`

## 5.1 Trace Characteristics

This trace was captured while running `samples/qml/AutoTrace.qml` with the `qml` runtime. It also contains `default.qml` events from the `qml` runtime.

## 5.2 Key Statistics

- `traceDuration`: 1,727,701,542 ns
- `totalTime`: 518,638,710 ns
- `eventTypes`: 26
- `events`: 423
- `ranges`: 24
- `pointEvents`: 399
- `longestRange`: `AutoTrace.qml:35`, 508,066,625 ns

## 5.3 Main Hotspots

| rank | location | type | calls | selfTotal | medianSelf | note |
| ---: | --- | --- | ---: | ---: | ---: | --- |
| 1 | `AutoTrace.qml:35` | `Creating` | 2 | 508,183,917 | 508,066,625 | Long Text creation range |
| 2 | `AutoTrace.qml:0` | `Compiling` | 1 | 8,228,792 | 8,228,792 | May include imports and plugin loading |
| 3 | `AutoTrace.qml:47` | `Javascript` | 1 | 1,117,167 | 1,117,167 | Work associated with `Qt.quit()` |
| 4 | `default.qml:0` | `Compiling` | 1 | 495,333 | 495,333 | From qml runtime initialization |
| 5 | `AutoTrace.qml:4` | `Creating` | 2 | 367,834 | 297,042 | Window creation |

## 5.4 Source Line References

- `AutoTrace.qml:35` starts the `Text { ... }` block
- `AutoTrace.qml:43` starts the `Timer { ... }` block
- `AutoTrace.qml:47` contains `onTriggered: Qt.quit()`
- `AutoTrace.qml:26` contains `NumberAnimation on x`

## 5.5 Findings

The largest value occurs in the `Creating` hotspot at `AutoTrace.qml:35`, and the range is also flagged with `gapWarning=yes`. It may include the creation of the `Text` element itself or internal work that the QML child ranges do not account for. This is a demo trace, so the long `Text` creation time alone does not establish a performance issue in a real application.

The `Compiling` hotspot at `AutoTrace.qml:0` takes about 8.23 ms and should be treated as supplementary information about the initial load. `Compiling` may include imports and plugin loading as well as QML compilation.

The main hotspots have no `outlier`, `burst`, or `image` flags. This is consistent with a sample that loads no images.

!mermaid{align=center scale=0.8}
```mermaid
flowchart TD
  A["AutoTrace.qml:4\nWindow creation"] --> B["AutoTrace.qml:17\nbox Rectangle"]
  B --> C["AutoTrace.qml:26\nNumberAnimation"]
  A --> D["AutoTrace.qml:35\nText creation\n508.07 ms"]
  A --> E["AutoTrace.qml:43\nTimer"]
  E --> F["AutoTrace.qml:47\nQt.quit()\n1.12 ms"]
```

Figure 2 shows how to interpret the main ranges in `autotrace.qtd`. The largest value is at `AutoTrace.qml:35`, and the `Qt.quit()` call at exit appears as a separate hotspot.

# 6. `samples/generated/localizedclockdemo.qtd`

## 6.1 Trace Characteristics

This trace was captured over approximately 15 seconds while running `demos/localizedclock/Main.qml` as a standalone demo executable. It provides a check under conditions closer to actual use than running the `qml` command directly.

## 6.2 Key Statistics

- `traceDuration`: 15,499,169,084 ns
- `totalTime`: 569,050,834 ns
- `eventTypes`: 37
- `events`: 441
- `ranges`: 106
- `pointEvents`: 335
- `longestRange`: `Main.qml:43`, 472,956,334 ns

## 6.3 Main Hotspots

| rank | location | type | calls | selfTotal | medianSelf | note |
| ---: | --- | --- | ---: | ---: | ---: | --- |
| 1 | `Main.qml:43` | `Creating` | 2 | 472,957,834 | 472,956,334 | Long creation range for the Text element that displays the locale |
| 2 | `Main.qml:38` | `Binding` | 2 | 74,808,751 | 74,807,917 | Date text binding |
| 3 | `Main.qml:0` | `Compiling` | 1 | 10,541,667 | Possibly part of the initial load |
| 4 | `Main.qml:56` | `Javascript` | 15 | 5,609,665 | 309,916 | Timer handler |
| 5 | `Main.qml:22` | `Creating` | 2 | 2,213,208 | 2,151,583 | Creation of the Text element that displays the time |
| 6 | `Main.qml:32` | `Binding` | 16 | 1,478,790 | 101,542 | Seconds text binding |

## 6.4 Source Line References

- `Main.qml:22` is the `Text` element that displays the time
- `Main.qml:31` is the `Text` element that displays the seconds count
- `Main.qml:37` is the `Text` element that displays the date
- `Main.qml:43` is the `Text` element that displays the locale
- `Main.qml:50` is the `Timer`
- `Main.qml:56` is the `onTriggered` handler
- `Main.qml:38` contains `text: root.date`
- `Main.qml:32` contains `text: qsTr("%n second(s)", "seconds", root.seconds)`

## 6.5 Findings

The largest hotspot is `Creating` at `Main.qml:43`, and the range is also flagged with `gapWarning=yes`. It corresponds to the creation of `Text { text: qsTr("Locale: %1").arg(Qt.locale().name) }` and shows substantial internal work that is difficult to account for from the QML child ranges.

The next largest hotspot, `Binding` at `Main.qml:38`, is the binding for the `Text` element that displays `root.date`. Its `selfTotal` of 74.8 ms stands out. It may include string and layout processing when the text is first displayed or when it is updated.

The `Javascript` hotspot at `Main.qml:56` has 15 calls. It corresponds to creating a `Date`, retrieving the locale, and updating the time, date, and seconds in the `Timer`'s `onTriggered` handler. It is flagged with `outlier=yes`, and the maximum of 1.58 ms compared with the median of 0.31 ms indicates a single costly update.

Locations such as `Main.qml:9`, `Main.qml:10`, and `Main.qml:56` show `outlier=yes`, with no instances of `burst=yes`. The pattern is consistent with occasional costly updates scattered among the samples.

!mermaid{align=center scale=0.8}
```mermaid
flowchart TD
  Timer["Main.qml:50\nTimer"] --> Handler["Main.qml:56\nonTriggered\n15 calls"]
  Handler --> Time["root.time\nMain.qml:22 Text"]
  Handler --> Date["root.date\nMain.qml:38 Binding\n74.81 ms"]
  Handler --> Seconds["root.seconds\nMain.qml:32 Binding\n1.48 ms"]
  Locale["Main.qml:43\nLocale Text creation\n472.96 ms"] --> Init["Initial display cost"]
```

Figure 3 shows the main update paths in `localizedclockdemo.qtd`. The `Timer` handler accounts for recurring updates, while `Main.qml:43` appears to represent a large one-time cost associated with the initial display.

## 6.6 Scene Graph / Memory / Debug

The `events-aggregated` output showed the following.

- `MemoryAllocationSummary`
  - `HeapPage`: 1 event, total 647,680
  - `SmallItem`: 247 events, total 608,256
  - `LargeItem`: 1 event, total 0
- `DebugMessageSummary`
  - `Level-1`: 3 events
- `SceneGraphFrame`
  - Includes `SceneGraph` point events for 23 frames
  - An early `SceneGraphRenderLoopFrame` has a `totalTiming` of 2,403,791 ns. Most subsequent timings are on the order of tens to hundreds of microseconds

Scene Graph processing is heavier in the initial frames and tends to settle into lighter, recurring frame processing.

# 7. Comparing `autotrace.qtd` and `localizedclockdemo.qtd`

The command `compare samples/generated/autotrace.qtd samples/generated/localizedclockdemo.qtd` was run. Because the traces come from different QML files and share no `groupKey` values, the results consist mainly of `removed` and `added` entries.

Main differences

- The `Creating` hotspot at `AutoTrace.qml:35`, at 508,183,917 ns, is `removed`
- The `Creating` hotspot at `Main.qml:43`, at 472,957,834 ns, is `added`
- The `Binding` hotspot at `Main.qml:38`, at 74,808,751 ns, is `added`
- The `Compiling` hotspot at `AutoTrace.qml:0`, at 8,228,792 ns, is `removed`
- The `Compiling` hotspot at `Main.qml:0`, at 10,541,667 ns, is `added`

This comparison shows differences in the composition of two separate samples. Use it only to check the `compare` command's output and see how traces with different `groupKey` values appear. Assessing performance improvements or regressions requires before-and-after traces of the same operation.

!mermaid{align=center scale=0.75}
```mermaid
flowchart LR
  Before["autotrace.qtd"] --> Removed["removed\nAutoTrace.qml:*"]
  After["localizedclockdemo.qtd"] --> Added["added\nMain.qml:*"]
  Removed --> Meaning["Different samples\nUnsuitable for assessing performance changes"]
  Added --> Meaning
```

Figure 4 illustrates the results of this `compare` run. Because the traces come from different QML files, the results consist mainly of `added` and `removed` entries, with few if any `changed` entries.

# 8. Conclusion

`minimal.qtd` works as expected for basic verification. It falls outside the scope of performance evaluation.

In `autotrace.qtd`, `Text` creation at `AutoTrace.qml:35` dominates and is flagged with `gapWarning=yes`. The trace also contains `default.qml` events from the `qml` runtime, which need to be distinguished from application events when assessing application-specific performance.

As a standalone demo executable, `localizedclockdemo.qtd` is the closest to actual use. The main points to examine are creation of the locale display `Text` at `Main.qml:43`, the date binding at `Main.qml:38`, and the Timer handler at `Main.qml:56`. In particular, `Main.qml:56` has 15 calls, making it useful for analyzing recurring updates.

The comparison of these two different samples produces mainly `added` and `removed` entries. With before-and-after traces from the same sample, you can use the `changed` rows matched by `groupKey` to check for performance improvements or regressions.
