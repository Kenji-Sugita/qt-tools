# 05 Using Q_OBJECT and Slots

## What You'll Learn

You'll define a class with `Q_OBJECT` in a separate header and use a slot. You'll use `.gen` to generate `moc_widget.cpp`.

## Steps

```text
icpp[qtcling]> .e widget.h
# Define a Widget class with Q_OBJECT and a slot, then save the file
icpp[qtcling]> .e widget.cpp
# Connect clicked to the slot, include moc_widget.cpp, and save the file
icpp[qtcling]> .generated
icpp[qtcling]> .! ls -l moc_widget.cpp
icpp[qtcling]> .! cat moc_widget.cpp
icpp[qtcling]> .gen
icpp[qtcling]> static auto w = go();
icpp[qtcling]> w->show();
icpp[qtcling]> w->raise();
icpp[qtcling]> .clean
icpp[qtcling]> .generated
```

## Expected Result

Each time you click the button, the slot is called and the count increases.

## Notes

If `moc_widget.cpp` does not exist yet, icpp may use an empty placeholder to avoid an include error. The placeholder is empty, so always run `.gen` to generate the actual file.
