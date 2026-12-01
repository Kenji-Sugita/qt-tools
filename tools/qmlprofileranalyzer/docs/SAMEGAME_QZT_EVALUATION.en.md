# Samegame QZT Evaluation

## Scope

This document evaluates the results of examining `tests/data/samegame.qzt` with both

- Qt Creator 19.0.0
- `qmlprofileranalyzer`

The following samegame source files were consulted.

- [samegame.qml](https://github.com/qt/qtdeclarative/blob/v6.10.2/examples/quick/tutorials/samegame/samegame3/samegame.qml)
- [samegame.js](https://github.com/qt/qtdeclarative/blob/v6.10.2/examples/quick/tutorials/samegame/samegame3/samegame.js)
- [Block.qml](https://github.com/qt/qtdeclarative/blob/v6.10.2/examples/quick/tutorials/samegame/samegame3/Block.qml)
- [Button.qml](https://github.com/qt/qtdeclarative/blob/v6.10.2/examples/quick/tutorials/samegame/samegame3/Button.qml)

## Overall Assessment

- Qt Creator 19.0.0 loads `samegame.qzt` successfully
- `qmlprofileranalyzer` also reads it successfully as a `.qzt` file
- For `background.jpg`, a representative `PixmapCache` example, Qt Creator's display
  agrees with `qmlprofileranalyzer`'s interpretation of the raw events
- The addition of auxiliary fields such as `qtCreatorCategory` and `qtCreatorLabel`
  to `events-aggregated` makes comparisons with Qt Creator easier to follow
- Qt Creator groups multiple raw events into a single, easy-to-read entry, so the
  two displays still differ
- The newly added `aggregate=PixmapCacheLoad` line makes the comparison considerably easier

## Key Observations

### 1. Overall Trace

- File format is `qzt/binary`
- `traceDuration` is `20455310588 ns`
- `eventTypes=126`
- `events=10097`
- `ranges=7433`
- `pointEvents=2664`
- `notes=0`

This is a real trace with enough data for comparison with Qt Creator, beyond what a minimal fixture provides.

### 2. Longest Range

- The longest range is at `samegame.qml:65`
- The duration is `86627292 ns`
- Approximately `86.6 ms`

The corresponding type is `Creating display=samegame.qml:65 details=QtQuick/Text`.
Creating the `Text` element during initial UI setup accounts for the longest range.

### 3. Other Notable Operations

The following operations stood out in `summary` and `types`.

- `samegame.qml:8`
  - `Creating`
  - `QtQuick/Rectangle`
  - Approximately `30.3 ms` total
- `samegame.qml:46`
  - `Creating`
  - `Dialog.qml`
  - Approximately `30.1 ms`
- `Dialog.qml:7`
  - `Creating`
  - `QtQuick/Rectangle`
  - Approximately `30.0 ms`
- `Dialog.qml:23`
  - `Creating`
  - `QtQuick/Text`
  - Approximately `30.0 ms`
- `samegame.qml:19`
  - `Creating`
  - Background `Image`
  - Approximately `18.6 ms`
- `samegame.js:33`
  - `Javascript`
  - `createBlock`
  - `count=204`
  - Approximately `16.9 ms` total
- `samegame.js:82`
  - `Javascript`
  - `floodFill`
  - `count=329`
  - Approximately `3.55 ms` total
- `samegame.js:65`
  - `Javascript`
  - `handleClick`
  - `count=9`
  - Approximately `2.38 ms` total
- `samegame.js:110`
  - `Javascript`
  - `shuffleDown`
  - `count=9`
  - Approximately `1.20 ms` total

### 4. `background.jpg` in `PixmapCache`

The selected entry in Qt Creator showed the following.

- `Loaded Image` (shown as `読込み済み画像` in the Japanese UI used for the comparison)
- `File: background.jpg`
- `Width: 909 px`
- `Height: 600 px`
- `Duration: 18.5 ms`

The corresponding raw events in `qmlprofileranalyzer` are as follows.

- `4670477111  idx=79  type=background.jpg:0`
  - `cacheEventType=3`
  - Loading started
- `4688967803  idx=80  type=background.jpg:0  height=600 width=909`
  - `cacheEventType=0`
  - Image dimensions became known
- `4688967803  idx=81  type=background.jpg:0`
  - `cacheEventType=4`
  - Loading finished
- `4688974577  idx=82  type=background.jpg:0  refCount=1`
  - `cacheEventType=2`
  - Reference count changed

The new aggregated output adds the following line based on these events.

- `4670477111  aggregate=PixmapCacheLoad  type=background.jpg:0  duration=18490692  file=background.jpg  width=909 height=600`

`18490692 ns` is approximately `18.49 ms`, which matches the `18.5 ms` shown in Qt Creator.

### 5. `SceneGraph` Observations

`events-aggregated` formats `SceneGraph` events by frame type.
The following are the main entries observed in samegame.

- `SceneGraphRenderLoopFrame`
  - The initial peak `totalTiming` is `15704188 ns`
  - Approximately `15.7 ms`
- `SceneGraphRendererFrame`
  - The initial peak `totalTiming` is `7448437 ns`
  - Approximately `7.45 ms`
- `SceneGraphPolishAndSync`
  - The initial peak `totalTiming` is `27275584 ns`
  - Approximately `27.3 ms`

In this trace, `SceneGraphPolishAndSync` has the highest timing near the start,
making polish and synchronization on the GUI thread a major startup cost.
`RenderLoopFrame`, `RendererFrame`, and `PolishAndSync` continue to appear,
so the rendering cycle remains visible after initialization.

### 6. `MemoryAllocation` Observations

`events-aggregated` reports a `MemoryAllocation` summary for each type.
The following results are visible in samegame.

- `HeapPage`
  - `count=2`
  - `totalAmount=712448`
  - `maxAmount=647680`
- `SmallItem`
  - `count=1399`
  - `totalAmount=693984`
  - `maxAmount=584800`
  - `minAmount=32`
- `LargeItem`
  - `count=1`
  - `totalAmount=0`

These figures show that samegame's memory events consist mainly of a few large
heap initializations and many `SmallItem` allocations.
The high `SmallItem` count suggests that small allocations associated with
board generation and QML object creation predominate.

## Interpretation

### 1. What the Results Show

- `.qzt` files can be read successfully
- Ranges can be reconstructed successfully
- The trace shows both the cost of initial UI creation and `Javascript` calls during gameplay
- The `204` calls to `samegame.js:33 createBlock` show a concentration of work in block creation
- `samegame.js:82 floodFill` and `samegame.js:110 shuffleDown` appear multiple times,
  so the game logic that runs after clicks can also be traced
- The large initial `SceneGraphPolishAndSync` peak shows that synchronization on the GUI thread
  is also a significant cost when the UI first appears
- `SmallItem` accounts for the vast majority of `MemoryAllocation` events,
  reflecting the many small allocations associated with object creation and JS execution

### 2. Points of Agreement

- Load time for `background.jpg`
- Image dimensions
- The interval from the start to the end of loading
- `SceneGraph` timings grouped by frame type
- `MemoryAllocation` counts and amounts by type

This suggests that the `qmlprofileranalyzer` `.qzt` reader's interpretation
is broadly correct for `PixmapCache`, `SceneGraph`, and `MemoryAllocation`,
at least in this case.

### 3. Limits of Using the Trace Directly for Performance Evaluation

- The trace combines UI initialization and gameplay interactions
- `Creating` events at `samegame.qml:65` and `Dialog.qml:*` are costly,
  so the initial display accounts for a large share of the cost
- `PixmapCache`, `SceneGraph`, and `MemoryAllocation` can be displayed as supplementary aggregates,
  but those aggregates are still excluded from automatic summary and per-phase analysis
- The trace contains no `DebugMessage` events, so log output could not be compared

### 4. Remaining Differences

- Qt Creator combines multiple raw `PixmapCache` events into
  a higher-level entry such as `Loaded Image`
- `qmlprofileranalyzer` supplements raw events with aggregate lines,
  but its category names and presentation still differ from Qt Creator's UI
- `SceneGraph` and `MemoryAllocation` also use custom summary lines
  that have no one-to-one correspondence with Qt Creator's Statistics view

### 5. Why This Trace Is Useful for Comparison

- It is closer to a real-world trace than `minimal.qzt`
- It contains enough events from categories such as `PixmapCache`, `SceneGraph`, `Javascript`, and `Binding`
- Entries selected in Qt Creator can be matched against
  `qmlprofileranalyzer` raw events for verification

## Assessment by Code Location

### Relatively Lightweight Code

- `samegame.js:65`
  - `handleClick`
  - A few hundred `us` per call
- `samegame.js:110`
  - `shuffleDown`
  - Approximately `1.20 ms` total
- `Block.qml:16`
  - Binding and JavaScript for the image source
  - Many events, each with a small cost

Corresponding source files

- [samegame.js](https://github.com/qt/qtdeclarative/blob/v6.10.2/examples/quick/tutorials/samegame/samegame3/samegame.js)
- [Block.qml](https://github.com/qt/qtdeclarative/blob/v6.10.2/examples/quick/tutorials/samegame/samegame3/Block.qml)

### Relatively Costly Code

- `samegame.qml:65`
  - Creation of `QtQuick/Text`
  - Longest range
- `samegame.qml:8`
  - Creation of the root `Rectangle`
- `samegame.qml:46`
  - Creation of `Dialog.qml`
- `Dialog.qml:7`, `Dialog.qml:23`
  - Creation of the dialog background and text
- `samegame.js:33`
  - `createBlock`
  - A major cost in initial board generation
- `samegame.qml:19`
  - Creation of the background `Image`
  - Costly in conjunction with the pixmap load for `background.jpg`

Corresponding source files

- [samegame.qml](https://github.com/qt/qtdeclarative/blob/v6.10.2/examples/quick/tutorials/samegame/samegame3/samegame.qml)
- [samegame.js](https://github.com/qt/qtdeclarative/blob/v6.10.2/examples/quick/tutorials/samegame/samegame3/samegame.js)
- [Button.qml](https://github.com/qt/qtdeclarative/blob/v6.10.2/examples/quick/tutorials/samegame/samegame3/Button.qml)

### Current Strengths

- Reads `.qzt` files directly
- Reconstructs ranges from `start/end` events
- Outputs aggregate lines for comparing `PixmapCache`, `SceneGraph`, `MemoryAllocation`, and `DebugMessage`
- Traces individual `Javascript` functions, including `startNewGame`, `createBlock`, `handleClick`, `floodFill`, and `shuffleDown`

### Current Limitations

- The aggregates supplement the `events-aggregated` output and are absent from `summary`
- The aggregates remain supplementary and differ in granularity from the categories in Qt Creator's UI
- The category names differ from those used in Qt Creator's UI
- The tool does not yet automatically group events by the phase of activity they belong to in `samegame.qml` or `samegame.js`

## Conclusion

- `samegame.qzt` is a useful sample for cross-checking against Qt Creator
- For `background.jpg` in `PixmapCache`, the Qt Creator and `qmlprofileranalyzer` results are effectively the same
- The current `.qzt` reader implementation can therefore be considered sound for at least this point of comparison
- The main performance costs are initial UI creation and board generation by `createBlock`,
  while `floodFill` and `shuffleDown` are relatively lightweight after a click
- Rendering synchronization and fine-grained allocations also stand out in the supplementary data,
  with the initial `SceneGraphPolishAndSync` taking approximately `27.3 ms` and `1399` `SmallItem` allocations recorded
- The tool still centers on raw events and only partially reproduces Qt Creator's display model

## Proposed Improvements

1. Include aggregated data in `summary` and JSON output to make it easier to reuse
2. Make `aggregate` entries available in JSON output as well
3. Add labels that more closely match the names displayed in Qt Creator
4. Add per-phase aggregation for `startNewGame`, `createBlock`, `handleClick`, and `floodFill`
