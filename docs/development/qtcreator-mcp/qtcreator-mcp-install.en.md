# Verifying the Qt Creator MCP Server Installation

This example shows an older procedure based on Qt Creator 19.0.0 and the macOS installation paths listed below. The procedure was not rerun on that version for this document. The screens and port settings differ in the current version, so check the official documentation for the version you are using and confirm the actual connection URL.

For the current version’s settings, see the [official Qt Creator documentation](https://doc.qt.io/qtcreator/creator-how-to-mcp-server.html). Do not apply this older procedure as written to the current version.

## Prerequisites

Qt Creator is installed at the following location.

    /usr/local/qt/Qt/Qt Creator.app

Qt Creator 19.0.0 includes the MCP Server plugin.

    /usr/local/qt/Qt/Qt Creator.app/Contents/PlugIns/qtcreator/libmcpserver.dylib

## Launch Qt Creator

    open "/usr/local/qt/Qt/Qt Creator.app"

## Enable the MCP Server Extension

In the Qt Creator UI, follow these steps.

    Extensions
    -> MCP Server
    -> Active
    -> Restart Now

## Check the MCP Server Status

In the Qt Creator UI, open the following menu item.

    Tools
    -> MCP Server
    -> About MCP Server

The server is working if you see the following message.

    MCP Server is running
    The MCP server is active on port 3001 and accepting connections.

## MCP Server URL

This older procedure uses the following URL. When connecting, confirm the actual address and port the server is listening on.

    http://127.0.0.1:3001/sse

## Change the Port

If `3001` is already in use, set `MCP_SERVER_PORT` before launching Qt Creator.

    MCP_SERVER_PORT=3002 "/usr/local/qt/Qt/Qt Creator.app/Contents/MacOS/Qt Creator"

The URL in this case is as follows.

    http://127.0.0.1:3002/sse
