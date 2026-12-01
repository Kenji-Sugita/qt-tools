# Samples

Run the commands below from the `tools/qmlprofileranalyzer` directory. The compiled analyzer must be on your PATH, or can be invoked as `./build/qmlprofileranalyzer`.

## Minimal Demo

Bundled sample

- [minimal.qtd](minimal.qtd)

Examples

```bash
qmlprofileranalyzer summary samples/minimal.qtd
qmlprofileranalyzer types samples/minimal.qtd
qmlprofileranalyzer events samples/minimal.qtd
qmlprofileranalyzer notes samples/minimal.qtd
```

## QML Runtime Demo

QML sample

- [qml/AutoTrace.qml](qml/AutoTrace.qml)

Generate a trace

```bash
scripts/generate_demo_trace.sh
```

Default output path

- `samples/generated/autotrace.qtd`

Notes

- The demo runs with `qml`
- The trace may include events related to `default.qml` from initialization of the `qml` runtime

## Executable Demo

Trace generation script

```bash
scripts/generate_executable_demo_trace.sh
```

Default output path

- `samples/generated/localizedclockdemo.qtd`

Notes

- The script launches `build/localizedclockdemo` to capture the trace
- `localizedclockdemo` exits automatically after about 15 seconds
- This demo is closer to real-world use than the `qml` demo

## Analysis results

- [Sample trace analysis report](SAMPLES_TRACE_REPORT.en.md) · [PDF](SAMPLES_TRACE_REPORT.en.pdf)
- [Worked comparison with Qt Creator using the SameGame binary trace](../docs/SAMEGAME_QZT_EVALUATION.en.md)
