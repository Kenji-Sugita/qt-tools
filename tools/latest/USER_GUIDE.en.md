# latest user guide

`latest` lists regular files in order of modification time, newest or oldest first. Specify a count or a range of ranks to select which files to display. The command uses only the Python 3.7 or later standard library.

## Setup

Download the file named `latest`, make it executable, and run it.

```sh
chmod +x latest
./latest
```

To run `latest` from any directory, first check which executable your shell currently finds.

```sh
command -v latest
```

If the command shows an existing executable, update the file at that path. For a first installation, use `echo "$PATH"` to find a directory you can write to. For example, if that directory is `~/bin/indep/`, run the following commands from the download directory.

```sh
install -m 755 ./latest "$HOME/bin/indep/latest"
command -v latest
```

Check that the displayed path matches the installation destination, then run `latest --help`.

You can also run the script directly with Python.

```sh
python3 ./latest
```

## Usage

```text
latest [-a] [-l] [-r] [-0] [DIRECTORY]
latest [-a] [-l] [-r] [-0] N|START-END [DIRECTORY]
```

If you omit the directory, `latest` uses the current directory. Both `latest` and `latest .` print the newest file directly inside it. Use `latest ..` to check the parent directory.

The `2` in `latest 2` is a count. The `2-5` in `latest 2-5` is an inclusive range of ranks. To specify a directory with either of those names, write `./2` or `./2-5`.

Options may appear before or after the count and directory. Both `latest -l 2 .` and `latest 2 -l .` print the two newest files in the current directory with their modification times.

Short options can be combined. For example, `latest -l0` and `latest -l -0` give the same result.

```sh
# Newest file in the current directory
latest

# Oldest file in the current directory
latest -r

# Two newest files in the current directory
latest 2

# Second through fifth newest files, inclusive
latest 2-5

# Second through fifth oldest files with modification times
latest -lr 2-5

# Newest file in the parent directory
latest ..

# Newest file in a specified directory
latest ~/Documents

# Include hidden files
latest -a 2

# Show modification times and paths
latest -l 2

# Output modification times and paths as NUL-terminated records
latest -l -0 2

# Help
latest --help
```

## File selection, ordering, and output

- The search covers only regular files directly inside the specified directory. It excludes directories and symbolic links.
- The default order is newest first. Use `-r` or `--reverse` to list the oldest file first. Files with the same modification time are sorted by name in ascending order in either case.
- Hidden files are excluded by default. Use `-a` or `--all` to include them.
- Each path begins with the directory you specified, for example `../name` for the parent directory or `./name` for the current directory.
- Terminal output uses one line per file. Within paths, newlines, carriage returns, tabs, and backslashes are displayed as `\n`, `\r`, `\t`, and `\\` respectively. Printable characters, including Japanese characters, are displayed as they are.
- With `-l` or `--long`, each path is preceded by its modification time in local time (`YYYY-MM-DD HH:MM:SS`) and a literal tab.
- When normal output goes to a pipe or file, paths retain embedded newlines and tabs. In scripts, use `-0` or `--null` to separate paths reliably. This writes the original path bytes followed by one NUL byte per record regardless of the output destination. It can be combined with `-l`.
- Counts and ranks are positive integers. Ranks start at 1, and the end of a range must be at least its start.
- If a range extends beyond the available files, the command prints the files that fall in that range. An empty result is also a successful exit.

## Exit codes

- `0` — Success.
- `1` — An error reading the directory, writing output, or encoding a file name. This includes errors writing `--help` output. A pipe closed early by its reader is treated as a successful exit.
- `2` — Invalid arguments, such as an invalid count or rank.
