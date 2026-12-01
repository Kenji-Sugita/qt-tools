# qmlprofileranalyzer MCP Server Usage Notes

## Purpose

These notes outline the kinds of questions an AI could ask about QML profiling results if `qmlprofileranalyzer` were exposed as an MCP server using `/usr/local/qt/qtmcpserver/`.

This is a proposal. The features described here have yet to be implemented.

## General Approach

The current `qmlprofileranalyzer` CLI provides the following commands.

```bash
qmlprofileranalyzer summary trace.qzt
qmlprofileranalyzer hotspots trace.qzt
qmlprofileranalyzer ranges trace.qzt
qmlprofileranalyzer events-aggregated trace.qzt
qmlprofileranalyzer compare before.qzt after.qzt
qmlprofileranalyzer convert trace.qzt trace.qtd
qmlprofileranalyzer convert trace.qtd trace.qzt
```

An MCP server could expose these commands as tools that an AI can call directly.
The goal is to let the AI choose and run the analysis commands it needs and investigate the results interactively using the existing analysis capabilities.

## Proposed MCP Tools

Read-only tools:

- `qmlprofiler_summary`
- `qmlprofiler_hotspots`
- `qmlprofiler_ranges`
- `qmlprofiler_types`
- `qmlprofiler_events_aggregated`
- `qmlprofiler_notes`
- `qmlprofiler_compare`

File creation tools:

- `qmlprofiler_convert`

Because `convert` creates an output file, use `requiresApproval` in `qtmcpserver` to require approval.

`events` and `ranges` can produce very large outputs. A conservative initial rollout would focus on `summary`, `hotspots`, `events-aggregated`, and `compare`, with `ranges` reserved for use when needed.

## Example Queries

### Getting an Overview

An AI could handle requests like these.

- Give me an overview of this trace
- How many events, ranges, and point events are there?
- Which range is the longest?
- Does `Compiling` stand out?
- Are there any notes?

Tools:

- `qmlprofiler_summary`
- `qmlprofiler_notes`

### Identifying Expensive Operations

- List the operations with the highest `selfTime`, in descending order
- Which operations have a high `inclusiveTime`?
- Find bindings that are called frequently
- Where does `burst` appear?
- Where do `outlier` flags appear?
- Find operations that might involve image loading

Tools:

- `qmlprofiler_hotspots`
- `qmlprofiler_events_aggregated`

### Examining Details

- Check the parent-child relationships for this hotspot
- Show me the breakdown of `selfTime` and `childTime`
- Check the ranges flagged with `gapWarning`
- Show me the details of the range at this file and line

Tools:

- `qmlprofiler_ranges`

Call `ranges` only when needed because its output can be large.

### Examining Event Types

- Are there many Binding events?
- Is JavaScript expensive?
- How much `Compiling` is there?
- How many SceneGraph events are there?
- Do PixmapCache or MemoryAllocation events stand out?

Tools:

- `qmlprofiler_types`
- `qmlprofiler_events_aggregated`
- `qmlprofiler_summary`

### Comparing Traces

- Which operations got worse from before to after?
- Which hotspots improved?
- Are there any new hotspots?
- Did the call count increase anywhere?
- Did `medianSelf` get worse anywhere?

Tools:

- `qmlprofiler_compare`

### Converting Formats

- Convert this `.qzt` to `.qtd`
- Convert this `.qtd` to `.qzt` so it is easier to share
- Convert it to a format that is easy to open in Qt Creator

Tools:

- `qmlprofiler_convert`

Require approval because the operation creates a file.

## Example AI Workflows

Analyzing a single trace:

```text
1. Use qmlprofiler_summary to get an overview of the trace
2. Use qmlprofiler_hotspots to identify expensive operations
3. If needed, use qmlprofiler_ranges to check parent-child relationships and selfTime
4. Summarize the results in a report
```

Comparing before and after traces:

```text
1. Use qmlprofiler_compare to see differences between hotspots
2. If needed, run qmlprofiler_hotspots on the before and after traces individually
3. Use qmlprofiler_ranges to inspect just the operations with large differences
4. Describe regressions, improvements, and new hotspots
```

## Differences From the Current Workflow

Currently, a person or Codex runs the CLI and passes its output to the AI for analysis.

With an MCP server, the AI could select the tools it needs and call them in sequence.

Differences:

- Less need to paste CLI output manually
- The AI can investigate in stages, for example `summary -> hotspots -> ranges`
- `tools/list` can tell the AI which analysis tools are available and provide their argument schemas
- File creation operations such as `convert` can require approval
- Audit events can record which tools the AI called

## Proposed Implementation

A separate executable is the simplest starting point for preserving compatibility with the existing CLI.

```text
qmlprofileranalyzer       Existing CLI
qmlprofileranalyzer-mcp   MCP server
```

`qmlprofileranalyzer-mcp` would use `QMcpServer` from `qtmcpserver` and register analysis tools with `registerTool()`.

The existing `qmlprofileranalyzer` classes can be reused as is.

- `QtdReader`
- `Analyzer`
- `Report`

Initial set of exposed operations:

- `summary`
- `hotspots`
- `events-aggregated`
- `compare`
- `notes`

Add as needed:

- `ranges`
- `types`
- `convert`

## Cautions

- The MCP server would provide a convenient way to access the current CLI's analysis capabilities, which would remain available through the CLI.
- Choose the initial set of exposed tools carefully because `ranges` and `events` can produce large outputs.
- Require approval for `convert` because it creates a file.
- Use an allowlist to define the exposed tools and keep implementation details and unnecessary file paths private.
- Before implementing the server, choose a design that preserves the existing CLI specification.
