# 07 Using Resources

## What You'll Learn

You'll display `message.txt`, which is listed in the `.qrc` file, in a label in the `Widget` class.

## Steps

```text
icpp[qtcling]> .qrc resources.qrc
# Review resources.qrc and save it
icpp[qtcling]> .gen
icpp[qtcling]> .e widget.h
# Define a Widget class that reads the resource, then save the file
icpp[qtcling]> .e widget.cpp
# Include qrc_resources.cpp, implement the code that displays message.txt, and save the file
icpp[qtcling]> static auto w = go();
icpp[qtcling]> w->show();
icpp[qtcling]> w->raise();
icpp[qtcling]> .clean
icpp[qtcling]> .generated
```

## Expected Result

The window displays the message read from the resource.

## Notes

Include `qrc_resources.cpp` from `widget.cpp` without adding it directly with `.add`.

`resources.qrc` is the input to `rcc`. Editing `widget.cpp` before `qrc_resources.cpp` exists results in an error, so run `.gen` first.

`.qrc` opens the editor. After reviewing the resource file, save and close it, then return to icpp and run `.gen`.
