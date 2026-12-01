# 12 Inspect a Running Widget with .inspect

## What You’ll Learn

In this final lesson, use `.inspect` to examine the GUI you built in icpp.

With `.inspect`, you can select a visible widget, view its properties in PropertyEditor, examine its component hierarchy in Object Tree, and select components directly on screen with Pick Object.

## Steps

```text
icpp[qtcling]> .add widget.cpp
icpp[qtcling]> .gen
icpp[qtcling]> .r
icpp[qtcling]> static auto w = go();
icpp[qtcling]> w->show();
icpp[qtcling]> w->raise();
icpp[qtcling]> .inspect
```

## Things to Try

- Select `12 Inspect Widget` in the top-level widget selector
- Find `objectName`, `windowTitle`, and `geometry` in PropertyEditor
- Click `Show Object Tree` and look for `titleLabel`, `previewLabel`, `sizeSlider`, and `accentButton`
- Click `Pick Object`, then click the labels, slider, and button on screen
- Click `Clear Pick` to remove the red highlight
- Use the slider or button, then check the values in PropertyEditor again

## Expected Result

You can examine the structure and properties of the running GUI from within icpp.

This lesson wraps up the series by showing how icpp lets you run C++ and inspect live Qt widgets in the same session.

## Cleanup

```text
icpp[qtcling]> .widgets
icpp[qtcling]> .closeall
icpp[qtcling]> .q
```
