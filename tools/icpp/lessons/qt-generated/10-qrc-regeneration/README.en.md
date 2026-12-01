# 10 Regenerating .qrc Resources

## What You’ll Learn

You’ll learn why you need to regenerate `qrc_resources.cpp` with `.gen` after changing a resource’s source file.

## Before You Begin

This directory contains the following files.

```text
resources.qrc
message.txt
widget.cpp
```

You’ll overwrite `message.txt` during the exercise.

## Steps

```text
icpp[qtcling]> .add widget.cpp
icpp[qtcling]> .! printf 'first resource\n' > message.txt
icpp[qtcling]> .gen
icpp[qtcling]> static auto first = go();
icpp[qtcling]> first->show();
icpp[qtcling]> first->raise();
icpp[qtcling]> .! printf 'second resource\n' > message.txt
icpp[qtcling]> .gen
icpp[qtcling]> static auto second = go();
icpp[qtcling]> second->show();
icpp[qtcling]> second->raise();
```

## Expected Results

- The first call to `go()` creates a widget that displays `first resource`
- The second call to `go()` creates a widget that displays `second resource`

## Why This Works

Editing `message.txt` alone leaves the generated `qrc_resources.cpp` unchanged. Run `.gen` to rerun `rcc` so it reads the updated resource.

## Common Mistakes

- Forgetting to run `.gen` after editing `message.txt`
- Leaving `qrc_resources.cpp` out of date, so the widget displays the previous value
- Forgetting to use `.!` to run a shell command that uses `>` for redirection

## Further Practice

Add another file to `resources.qrc`, run `.gen`, and see if you can read the file from C++.
