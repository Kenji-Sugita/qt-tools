# QML Profiler Format Notes

## 1. Format Selection

- The Qt `qmlprofiler` CLI outputs XML
- Qt Creator selects the format based on the file extension
- `.qtd` is XML
- `.qzt` is binary data serialized with `QDataStream`

In Qt Creator, the load and save functions select the format as follows.

- `QmlProfilerTraceFile::load()`
  - Calls `loadQtd()` for `.qtd` files
  - Calls `loadQzt()` otherwise
- `QmlProfilerTraceFile::save()`
  - Calls `saveQtd()` for `.qtd` files
  - Calls `saveQzt()` otherwise

## 2. `.qtd` / CLI XML

### 2.1 Root Element

```xml
<trace version="1.02" traceStart="..." traceEnd="...">
  <eventData totalTime="...">
    ...
  </eventData>
  <profilerDataModel>
    ...
  </profilerDataModel>
  <noteData>
    ...
  </noteData>
</trace>
```

The CLI and Qt Creator handle the child elements as follows.

- The Qt CLI normally outputs `eventData` and `profilerDataModel`
- Qt Creator also supports `noteData` in XML files

### 2.2 `eventData/event`

The main elements are listed below.

- `displayname`
- `type`
- `filename`
- `line`
- `column`
- `details`
- `bindingType`
- `animationFrame`
- `keyEvent`
- `mouseEvent`
- `cacheEventType`
- `sgEventType`
- `memoryEventType`
- `level`

The `type` element contains a range or message name.

- Range — `Painting`, `Compiling`, `Creating`, `Binding`, `HandlingSignal`, `Javascript`
- Message — `Event`, `RangeStart`, `RangeData`, `RangeLocation`, `RangeEnd`, `Complete`, `PixmapCache`, `SceneGraph`, `MemoryAllocation`, `DebugMessage`, `Quick3D`

### 2.3 `profilerDataModel/range`

Common attributes include the following.

- `startTime`
- `eventIndex`
- `duration` (for range events)

Other attributes depend on the event type.

- Animation frame — `framerate`, `animationcount`, `thread`
- Input event — `type`, `data1`, `data2`
- Pixmap size known — `width`, `height`
- Pixmap reference or cache count changed — `refCount`
- Scene graph — `timing1` ... `timing5`
- Memory allocation — `amount`
- Debug message — `text`

### 2.4 `noteData/note`

Each note has the following attributes.

- `startTime`
- `duration`
- `eventIndex`
- `collapsedRow`

The element body contains the following.

- The note text

## 3. `.qzt` Binary Format

### 3.1 Header

Use `QDataStream` to read the following fields in order.

1. Magic value `QMLPROFILER`
2. `qint32 dataStreamVersion`
3. `qint64 traceStart`
4. `qint64 traceEnd`

Then set the stream version to match `dataStreamVersion`.

### 3.2 Body Blocks

Read each block as a `QByteArray` and decompress it with `qUncompress()`.

The blocks appear in this order.

1. Event types block
2. Notes block
3. Event blocks

The event types block contains the following.

- `quint32 numEventTypes`
- `numEventTypes` consecutive `QmlEventType` entries

The notes block contains the following.

- `QList<QmlNote>`

Events are stored as follows.

- The file stores events in multiple compressed blocks
- Each block contains consecutive `QmlEvent` entries
- When saving, Qt Creator flushes a block after approximately 32 MiB

### 3.3 Implementation Implications

Reading `.qzt` files requires at least the following.

- An understanding of the `QDataStream` layout
- The serialization format for `QmlEventType`
- The serialization format for `QmlNote`
- The serialization format for `QmlEvent`

For this reason, `.qtd` takes less work to support as the first format for the analyzer.

## 4. Key Enums

The key enums are defined in `qqmlprofilerclientdefinitions_p.h`.

- `Message`
- `EventType`
- `RangeType`
- `PixmapEventType`
- `SceneGraphFrameType`
- `MemoryType`
- `ProfileFeature`
- `InputEventType`

## 5. Implementation Plan

The minimum implementation consists of the following.

1. Parse `.qtd` XML
2. Build the event type table
3. Reconstruct `range` entries
4. Read notes

The next stage adds the following.

1. Read `.qzt` files
2. Reconstruct event ordering to match Qt Creator
3. Write `.qzt` files if needed
