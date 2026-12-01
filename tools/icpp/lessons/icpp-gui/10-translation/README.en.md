# 10 Display Translated Text

## What You’ll Learn

Use `lupdate`, Qt Linguist to edit a `.ts` file, `lrelease`, and a `.qrc` file to display a translated string in a label.

## Steps

```text
icpp[qtcling]> .e widget.h
# Write and save a Widget class with a label to translate
icpp[qtcling]> .e widget.cpp
# Write and save the implementation that uses tr("Hello") and loads the translation file
icpp[qtcling]> .! lupdate widget.cpp -ts app_ja.ts
icpp[qtcling]> .linguist app_ja.ts
# In Qt Linguist, translate 'Hello' as 'こんにちは'
# Save app_ja.ts in Qt Linguist
icpp[qtcling]> .! lrelease app_ja.ts
icpp[qtcling]> .qrc translations.qrc
# Verify that the resource includes app_ja.qm, then close the editor
icpp[qtcling]> .gen
icpp[qtcling]> .e widget.cpp
# Uncomment the line that includes qrc_translations.cpp
# Save and return to icpp
icpp[qtcling]> static auto w = go();
icpp[qtcling]> w->show();
icpp[qtcling]> w->raise();
icpp[qtcling]> .clean
```

Start without an `app_ja.ts` file. Create it with `lupdate`, translate the text in Qt Linguist, and then run `lrelease` to generate `app_ja.qm`.

## Expected Result

The window displays the translated text `こんにちは`.

## Notes

`.gen` does not run `lrelease`. For translations, run `.! lrelease app_ja.ts` first.

`.linguist` returns control to icpp as soon as it opens Qt Linguist. After editing the translation, save it in Qt Linguist before running `.! lrelease app_ja.ts`.

`.qrc` also opens an editor. Once you’ve verified that `translations.qrc` includes `app_ja.qm`, save the file, close the editor, and return to icpp to run `.gen`.

`lupdate` and `lrelease` are standard Qt commands and are used as-is. icpp provides no shortcuts for them. Use `.! lupdate ...` and `.! lrelease ...` explicitly so the options are visible.
