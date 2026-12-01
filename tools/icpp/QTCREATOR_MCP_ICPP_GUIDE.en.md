---
genpdf:
  Format: book
  Title: Using Qt Creator MCP Server with icpp
  Subtitle: Build, Debug, and Test in Qt Creator 20 and the Role of the icpp REPL
  Author: SRA, Inc.
  version: 0.1
  page_numbers: true
---

<!-- page -->
!toc

<div class="page-break"></div>

<!-- page -->
# 1. Purpose

This companion guide explains how to use Qt Creator MCP Server and icpp together.

In Qt Creator 20, the MCP Server makes it easier for AI to work with Qt Creator’s build, debug, and test state. icpp is a command-line REPL for trying out small pieces of C++ and Qt code on the fly.

The two tools complement each other. Qt Creator MCP Server gives AI access to the actual state of the main project, while icpp lets you try out small components separately before integrating them.

This guide does not cover integrating Qt Creator MCP Server into icpp. icpp remains a command-line REPL without a project model, debugger, or test runner of its own.

!callout{type=note title=About this companion guide}
  [The user guide](USER_GUIDE.en.md) explains how to use icpp.
  This companion guide explains how to divide work between the MCP Server in Qt Creator 20 and icpp.
  It is not a design document for adding MCP integration to icpp itself.

```mermaid
flowchart LR
    AI[AI / Codex]
    MCP[Qt Creator MCP Server]
    Creator[Qt Creator 20]
    Project[Main project]
    Icpp[icpp]
    Scratch[Small snippets for verification]

    AI -->|Read build / debug / test state| MCP
    MCP --> Creator
    Creator --> Project
    AI -->|Try out small components| Icpp
    Icpp --> Scratch
    Scratch -->|Integrate only if adopted| Project
```

<div class="page-break"></div>

<!-- page -->
# 2. Division of Responsibilities

| Task | Tool |
|---|---|
| Edit the main project | Qt Creator |
| Work with CMake, kits, and build configurations | Qt Creator |
| Retrieve build issues | Qt Creator MCP Server |
| Start and stop debug sessions | Qt Creator MCP Server |
| Work with breakpoints, call stacks, and local variables | Qt Creator MCP Server |
| Evaluate expressions | Qt Creator MCP Server |
| Run AutoTest and review failure details | Qt Creator MCP Server |
| Prototype small QWidget or QObject components | icpp |
| Run quick checks on `.ui`, `.qrc`, and `.ts` files | icpp |
| Create and display a widget using `go()` | icpp |
| Inspect runtime state with `.inspect`, `.widgets`, and `.uiinfo` | icpp |
| Integrate adopted code into the main project | Qt Creator |

Qt Creator MCP Server works with the state of the project, kit, build directory, run configuration, debugger, and test runner that Qt Creator is actually using. icpp focuses on small, independent checks without trying to reproduce that state.

| Tool | State it maintains or exposes | Role alongside icpp |
|---|---|---|
| Qt Creator | Project, kit, CMake, and build and run configurations | Primary environment for developing the main project |
| Qt Creator MCP Server | Qt Creator’s build, debug, and test state | Gives AI access to the state of the main project |
| icpp | Registered files, include paths, and the state of REPL experiments | Lets you try out small components separately |

<div class="page-break"></div>

<!-- page -->
# 3. Basic Workflow

The basic workflow is as follows.

```text
1. Open the main project in Qt Creator.
2. Enable Qt Creator MCP Server.
3. Have the AI read the build, debug, and test state.
4. Try anything that can be isolated into a small example in icpp.
5. If it works, return to Qt Creator and integrate it into the main project.
```

```mermaid
sequenceDiagram
    participant Dev as Developer
    participant QC as Qt Creator
    participant MCP as MCP Server
    participant AI as AI / Codex
    participant I as icpp

    Dev->>QC: Open the main project
    QC->>MCP: Expose build / debug / test state
    AI->>MCP: Check issues / tests / debug state
    AI->>I: Try a small piece of logic in isolation
    I-->>AI: REPL results / widget state
    AI-->>Dev: Suggest a fix
    Dev->>QC: Integrate the code chosen for adoption
```

In icpp, use actual files for the checks without loading the main project’s CMake configuration or kit.

```text
icpp[qtcling]> .new widget Widget
icpp[qtcling]> .add widget.cpp
icpp[qtcling]> .gen
icpp[qtcling]> static auto w = go();
icpp[qtcling]> w->show();
icpp[qtcling]> w->raise();
```

Once you decide to integrate the code, add it using `Add Existing Files...` from Qt Creator’s Projects view. Keep code used solely for verification out of the main project.

<div class="page-break"></div>

<!-- page -->
# 4. When to Use Qt Creator MCP Server

Qt Creator MCP Server is especially useful when AI can work directly with the actual state inside Qt Creator. Alongside generating code, it can use information from the open project, build results, Issues, test results, and debug sessions.

