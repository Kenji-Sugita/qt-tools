# Whiteboard App Shared Implementation Constraints

This file is the source of truth for the implementation constraints shared across all parts of the specification workflow.
When generating implementation prompts, reference or incorporate these constraints instead of duplicating them in individual `source_memo.md` files.

## Platform Compatibility

- Wherever differences in the OS, compiler, or Qt platform implementation affect behavior or build results, document the affected environments, the cause, the scope of the adjustment, and its impact on the existing specifications.
- Apply platform-specific workarounds only where needed and preserve existing behavior in other environments.
- Treat workarounds as implementation constraints that preserve the existing specifications, not as specification changes.
- Whenever possible, centralize platform-specific workarounds in a small, dedicated compatibility helper or library instead of scattering them throughout the UI implementation or business logic.
- If a compatibility helper or library already exists, reuse it for similar platform-specific handling and retain it when regenerating the code.
- Do not assume that code generated and verified on macOS/Linux will build as-is or behave identically on Windows/MSVC. Verify any areas where platform differences are suspected on Windows/MSVC as well.
- The code must also build on Windows/MSVC.
- On macOS, set the default value of `CMAKE_OSX_ARCHITECTURES` to `arm64;x86_64` and
  build a universal binary. The Qt build used must include the same architectures.
- Scope the universal binary settings to the macOS CMake configuration and keep them out of Windows/Linux builds.
- For static class defaults of Qt types such as `QColor` and `QFont`, a `static const Type name;` declaration alone is insufficient.
- If a default value is exposed as a class constant, initialize it in the header using C++17 `inline static const`.

## Qt Widgets Layout Item Rectangles

- Allow for the possibility that widget rectangles and layout item rectangles differ
  in Qt Widgets on macOS.
- For toolbars that perform custom calculations based on actual widget rectangles, normalize the layout item rectangles
  on macOS only by setting `Qt::WA_LayoutUsesWidgetRect` on managed controls in the shared registration routine.
- Use the custom-calculated item widths only to determine where rows wrap. After placing the items, determine the final panel width
  from the outer `QVBoxLayout::sizeHint()` and the frame width. Avoid passing the layout a fixed width larger than required,
  as this would cause `qGeomCalc()` to distribute the extra space implicitly.
- Use a `QHBoxLayout` without spacers for each wrapped row and left-align short rows. Do not use a
  `QGridLayout` in the expanded panel because it shares column widths across rows.
- Offscreen tests alone may fail to reproduce the native style's layout item margins.
  In addition to testing the shared logic, verify the left and right margins using actual widget coordinates in the macOS Cocoa environment.

## MCP Server

- Provide MCP support through a minimal implementation specific to WhiteboardApp, without depending on an external qtmcpserver source tree.
- Implement `WhiteboardMcpController` as a JSON-RPC dispatcher that handles only the required subset of
  `initialize`, `tools/list`, `tools/call`, and `notifications/initialized`.
- On normal startup, use Streamable HTTP via Qt HttpServer as the MCP transport and listen only on
  `127.0.0.1:8765/mcp`. Reject any Origin other than a localhost origin.
- When launched with `--mcp`, start only the standard input/output transport for compatibility and
  reserve stdout for MCP JSON. Do not write log messages to stdout.
- Read-only tools require no approval. Tools that modify documents must require user approval in the Qt GUI.
- Preserve the existing schema version and keys in saved JSON when adding MCP support.
- Use `whiteboard-app/VERSION` as the source of truth for the version and accept only the semantic version format
  `major.minor.patch`. Record release changes in `whiteboard-app/CHANGELOG.md`.
- Treat `whiteboard-app.zip` at the repository root as a generated artifact for local verification and keep it out of Git.
  Create the official source release ZIP at `whiteboard-app/release/whiteboard-app-<version>-source.zip` with
  `whiteboard-app-<version>/` as the top-level directory inside the ZIP. Exclude `DECISIONS.md`, `NEXT.md`,
  `backlog.md`, `docs/`, and `release/` from the source release ZIP.

## QColorDialog and Fill Colors on Windows

- On Windows, when `QColorDialog::getColor()` is called with an initial color whose alpha is 0 and with `QColorDialog::ShowAlphaChannel` enabled, the returned color may still have an alpha of 0 even after the user selects a color.
- When selecting a fill color on Windows, if the initial fill color is transparent, adjust the alpha of the initial color passed to the dialog so that the color is visible.
- Apply the adjustment only to the initial color passed to `QColorDialog::getColor()`. Save the color returned by the dialog as-is, including an alpha of 0.
- Do not automatically change an alpha of 0 to 255 in the returned color. Preserve the user's choice if they selected transparency.
- Apply this adjustment only on Windows.
- Preserve the ability to select transparency. Saving an alpha of 0 is allowed when it results from selecting transparency.
- This constraint addresses Windows-specific behavior in `QColorDialog` and preserves the existing specification that treats a transparent fill as "no fill."
- Centralize the Windows adjustment for the fill color dialog in `PlatformColorDialog` to avoid duplicating the same platform-specific logic in the UI.
