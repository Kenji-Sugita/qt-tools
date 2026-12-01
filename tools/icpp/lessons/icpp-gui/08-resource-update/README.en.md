# 08 Updating a Resource

## What You'll Learn

When you change a resource's source file, you need to regenerate `qrc_resources.cpp` with `.gen`.

## Steps

```text
icpp[qtcling]> .e widget.h
# Define a Widget class that reads the resource, then save the file
icpp[qtcling]> .e widget.cpp
# Include qrc_resources.cpp, implement the code that displays message.txt, and save the file
icpp[qtcling]> static auto first = go();
icpp[qtcling]> first->show();
icpp[qtcling]> .e message.txt
# Change the contents of message.txt to Second message and save the file
icpp[qtcling]> .gen
icpp[qtcling]> static auto second = go();
icpp[qtcling]> second->show();
icpp[qtcling]> second->raise();
icpp[qtcling]> .clean
icpp[qtcling]> .generated
```

## Expected Result

The first window and the window opened after the update display different messages.

## Notes

`message.txt` is an input to resource generation. Editing it alone leaves the existing `qrc_resources.cpp` unchanged. After saving, run `.gen` to update the generated resource file.