## 4.1 Fixing Build Issues

With Qt Creator MCP Server, an AI agent can retrieve build errors from Qt Creator’s Issues view. An error may include information that helps determine a fix, such as a message, file, line number, or candidate symbol.

```text
1. Open the main project in Qt Creator.
2. Build it through Qt Creator MCP Server.
3. Have the AI retrieve the issues.
4. Have the AI inspect the relevant files.
5. Have the AI or the developer make the fix.
6. Apply the fix in Qt Creator and rebuild.
```

This workflow eliminates the need for someone to copy build errors and paste them into the AI. The AI can refer directly to the build results that Qt Creator sees, identify a likely cause, and then inspect the relevant files.

```mermaid
flowchart LR
    Build[Qt Creator build]
    Issues[Issues view]
    AI[AI / Codex]
    File[Relevant file]
    Rebuild[Rebuild]

    Build --> Issues
    Issues -->|Retrieve via MCP| AI
    AI -->|Check the file and line number| File
    File -->|Fix| Rebuild
    Rebuild --> Issues
```

## 4.2 How It Differs from Qt AI Assistant

Qt AI Assistant is primarily used to suggest changes to code selected in the Qt Creator editor. The developer selects the relevant code and asks the AI for help using a command such as `/fix`.

Qt Creator MCP Server gives an external AI agent access to Qt Creator’s builds, Issues, files, debugging, and tests. The agent can start with a build result, read the relevant files, make a fix, and verify it again in Qt Creator.

| Aspect | Qt AI Assistant | Qt Creator MCP Server |
|---|---|---|
| Primary starting point | Code selected in the editor | Build, Issues, debug, and test state |
| Who performs the work | AI assistant within Qt Creator | External AI agent |
| Best suited to | Helping fix selected code | Investigating issues across different aspects of project state |
| Relationship to icpp | No direct integration needed | Use icpp to try a small reproduction when needed |

## 4.3 Points to Watch

When an external AI agent modifies a file on disk, Qt Creator’s editor buffer may still contain an older version. In that case, verify that the editor is in sync by reopening the relevant file in Qt Creator or by closing and reopening it through MCP.

The Issues view may also retain errors from an earlier build. When making automated assessments, check the contents of the files on disk, the results of a fresh build, and, when needed, the debug and test state alongside the Issues view.

| Issue | What to do |
|---|---|
| Qt Creator’s editor buffer is out of date | Reopen the file and verify that it is in sync. |
| The Issues view retains old errors | Rebuild and compare the results with the contents of the files on disk. |
| The workflow has only been tried on a simple typo | Check whether it also works in cases involving more of the project’s state. |
| Too much project context is brought into icpp | Investigate project-dependent problems through Qt Creator MCP Server. |

<div class="page-break"></div>

<!-- page -->
# 5. Choosing a Tool for Debugging

Qt Creator MCP Server is suited to situations where reading the source alone does not provide enough information about what happens at runtime.

| Situation | Primary tool |
|---|---|
| The code works in a Debug build but breaks in a Release build | Qt Creator MCP Server |
| The behavior depends on the kit or build directory | Qt Creator MCP Server |
| You want to stop at a breakpoint and inspect local variables | Qt Creator MCP Server |
| You want to see the call stack or the actual call path | Qt Creator MCP Server |
| You want to evaluate an expression to inspect an object’s state | Qt Creator MCP Server |
| You want to isolate the behavior of a small QObject or QWidget | icpp |
| You want to create a small reproduction of signal and slot behavior | icpp |
| You want to work with a widget property using `.inspect` | icpp |

With Qt Creator MCP Server, use a debug session, breakpoints, call stacks, variables, and expression evaluation together to observe the main project’s runtime state.

In icpp, create a small reproduction isolated from the main project. For example, use a short snippet to check a signal-slot connection, the behavior of a `Q_PROPERTY`, the initial state of a widget, or an `objectName` in a `.ui` file.

<div class="page-break"></div>

<!-- page -->
# 6. Investigating Test Failures

The MCP Server in Qt Creator 20 gives AI access to AutoTest information. When investigating a test failure, start by using Qt Creator MCP Server to see the actual failure in the main project.

```text
1. Run the tests through Qt Creator MCP Server.
2. Check which test failed and read its failure message.
3. If needed, pause execution in a debug session and inspect the variables.
4. Reproduce only the logic that can be isolated in a small example in icpp.
5. Apply the fix to the main project and rerun the tests in Qt Creator.
```

icpp is not a test runner. Use Qt Creator to work with the test list, fixtures, side effects from tests that run before or after the failing test, and Qt Creator’s AutoTest state.

icpp is useful when you can isolate a small piece of logic that causes the failure.

```text
icpp[qtcling]> .e scratch/case.cpp
icpp[qtcling]> .r
icpp[qtcling]> checkSmallCase()
```

