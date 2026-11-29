# latest

[日本語](README.md)

List regular files in a directory by modification time. You can print the newest file, the first several files, or a range of ranks. The command uses only the Python 3.7 or later standard library.

Run these examples from this directory:

```sh
./latest ~/Documents
./latest 2-5 ~/Documents
```

The first command prints the path to the newest file. The second prints the paths at ranks two through five, newest first. The [user guide](USER_GUIDE.en.md) covers options and exit codes.

The [executable](latest) and [Japanese guide](USER_GUIDE.md) are distributed from `~/Sites/tools/latest/`.
