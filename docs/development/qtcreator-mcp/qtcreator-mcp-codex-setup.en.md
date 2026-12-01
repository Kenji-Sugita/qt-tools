# Configure Codex CLI to Use the Qt Creator MCP Server

This procedure shows how to connect Codex CLI to Qt Creator’s SSE MCP Server.

This example also assumes Qt Creator 19.0.0 and the legacy HTTP+SSE transport. Refer to the accompanying `qtcreator-mcp-install.en.md` for version details and the scope of verification. For the current version, see the [official Qt Creator documentation](https://doc.qt.io/qtcreator/creator-how-to-mcp-server.html). The current version’s configuration and a live connection were not tested for this guide.

## Prerequisites

Check that the Qt Creator MCP Server is running.

    Tools
    -> MCP Server
    -> About MCP Server

The following URL is used in this legacy setup example. Check the actual listening address and port.

    http://127.0.0.1:3001/sse

## Install mcp-proxy

Use `mcp-proxy` to connect Codex CLI to Qt Creator’s SSE MCP Server.

The following example uses MacPorts on macOS. If you already have the required tools, skip reinstalling them. Use an installation method approved by your organization. This example bridges the legacy HTTP+SSE connection to stdio. A direct Streamable HTTP connection is a separate setup.

Install `pipx` using MacPorts.

    sudo port selfupdate
    sudo port install pipx

If you are in a root shell, return to your regular user account.

    exit

Install `mcp-proxy` as your regular user.

    pipx install mcp-proxy

Check where `mcp-proxy` is installed.

    command -v mcp-proxy

If the command does not find it on your PATH, check the following location.

    ~/.local/bin/mcp-proxy

## Register the MCP Server with Codex CLI

If `mcp-proxy` is on your PATH, run the following command.

    codex mcp add qtcreator -- mcp-proxy http://127.0.0.1:3001/sse

If it is not on your PATH, use the full path.

    codex mcp add qtcreator -- ~/.local/bin/mcp-proxy http://127.0.0.1:3001/sse

Check that the server is registered.

    codex mcp list

Example output follows.

    Name       Command                             Args                       Env  Cwd  Status   Auth
    qtcreator  /Users/<user>/.local/bin/mcp-proxy  http://127.0.0.1:3001/sse  -    -    enabled  Unsupported

## Restart Codex CLI

After adding the MCP server, exit Codex CLI and start it again.

    /quit

You can also press Ctrl-D to exit.

Then start Codex CLI again.

    codex

## Verify the Connection

After starting Codex CLI, enter the following prompt.

    Use Qt Creator MCP to run list_projects.

If the connection works, the server returns a list of the projects loaded in Qt Creator.

The following output is for illustration.

    Projects:
    - example-project-a
    - example-project-b

## Common Prompts

Check the current project.

    Use Qt Creator MCP to check the current project.

Check the current build configuration.

    Use Qt Creator MCP to check the current build configuration.

Run a build in Qt Creator.

    Use Qt Creator MCP to run build.

Check the Issues pane.

    Use Qt Creator MCP to run list_issues.

Run a build and check the Issues pane.

    Use Qt Creator MCP to run a build and check the Issues pane.
