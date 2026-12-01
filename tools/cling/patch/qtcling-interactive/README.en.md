# qtcling interactive patches

Apply these patches from the directory that contains both `cling/` and `llvm-project/`.

```sh
git apply patch/qtcling-interactive/0001-cling-add-periodic-callback-api.patch
git apply patch/qtcling-interactive/0002-llvm-lineeditor-periodic-callback.patch
git apply patch/qtcling-interactive/0003-cling-load-qtcling-startup-file.patch
git apply patch/qtcling-interactive/0006-warn-when-libedit-is-disabled.patch
git apply patch/qtcling-interactive/0007-enable-libedit-on-windows.patch
git apply patch/qtcling-interactive/0008-cling-windows-native.patch
```

To apply the combined patch in a single step:

```sh
git apply patch/qtcling-interactive.patch
```

`patch/qtcling-interactive.patch` combines only the four required patches above. It excludes the reference patches for the top-level wrappers.

These patches were verified against the following base revisions.

```text
cling        af630d98 Prepare for releasing cling v1.3
llvm-project 7c49650f1446 Implement FileManager uncaching.
```

To reproduce the same patched tree on another host, check out `cling/` and
`llvm-project/` at the same revisions, remove untracked files if necessary,
then apply the combined patch and rebuild Cling.

```sh
git apply patch/qtcling-interactive.patch
cmake --build build --target cling
```

If you use `git clean -dxf` in this workflow, first make sure there are no
untracked files you still need. Commit the top-level patch files before
cleaning so you can recreate the changes to `cling/` and `llvm-project/`
after a clean checkout.

## Patch contents

- `0001`: Adds a Cling C API for registering a periodic callback that runs while the interactive prompt waits for input. On Windows, the API is exported from the PE binary so the JIT can resolve it.
- `0002`: Implements periodic callbacks in LLVM's `LineEditor`. Callback support is enabled in builds with libedit and is a no-op in the fallback line editor.
- `0003`: Loads `QTCLING_STARTUP_FILE` during interactive startup, after the line editor has been enabled.
- `0004`: Fixes temporary preload header creation in the macOS and Linux wrappers and makes the macOS wrapper prefer the local development build at `build/bin/cling` when available.
  - This change has already been committed to the top-level repository, so it usually does not need to be applied to a current checkout.
  - The patch is retained for reference when backporting just the wrapper fix to an older top-level checkout.
- `0005`: Adds `--show-config` and `--check` to the Linux wrapper and generates include, preload, and link arguments based on `QTCLING_MODULES`.
  - This is a supplemental patch for the top-level repository.
  - It is excluded from `patch/qtcling-interactive.patch`.
  - To try it on Linux first, run `git apply patch/qtcling-interactive/0005-linux-wrapper-diagnostics.patch` from the top-level repository.
- `0006`: Warns during CMake configuration that builds with libedit disabled may fail to process Qt events while the REPL waits for input.
- `0007`: Enables detection of portable libedit and its static library dependencies on Windows so LLVM's `LineEditor` can use the libedit backend.
- `0008`: Fixes native Windows compilation of Cling and lookup of installed Clang resources, and makes it possible to exclude an unnecessary Jupyter library from Windows ARM64 builds.
- `0009`: Sets the character classification locale to UTF-8 during `LineEditor` initialization on Windows so libedit decodes UTF-8 input correctly.
  - This patch applies only to Windows and is excluded from `patch/qtcling-interactive.patch`.

## Windows 11 ARM64 development build

Portable libedit's I/O is thread-affine on Windows ARM64, so keep `el_gets()`
on its original thread. Invoke the periodic callback from the input wait in
the libedit-compatible I/O layer, and implement the Qt callback itself in
the native ARM64 `qtcling-win.dll`.

In addition to architecture, SDK, and termcap support, portable libedit needs
a fix for `getline()`, which was writing to a NULL buffer when loading
history. Cling also needs a `LineEditor` callback implementation with a
Windows-specific branch. See [`docs/windows-native-arm64.md`](../../docs/windows-native-arm64.en.md)
for the current configuration verified on physical hardware and the scope
of the changes.
