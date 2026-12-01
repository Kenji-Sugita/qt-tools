# Trace Comparison Guide

## Purpose

This guide explains how to use `qmlprofileranalyzer compare` and the existing commands to compare an initial trace with traces from subsequent runs and reduce the risk of misleading conclusions.

`compare` is limited to comparing `hotspots` by `groupKey`. After comparing the traces, use `hotspots` and `ranges` on each trace to investigate possible causes in detail.

## General Approach

- Match the measurement conditions before comparing traces
- Start by examining each trace individually
- Use `compare before.qzt after.qzt` to check differences in `hotspots`
- Rely primarily on `ranges` and `hotspots`, with `summary` for context
- Treat explanations for differences as possible causes

## Conditions Before Comparing

- Perform the same operation in each trace
- Use the same device, build, configuration, and data volume
- Disable sources of noise such as continuously running animations where possible
- Define what counts as an initial run and a repeat run
  - Initial run: Immediately after the application starts or when the screen is displayed for the first time
  - Repeat run: The same operation performed again under the same conditions

## Recommended Capture Procedure

1. Capture the initial trace
2. Perform the same operation again and capture a repeat trace
3. Capture additional repeat traces as needed

Additional notes:

- Multiple repeat traces make it easier to see variability
- Differences in measurement conditions make the comparison less meaningful

## Recommended Review Order

### 1. `compare`

Start by checking the differences in `hotspots`.

```bash
./build/qmlprofileranalyzer compare before.qzt after.qzt
```

Fields to check:

- `status`
- `groupKey`
- `selfDelta`
- `selfDeltaPct`
- `callsDelta`
- `medianSelfDelta`
- `maxSelfDelta`

Cautions:

- `compare` is limited to comparing `hotspots`
- It does not automatically compare parent-child relationships in `ranges`
- A difference observed only once may be noise

### 2. `summary`

Use this command for an overview of the trace.

Fields to check:

- `ranges`
- `pointEvents`
- `longestRange`
- Whether `Compiling` is present

Cautions:

- `totalDuration` includes overlapping parent and child durations
- Avoid drawing conclusions about differences from `summary` alone

### 3. `hotspots`

Use this command as the main basis for comparison.

Fields to check:

- `selfTotal`
- `groupKey`
- `calls`
- `medianSelf`
- `maxSelf`
- `outlier`
- `burst`
- `image`

Questions to ask:

- Is `Compiling` substantial only on the initial run?
- Does `selfTotal` decrease on repeat runs?
- Does `calls` increase or decrease?
- Do the patterns of `outlier` or `burst` flags change?

### 4. `ranges`

Use this command to investigate what accounts for the differences.

Fields to check:

- `selfTime`
- `focus`
- `gapWarning`

Questions to ask:

- Does a range appear expensive simply because parent and child durations overlap?
- Which leaf ranges actually account for the most cost?
- Do substantial gaps flagged by `gapWarning` occur only on the initial run?

## Interpreting Differences

### `Compiling` Is Substantial Only on the Initial Run

Interpretation:

- This may reflect first-time processing of a large amount of QML
- Imports and plugin loading may also contribute

### Hotspots Flagged `image=yes` Stand Out Only on the Initial Run

Interpretation:

- Image loading or image-related initialization may contribute
- Avoid attributing the entire difference to images

### `burst=yes` Persists on Repeat Runs

Interpretation:

- Large numbers of objects may still be created, as can happen with `ListView`, `Repeater`, or similar components
- The flag may also reflect normal update processing

### A Large Gap Is Flagged With `gapWarning=yes`

Interpretation:

- Some work may fall outside what the child ranges within QML can account for
- Consider several possibilities, including JavaScript, C++, imports, and I/O

## Comparison Cautions

- `eventIndex` may not be stable across traces
- Compare `hotspots` primarily by `groupKey`, consulting `display`, `file`, `line`, and `type` as needed
- A difference observed only once may be noise
- Give `median` and `max` more weight than the mean

## Practical Takeaway

Use `compare` to identify `groupKey` values with large differences, then use `hotspots` and `ranges` on individual traces to investigate possible causes.
Traces can be compared, but differences in measurement conditions make the results less meaningful. Avoid assigning a cause based solely on the rows reported by `compare`.
