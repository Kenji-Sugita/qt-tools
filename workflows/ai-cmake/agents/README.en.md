# Guide to Using the agents Directory

Use the Markdown files in this directory as supplemental instructions to keep Codex's output consistent when it generates,
modifies, or updates `CMakeLists.txt`.

For the standard setup, place the files as follows.

- Copy the [English project instructions](AGENTS.en.md) to the root of your working repository as `AGENTS.md`. If you already have project instructions, merge the relevant rules.
- Copy the [English CMake instructions](AGENTS.cmake.en.md) to your home directory as `~/AGENTS.cmake.md`.

With this layout, the repository's `AGENTS.md` can reference the shared CMake instructions in
`~/AGENTS.cmake.md`. This setup works well when you want to apply the same CMake guidelines
across multiple repositories.

## What Each File Does

### AGENTS.md

`AGENTS.md` contains the basic instructions for Codex in the repository you are working on.

Main responsibilities

- Prevent Codex from adding features or changing specifications without being instructed to do so.
- Prioritize preserving existing specifications when refactoring.
- Instruct Codex to follow the guidelines and applicable pattern in `~/AGENTS.cmake.md` when
  creating or updating `CMakeLists.txt`.
- Apply the same rules when updating `CMakeLists.txt` to accommodate new code.

Standard file location

```text
your-project/
├── AGENTS.md
├── CMakeLists.txt
└── src/
```

### AGENTS.cmake.md

`AGENTS.cmake.md` contains detailed instructions for Codex on generating and modifying
`CMakeLists.txt` files for Qt 6.

Main responsibilities

- Specify modern CMake practices for Qt.
- Instruct Codex to use `find_package(Qt6 REQUIRED COMPONENTS ...)`, `qt_standard_project_setup()`,
  `qt_add_executable()`, and Qt imported targets.
- Define how to modify an existing `CMakeLists.txt`.
- Steer Codex away from deprecated CMake practices.
- Provide Codex with common patterns for generating `CMakeLists.txt`.

Standard file location

```text
~/
└── AGENTS.cmake.md
```

## 33 Patterns in AGENTS.cmake.md

`AGENTS.cmake.md` includes the following patterns for generating `CMakeLists.txt`.

1. Qt Widgets application
2. Qt Quick / QML application
3. Qt console application
4. Qt Core library
5. Qt Widgets library
6. Application with a common library
7. Project with multiple executables
8. Test target using Qt Test
9. Application with tests
10. Subdirectory layout
11. Widgets application using Qt Designer `.ui` files
12. Widgets application using resource files
13. Application using Qt Network
14. Application using Qt SQL
15. Application using Qt Concurrent
16. Application using OpenGL / Qt OpenGL
17. Project with translation files
18. Setup with `install()`
19. Properties for GUI applications on macOS / Windows
20. Setup for Qt versions earlier than 6.3
21. Environment with versionless Qt CMake commands disabled
22. Qt Quick Controls application
23. Application with multiple QML files
24. Application with QML resources
25. Application that exposes a C++ backend to QML
26. Application using a QML singleton
27. QML application that preserves existing `qrc:/...` loading
28. Setup that builds a QML module as a library
29. Setup with multiple QML modules
30. QML module with C++ types
31. QML application with tests
32. `install()` setup for a QML application
33. QML setup for Qt versions earlier than 6.3

## Basic Setup

1. Copy `AGENTS.en.md` to your project as `AGENTS.md`, merging with any existing rules.
2. Copy `AGENTS.cmake.en.md` to `~/AGENTS.cmake.md`.
3. Ask Codex to create, modify, or update `CMakeLists.txt`.

Example requests

```text
Create a CMakeLists.txt file for this Qt Widgets project.
```

```text
Revise the existing CMakeLists.txt to use modern CMake practices for Qt 6.
```

```text
Configure this Qt Quick app to use qt_add_qml_module().
```

## Alternative File Layouts

The standard layout puts `AGENTS.md` at the repository root and `AGENTS.cmake.md` in your home directory.
You can also use a different layout to suit your workflow.

### Use Different CMake Instructions for Each Repository

If your projects need different CMake guidelines, you can also place `AGENTS.cmake.md`
inside each repository.

```text
your-project/
├── AGENTS.md
├── AGENTS.cmake.md
└── CMakeLists.txt
```

In this case, change the reference in `AGENTS.md` from `~/AGENTS.cmake.md`
to the appropriate path, such as `./AGENTS.cmake.md`.

### Apply Instructions Only to a Subdirectory

If the Qt project occupies only part of a large repository, you can place a dedicated
`AGENTS.md` in that subdirectory.

```text
repository/
├── AGENTS.md
└── qt-app/
    ├── AGENTS.md
    ├── CMakeLists.txt
    └── src/
```

In this case, put the additional Qt / CMake instructions in `qt-app/AGENTS.md`.

### Combine Everything in 1 File

For a small project, you can put the CMake instructions directly in `AGENTS.md`.

```text
your-project/
├── AGENTS.md
└── CMakeLists.txt
```

If several projects share the same CMake guidelines, keeping `AGENTS.cmake.md` in your home directory
makes those guidelines easier to update.

### Use a Different Filename

If you use a different filename, make sure the reference in `AGENTS.md` matches the actual
filename.

Example

```markdown
Always read and follow `./docs/CMakeRules.md` when creating or updating `CMakeLists.txt`.
```

## Usage Notes

- Updating `AGENTS.cmake.md` may affect multiple repositories.
- If an existing project has strict build guidelines, spell out any exceptions in that project's
  `AGENTS.md`.
- If you use a Qt version earlier than 6.3 or an environment where versionless Qt CMake commands are disabled,
  name the applicable pattern in your request to Codex to make your intent clearer.
