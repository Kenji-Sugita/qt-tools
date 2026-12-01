# Control Qt Creator from Codex CLI with MCP

This guide explains how to control Qt Creator from Codex CLI using the Qt Creator MCP Server.

Like the installation guide, this example assumes Qt Creator 19.0.0 and the legacy HTTP+SSE connection. See the accompanying `qtcreator-mcp-install.en.md` for the version used and the scope of verification. Consult the [official Qt Creator documentation](https://doc.qt.io/qtcreator/creator-how-to-mcp-server.html) for the current version. Configuration and live connectivity for the current version were not tested for this guide.

## Prerequisites

Verify that the Qt Creator MCP Server is running.

    Tools
    -> MCP Server
    -> About MCP Server

Verify that the `qtcreator` MCP server is registered with Codex CLI.

    codex mcp list

`enabled` indicates that the server is enabled in the configuration. Verify that the connection and initialization succeed, check the list of available tools, and confirm that a read operation succeeds. Before building or running, also confirm the target project and build configuration.

## Basic Operations

You can ask Codex to perform operations in natural language without specifying tool names directly.

### List Projects

    What projects are available?

To specify the tool name explicitly, use this prompt.

    Run list_projects using Qt Creator MCP.

### Check the Current Project

    What is the current project?

### Check the Current Build Configuration

    What is the current build configuration?

### Build the Project

    Build the project.

### Check Issues

    Check Issues.

### Build the Project and Check Issues

    Build the project and check Issues.

## Advanced Operations

### Switch Build Configurations

Check which build configurations are available.

    What build configurations are available?

Switch to the specified build configuration.

    Switch to the Debug configuration.

You can also use this prompt.

    Switch to the Release configuration.

### Run the Project

    Run the project.

### Start Debugging

    Start debugging.

### Ask for an Explanation of Issues

    Check the errors and warnings in Issues and explain what caused them.

### Fix Issues and Rebuild

    Review the entries in Issues, make the necessary fixes, and then rebuild.

### Open a File in Qt Creator

    Open src/main.cpp in Qt Creator.

### Check Which Files Are Open

    What files are open?

### List Sessions

    List the Qt Creator sessions.

### Switch Sessions

    Load the default session.

## Operation Reference

| Task | Example prompt for Codex | Corresponding MCP tool |
|---|---|---|
| List projects | What projects are available? | `list_projects` |
| Check the current project | What is the current project? | `get_current_project` |
| List build configurations | What build configurations are available? | `list_build_configs` |
| Check the current build configuration | What is the current build configuration? | `get_current_build_config` |
| Switch build configurations | Switch to the Debug configuration. | `switch_build_config` |
| Build the project | Build the project. | `build` |
| Run the project | Run the project. | `run_project` |
| Start debugging | Start debugging. | `debug` |
| Check Issues | Check Issues. | `list_issues` |
| Check the build status | Check the build status. | `get_build_status` |
| Open a file | Open src/main.cpp in Qt Creator. | `open_file` |
| Check which files are open | What files are open? | `list_open_files` |
| List sessions | List the sessions. | `list_sessions` |
| Load a session | Load the default session. | `load_session` |
| Save a session | Save the current session. | `save_session` |

## Specify Tool Names Explicitly

Natural language is usually sufficient, but specifying the tool name makes your intent clear when checking the connection or troubleshooting.

Here are some example prompts.

    Run list_projects using Qt Creator MCP.
    Run get_current_project using Qt Creator MCP.
    Run list_issues using Qt Creator MCP.

## Notes

The Qt Creator MCP Server is available only while Qt Creator is running.

After adding an MCP server to Codex CLI, restart Codex CLI.

Build and run operations use the project and build configuration currently selected in Qt Creator.

Before fixing errors, review the entries in Issues and inspect the relevant source code.
