# tl Specification

Last updated: 2026-04-22

## Overview

`tl` is a command-line tool that automatically detects Japanese or English and translates into the other language.

- If the input is Japanese, translate it into English.
- If the input is English, translate it into Japanese.
- The current translation engine is Google Cloud Translation.
- The only supported languages are `ja` and `en`.
- The implementation is based on Qt.

The initial release prioritizes automatic language detection and keeps command-line options to a minimum.

## Command Name

```bash
tl
```

## usage

```bash
tl [text]
tl --file <path>
tl --help
tl --version
```

## Options

- `--file <path>`
- `--help`
- `--version`

The initial release omits the following options:

- `--from`
- `--to`
- `--stdin`

## Input Specification

Use only one input source, in the following order of precedence:

1. The `text` positional argument
2. `--file <path>`
3. Standard input

The rules are as follows:

- If there is one positional argument, translate that string.
- If `--file <path>` is specified, translate the entire contents of the file.
- If neither a positional argument nor `--file` is specified, read standard input until EOF.
- Standard input may contain one or more lines.
- Treat empty input as an error.

Only one input source is allowed.

- Combining a positional argument with `--file` is an error.
- Providing standard input when `--file` is specified is an error.
- Zero or one positional argument is allowed.
- Two or more positional arguments are an error.

## Standard Input Specification

- Running `tl` without arguments reads from standard input.
- Piped input is supported.
- Multiline input is supported.
- For multiline input, send the entire input to the translation API as a single text string.
- The output may not preserve line breaks.

Examples:

```bash
echo "今日は会議があります。" | tl
```

```bash
cat memo.txt | tl
```

```bash
tl
今日は会議があります。
資料はあとで送ります。
^D
```

## Automatic Language Detection Specification

- Use Google Cloud Translation's automatic language detection.
- If the detected language is `ja`, the target language is `en`.
- If the detected language is `en`, the target language is `ja`.
- Any detected language other than `ja` or `en` is an error.
- If the input mixes Japanese and English, use the single detected language returned by the API.

## Output Specification

- On success, write only the translation to standard output.
- Omit any additional explanatory text.
- Multiline input may produce multiline output.

## Error Specification

In the following cases, write a message to standard error and exit with a nonzero status:

- The input is empty.
- Two or more positional arguments were supplied.
- A positional argument and `--file` were both specified.
- Standard input was provided when `--file` was specified.
- The file cannot be read.
- The credentials cannot be found.
- The API call failed.
- Automatic language detection returned a language other than `ja` or `en`.
- The API response is invalid.

## Usage Examples

```bash
tl "今日は会議があります。"
```

```bash
tl "Please check this file."
```

```bash
echo "この問題はまだ解決していません。" | tl
```

```bash
tl --file input.txt
```

## Environment Prerequisites

- The Google Cloud Translation API must be enabled.
- A Billing Account must be configured.
- `GOOGLE_APPLICATION_CREDENTIALS` must be set.
- The `openssl` command must be available.

## Implementation Requirements

- Use C++ as the implementation language.
- Use Qt as the implementation framework.
- Use Qt to parse command-line arguments.
- Call the translation engine through a provider abstraction.
- The current implementation uses Google Cloud Translation.
- If a provider such as DeepL is added in the future, continue to support only `ja <-> en`.

For ongoing use, see the prerequisites in [Google Cloud setup](GOOGLE_FREE_SETUP.en.md).