Investigate failures that occur only in the main project using Qt Creator MCP Server’s debugging and testing features.

<div class="page-break"></div>

<!-- page -->
# 7. Checking `.ui`, `.qrc`, and `.ts` Files

icpp is suited to quick checks involving files generated by Qt tools.

## 7.1 `.ui`

```text
icpp[qtcling]> .new ui WidgetForm
icpp[qtcling]> .designer widgetform.ui
# Save in Designer
icpp[qtcling]> .gen
icpp[qtcling]> .uiinfo widgetform.ui
```

Use `.uiinfo` to check the `objectName`, and include `ui_widgetform.h` in the C++ code. The `ui_*.h` files are generated, so leave them untouched.

## 7.2 `.qrc`

```text
icpp[qtcling]> .new qrc resources
icpp[qtcling]> .qrc creator resources.qrc
# Save in Qt Creator's Resource Editor
icpp[qtcling]> .gen
```

To use Qt Creator’s Resource Editor, run `.qrc creator` or `.qtc`. If text editing is sufficient, use `.qrc resources.qrc`.

## 7.3 `.ts`

```text
icpp[qtcling]> .! lupdate *.cpp -ts app_ja.ts
icpp[qtcling]> .linguist app_ja.ts
# Translate and save in Linguist
icpp[qtcling]> .! lrelease app_ja.ts
icpp[qtcling]> .gen
```

`.gen` does not run `lrelease`. For translation work, run the standard Qt commands explicitly with `.!`.

<div class="page-break"></div>

<!-- page -->
# 8. Where to Draw the Line

Keep the following features out of icpp.

| Feature to leave out | Reason |
|---|---|
| Interpretation of the Qt Creator project model | Qt Creator already has the project model. |
| Kit and build configuration management | Qt Creator maintains the actual state. |
| Debugger integration | Qt Creator MCP Server handles this. |
| Test runner | Qt Creator AutoTest and MCP Server handle this. |
| Direct integration of Qt Creator MCP Server | icpp could easily turn into a project helper. |
| GUI REPL | This would overlap with the roles of existing Qt tools. |

icpp’s role is clearer when it remains a REPL for quick checks alongside Qt Creator.

```mermaid
flowchart TB
    subgraph QtCreator[Qt Creator]
        ProjectModel[project model]
        Kit[Kit / build config]
        Debugger[debugger]
        AutoTest[test runner]
    end

    subgraph IcppSide[icpp]
        Repl[CLI REPL]
        Files[Registered files]
        QtGen[.gen / run_all]
        Inspect[.inspect / .widgets / .uiinfo]
    end

    ProjectModel -.Keep out of icpp.-> IcppSide
    Kit -.Keep out of icpp.-> IcppSide
    Debugger -.Keep out of icpp.-> IcppSide
    AutoTest -.Keep out of icpp.-> IcppSide
```

<div class="page-break"></div>

<!-- page -->
# 9. Typical Examples

## 9.1 Signals and Slots May Be Firing in an Unexpected Order

If you need to see the actual order in the main project, use Qt Creator MCP Server to inspect breakpoints, call stacks, and variables.

If you can reproduce the behavior in a small example, create a minimal QObject or QWidget in icpp and check it there.

```text
icpp[qtcling]> .new widget SignalDemo
icpp[qtcling]> .add signaldemo.cpp
icpp[qtcling]> .gen
icpp[qtcling]> static auto w = go();
icpp[qtcling]> w->show();
```

## 9.2 The `objectName` in a `.ui` File Does Not Match the C++ Reference

In icpp, use `.uiinfo` to check the actual `objectName` in the `.ui` file.

```text
icpp[qtcling]> .uiinfo form.ui
```

If the mismatch appears as a build issue in the main project, use Qt Creator MCP Server to check the file and line number reported for the issue, then use icpp to check the name in the `.ui` file.

## 9.3 Checking a Small Conversion Function That Causes a Test Failure

Use Qt Creator MCP Server to identify the failing test. If you can isolate the function, use icpp to try inputs and check the outputs.

```text
icpp[qtcling]> .e scratch/convert_case.cpp
icpp[qtcling]> .r
icpp[qtcling]> convertCase(input)
```

If the failure depends on fixtures, test order, or AutoTest state, keep the investigation in Qt Creator MCP Server and use its debugging and testing features.

<div class="page-break"></div>

<!-- page -->
# 10. Summary

Qt Creator MCP Server and icpp serve different purposes.

```text
Qt Creator MCP Server:
  Inspect the actual build, debug, and test state of the main project.

icpp:
  Try out small Qt/C++ components separately.

Qt Creator:
  Integrate adopted code into the main project, then build, debug, and test it.
```

There is no need to incorporate Qt Creator MCP Server features into icpp. Use Qt Creator 20’s debugging and testing enhancements in Qt Creator and keep icpp lightweight as a command-line REPL.
