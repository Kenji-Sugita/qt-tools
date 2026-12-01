# QZT Evaluation Request Template

## Purpose

This document provides a minimal template for requesting an
`..._QZT_EVALUATION.md` document based on a `.qzt` file and its corresponding source code.

## Minimal Template

```text
Follow QZT_EVALUATION_AGENT_INSTRUCTIONS.en.md to create
docs/<NAME>_QZT_EVALUATION.md from <trace.qzt> and its
corresponding source code.
```

## Recommended Template

```text
Follow docs/QZT_EVALUATION_AGENT_INSTRUCTIONS.en.md to create an
evaluation document using the following inputs.

- .qzt: /path/to/trace.qzt
- Source code:
  - /path/to/main.qml
  - /path/to/helper.js
  - /path/to/Component.qml
- Output: docs/TRACE_QZT_EVALUATION.md

Requirements:
- Base the evaluation on summary / types / events
- Review events-aggregated as well
- Map line numbers to the corresponding source code
- Distinguish costly operations from inexpensive ones
- Include a comparison with Qt Creator if needed
- Clearly identify any speculation
```

## How to Use the Template

Only three items need to change for each request.

1. The path to the `.qzt` file
2. The paths to the corresponding source code
3. The output file name

## samegame Example

```text
Follow docs/QZT_EVALUATION_AGENT_INSTRUCTIONS.en.md to create an
evaluation document using the following inputs.

- .qzt: tests/data/samegame.qzt
- Source code:
  - /usr/local/qt/Qt/Examples/Qt-6.10.2/quick/tutorials/samegame/samegame3/samegame.qml
  - /usr/local/qt/Qt/Examples/Qt-6.10.2/quick/tutorials/samegame/samegame3/samegame.js
  - /usr/local/qt/Qt/Examples/Qt-6.10.2/quick/tutorials/samegame/samegame3/Block.qml
  - /usr/local/qt/Qt/Examples/Qt-6.10.2/quick/tutorials/samegame/samegame3/Button.qml
- Output: docs/SAMEGAME_QZT_EVALUATION.en.md

Requirements:
- Base the evaluation on summary / types / events
- Review events-aggregated as well
- Map line numbers to the corresponding source code
- Distinguish costly operations from inexpensive ones
- Include a comparison with Qt Creator if needed
- Clearly identify any speculation
```

## Related Documents

- [QZT_EVALUATION_AGENT_INSTRUCTIONS.en.md](QZT_EVALUATION_AGENT_INSTRUCTIONS.en.md)
- [QZT_EVALUATION_WORK_INSTRUCTIONS.en.md](QZT_EVALUATION_WORK_INSTRUCTIONS.en.md)
- [QZT Evaluation Procedure](SAMEGAME_QZT_PROCEDURE.en.md)
