# Whiteboard App Implementation Design Contract

This file is the source of truth for the implementation design to preserve when regenerating code from the specifications.
Because the functional specifications alone can lead to a different implementation during regeneration, this file establishes the division of responsibilities,
state transitions, storage formats, and UI structure to retain from the current implementation.

## Purpose

- `source_memo.md` and `specs/*.md` define the external specifications.
- `implementation_constraints.md` defines environment dependencies and cross-cutting implementation constraints.
- This file defines the implementation design contract for preserving the existing implementation's structure,
  responsibilities, and interaction states during regeneration.
- Do not add convenience features or structural changes beyond those specified here. If a structural change is necessary,
  update this contract first.

## Directory and Target Structure

- Split the source files between `include/` and `src/`.
- Follow the one-class-per-file convention. Do not combine multiple classes in one file.
- Maintain the following CMake target structure.
  - `WhiteboardCore`: UI-independent business logic.
  - `WhiteboardPlatform`: Small platform-specific compatibility helpers.
  - `WhiteboardApp`: The Qt Widgets GUI.
  - `WhiteboardCoreDrawingTest`: Qt Test for `BoardModel` tool selection, adding drawing elements, basic shapes, and line selection.
  - `WhiteboardCoreStyleTest`: Qt Test for `BoardModel` color, fill, line width, line style, fonts, and text updates.
  - `WhiteboardCoreCurveTest`: Qt Test for `BoardModel` polylines, Bézier curves, endpoints, bend points, and closing and opening paths.
  - `WhiteboardCoreSelectionTest`: Qt Test for `BoardModel` selection, multiple selection, moving, resizing, scaling, grouping, stacking order, and deletion.
  - `WhiteboardCoreDocumentTest`: Qt Test for `BoardModel` undo/redo, zoom, pages, saving, and loading.
  - `WhiteboardImageExporterTest`: Qt Test for PNG/SVG export bounds, backgrounds, selected elements, SVG IDs, extensions, and file saving.
  - `WhiteboardImageImporterTest`: Qt Test for PNG/JPEG/BMP/SVG import, QImage import, SVG-to-PNG conversion, and saving and loading image elements.
  - `WhiteboardImageExportDialogTest`: Qt Test for the image export settings dialog's default values and controls.
  - `WhiteboardPersistentToolBarTest`: Qt Test that verifies the toolbar extension panel opens and closes on click, stays open when the pointer leaves,
    supports interaction with its items, and repositions on resize.
  - `WhiteboardCanvasCurveTest`: Qt Test for polyline and Bézier curve operations in `CanvasWidget`.
  - `WhiteboardCanvasShapeTextTest`: Qt Test for shape dragging, text editing, and rendering in `CanvasWidget`.
  - `WhiteboardCanvasSelectionTest`: Qt Test for selection, vertex movement, shortcuts, and adding and deleting points in `CanvasWidget`.
  - `WhiteboardMcpTest`: Qt Test for MCP tool exposure, applying a diagram in a single operation, PNG rendering, undo, and input rejection.
  - `WhiteboardMcpHttpTest`: Qt Test for Streamable HTTP connection restrictions, sessions, protocol version, and applying diagrams.
- `WhiteboardCore` depends on `Qt6::Core`, `Qt6::Gui`, and `Qt6::Svg` and has no dependency on `Qt6::Widgets`.
- `WhiteboardPlatform` may depend on `Qt6::Widgets`.
- `WhiteboardApp` and `WhiteboardCanvas*Test` depend on `WhiteboardCore` and `Qt6::Widgets`.
- `WhiteboardApp`, `WhiteboardMcpTest`, and `WhiteboardMcpHttpTest` have no dependency on the external qtmcpserver.
  `WhiteboardMcpController` handles MCP JSON-RPC processing and newline framing over stdio.
- `WhiteboardApp` and `WhiteboardMcpHttpTest` depend on `Qt6::HttpServer` and `Qt6::Network`.
- `WhiteboardCore*Test` depends on `WhiteboardCore` and `Qt6::Test` and has no dependency on `Qt6::Widgets`.
- Use the `VERSION` file as the source of truth for the version and propagate it to the CMake project version, the `WHITEBOARD_APP_VERSION`
  compile definition, the application version, and MCP `serverInfo.version`.
- Record release changes in `CHANGELOG.md`.
- The `whiteboard-app.zip` at the repository root is a generated artifact for local verification and is untracked by Git. Place the official
  source release ZIP at `release/whiteboard-app-<version>-source.zip`. Exclude `DECISIONS.md`,
  `NEXT.md`, `backlog.md`, `docs/`, and `release/` from the source release ZIP.
- Register the icon assets under the `/` prefix with `qt_add_resources()`, including `assets/icons/*.svg` and
  `assets/appicon/whiteboard-app-icon.png`.
- Include `assets/appicon/WhiteboardApp.icns` in the macOS bundle and configure it through
  `MACOSX_BUNDLE_ICON_FILE`.
- On macOS, default `CMAKE_OSX_ARCHITECTURES` to `arm64;x86_64` and build a
  universal binary for Apple Silicon and Intel Macs.
  Apply this setting only on macOS so that Windows/Linux build settings are unaffected.

## Class Responsibilities

### `BoardModel`

- Serve as the central component for UI-independent business logic.
- Hold the `BoardDocument` and manage pages, settings, drawing elements, selection state, and undo/redo.
- Assign persistent IDs issued by `BoardDocument` to new drawing elements, pasted elements, and elements added when applying an MCP diagram.
- Store line endpoint connections as target IDs on `DrawingElement`. Use `BoardModel::refreshConnectors()` to recalculate endpoint coordinates from the target elements on the current page.
- Represent connected lines using the existing `ElementType::Line`. Do not add a dedicated drawing element type or tool.
- When a start or end point falls on a rectangle, rounded rectangle, ellipse, circle, text element, or image, `addLine()` sets the target ID for that endpoint and snaps it to the target's boundary.
- Call `refreshConnectors()` after moving, resizing, rotating, scaling, or deleting a target element, or after changing its text size or corner radius. Update the endpoints to follow their targets or clear any connection IDs that are no longer valid.
- When the user manually moves a line endpoint and releases it over a shape, set its connection ID to that shape, whether or not the endpoint was previously connected. If the user releases it outside a shape, leave that endpoint's connection ID cleared. When resizing a line, clear the connection ID for the endpoint being resized.
- When pasting or applying an MCP diagram, treat incoming element IDs as temporary and remap connection target IDs to the assigned persistent IDs. Clear a connection if its target is absent from the same input batch and, in Append mode, from the existing page.
- Do not persist selection state. Clear the selection on `loadFromFile()`, when switching pages, on undo/redo, and when
  switching to a tool that does not support selection.
- Store the multiple selection in `m_selectedElementIndexes` and the focused element in `m_selectedElementIndex`.
- Preserve the existing public API functions for single and multiple selection in `BoardModel.h`.
- Use `beginSelectionEdit()` and `endSelectionEdit()` to manage the edit lifecycle and group continuous updates during a drag
  into 1 undo snapshot.
- Call `pushUndoState()` before making a change and call `clearRedoState()` only when a change takes effect.
- When performing undo or redo, clear the selection and restore a snapshot of the entire document.
- When the current page is locked, prevent adding or deleting drawing elements, pasting, moving, resizing, editing vertices,
  changing text or styles, grouping, undo/redo, and deleting the page.

### `BoardDocument`

- Store the page array, current page index, and `BoardSettings`.
- Keep the next drawing element ID counter and assign IDs in the format `element-1`, `element-2`.
- When loading a document or receiving one from an external source, preserve existing unique IDs and assign new IDs only where they are missing or duplicated.
- Limit the document to a maximum of 20 pages.
- If the page array becomes empty, restore it to 1 blank page.
- Provide const and non-const `currentPage()` accessors for `BoardModel` to use when operating on the current page.

### `Page`

- Store the drawing element array.
- Store `locked`. A locked page supports selection and copying, while its contents are protected from modification.
- Handle point and rectangle hit testing, and update the element array when adding one or more elements, deleting elements, or reordering them.
- `hitTest()` checks elements from the end of the array to the beginning so that the frontmost element takes priority when elements overlap.
- `hitTestRect()` selects elements whose bounds are fully contained within the rubber-band rectangle.

### `DrawingElement`

- Store the persistent ID, type, points, rectangle, text, image data, image MIME type, color, fill, line width, rounded rectangle corner radius,
  line style, font, closed state for polylines and Bézier curves, arrowheads, line endpoint connection target IDs, and arc angles for 1 drawing element.
- Implement `bounds()`, `moveBy()`, `resizeTo()`, `intersects()`, and JSON conversion.
- Always normalize circle and arc bounds to a square. Use the shorter side as the square's side length and anchor it at the top-left corner.
- Treat Bézier curves as smooth curves through the supplied points. With 2 points, use a straight line. With 3 or more points,
  convert each segment to a `cubicTo` call using a Catmull-Rom-style approach.
- For arc selection, use `QPainterPathStroker` to widen the arc path before hit testing.
- For closed polylines and Bézier curves with a fill alpha greater than 0, enable interior hit testing as well.
- Image elements have rectangular geometry. Store their Base64-encoded PNG data in `imageData` and their MIME type in
  `imageMimeType`.

### `DrawingRenderer`

- Handle the `QPainter` rendering of `DrawingElement` shared by on-screen display and PNG export.
- Apply the same rendering rules to freehand curves, straight lines, polylines, Bézier curves, rectangles, rounded rectangles, ellipses, circles,
  arcs, text, images, fills, dotted lines, rotation, and endpoint arrowheads.
- Keep the rendering implementation shared between `CanvasWidget` and `ImageExporter`.

### `ImageExporter`

- Belong to `WhiteboardCore` and handle PNG/SVG export of the current page without depending on Qt Widgets.
- If the selection index list is empty, export all elements. Otherwise, export only the selected elements. In both cases, preserve
  the page's stacking order.
- Use `DrawingRenderer` to render to a temporary transparent image, then scan for the bounds of pixels with nonzero alpha.
  Add a 1px margin around those bounds to prevent clipping from line width, rotation, arrowheads, or antialiasing.
  Use the same integer-coordinate bounds for PNG and SVG.
- For PNG, render to a `QImage` at 1px per canvas coordinate unit.
- Generate SVG as a string, representing regular drawing elements as vectors and embedding only image elements as
  `<image>` elements with Base64 data URIs.
  If a drawing element has a persistent ID, use it as the `id` of the outer SVG `g`. Only for directly created elements without an ID,
  generate a fallback ID from the element type and its 1-based index on the page.
- Use `QSaveFile` for writes so that a partially written PNG or SVG is never left as the final file.
- If the file has no extension, append the extension for the selected format. If it ends in `.png` or `.svg`,
  use the format indicated by the extension, matching it case-insensitively.

### `ImageExportDialog`

- Use a modal dialog to choose PNG or SVG and a transparent or white background.
- Default to PNG and a transparent background.
- Use a standard `QDialogButtonBox` for the "Save" and "Cancel" buttons.

### `ImageImporter`

- Belong to `WhiteboardCore` and handle PNG, JPEG, BMP, and SVG file imports without depending on Qt Widgets.
- Read PNG, JPEG, and BMP files with `QImageReader`, and render SVG files to PNG images with `QSvgRenderer`.
- Accept images from the OS clipboard or dropped image MIME data as `QImage` input and convert them to the same PNG-backed image elements.
- Use Base64-encoded PNG as the internal storage format for all images and set each image element's `imageMimeType` to `image/png`.
- For file selection and paste, base initial placement on the center of the visible area. For drag and drop, use the drop location. Scale down only images that are too large to fit on the canvas. Leave smaller images at their original size.

### `CanvasWidget`

- Handles canvas rendering and the state machine for mouse and keyboard operations.
- Renders and manipulates `BoardModel` business state directly. After a change, calls `notifyChanged()` to trigger a redraw, update the size, and invoke the change callback.
- Keeps transient interaction state in `CanvasWidget`. Keeps transient rendering state out of `BoardModel`.
- Transient state to maintain:
  - The current pen stroke.
  - The point sequence of the polyline being entered.
  - The point sequence of the Bézier curve being entered.
  - The existing point sequence when extending a polyline or Bézier curve, and whether the extension is at the start or end.
  - The drag start point, current point, and last drag point.
  - The rubber-band rectangle.
  - The initial resize rectangle, anchor, and handle type.
  - The rotation center, drag start angle, and displayed angle.
  - The `DragMode` for moving the selection, resizing, rotating, moving vertices, changing arc angles, and rubber-band selection.
  - The in-place text editor and the flag indicating whether an existing text element is being edited.
- Keep `CanvasWidget` as a `QWidget` subclass. Do not replace it with another architecture such as QGraphicsView.
- When image saving begins, commit any in-place text edit with `commitPendingTextEdit()`.
  Exclude previews of polylines, Bézier curves, and shapes still being created because they have yet to be applied to the model.

### `MainWindow`

- Handles the application-wide UI, toolbar, menus, shortcuts, saving and loading, and persistence of the window size.
- Owns `BoardModel` and `CanvasWidget`.
- `MainWindow` stores the internal clipboard for copy and paste as a `QVector<DrawingElement>`.
  `Paste` prioritizes content copied within the app. If there is no such content, it pastes an image from the OS clipboard as an image element.
- Use a parent `QWidget` as the central widget to support overlays. Place the `QScrollArea` in that parent with a `QGridLayout` and manually position the floating action buttons at the right edge of the same parent `QWidget`.
  Do not pass the `QScrollArea` directly to `setCentralWidget()`.
- Use the `MainWindow` event filter and 2 `QTimer` instances to show tool button help after 2 seconds and hide it after 3 seconds.
- On normal startup, start `WhiteboardMcpHttpServer` at `127.0.0.1:8765/mcp`.
  When `--mcp` is specified, start only the compatibility `WhiteboardMcpController` that uses standard input and output.
- Automatically approve MCP diagram application (`whiteboard/diagram/apply`) in all modes.
  Use `QMessageBox` to obtain user approval before updating or deleting elements, applying combined changes, adding, deleting, or locking pages, saving image files, or performing Undo/Redo. After a change, call the standard save routine.
  If the HTTP server fails to start, issue a warning and continue launching the GUI.
- Order the menu bar as File, Edit, and Help, and put `Import Image...` and `Save Image...` in the File menu.
  Disable `Import Image...` while the page is locked and call the standard save routine after a successful import.
  The canvas accepts drag-and-drop of supported image files and rejects drops while the page is locked or when the dropped content is not an image.
  Enable the image save action when the current page contains elements or an uncommitted text editor is open.
  Keep the action enabled under those conditions even when the page is locked.
- `Save Image...` shows a standard `QFileDialog` after `ImageExportDialog`.
  Use the selected format to set the initial filter and default extension, and let `QFileDialog` handle overwrite confirmation.
- If the extension is unsupported, wait until the user specifies PNG/SVG before saving. If saving fails, let the user choose Retry or Cancel while retaining the same settings, destination, and selected elements.

### `WhiteboardMcpController`

- Provides a minimal MCP JSON-RPC dispatcher for WhiteboardApp, processing messages over standard input and output or for 1 HTTP session.
- Exposes only app-specific tools and uses neither external qtmcpserver nor generic QObject/QEvent operation APIs.
- Limits the public tools to 16 Whiteboard-specific tools covering state and element listing, batch element updates and deletions by persistent ID, page listing, switching, addition, deletion, and locking, batch diagram application, current-page PNG, PNG/SVG retrieval and saving, Undo/Redo, and combined element changes.
- Handles only the MCP methods `initialize`, `tools/list`, `tools/call`, and `notifications/initialized`, returning a JSON-RPC error for any other method.
- Handles conversion between MCP JSON and `DrawingElement` and validates input limits and canvas bounds.
- MCP `whiteboard/diagram/apply` accepts arbitrary `id` values and, for straight lines only, `startConnectionElementId` and `endConnectionElementId`.
  Input `id` values serve as temporary references. Replace them with IDs allocated by `BoardDocument` before saving.
- When applying a diagram, convert and validate all input before calling `BoardModel::applyElementsToPage()` exactly 1 time.
- Element updates and deletions target the current page. Validate all IDs and changes before applying them to `BoardModel` as a batch.
  Leave `id` and `type` unchanged and treat 1 successful call as 1 Undo step.
- Increase `BoardDocument::revision` monotonically with each document change and each Undo/Redo operation, and persist it in the saved JSON.
  Verify that `expectedRevision` matches before applying element updates, deletions, or combined changes.
- A combined change processes additions keyed by `clientId` and updates and deletions keyed by persistent ID in one batch, then returns the mapping from `clientId` values to the IDs allocated for the added elements.
- When switching pages, use a callback to save the scroll position and refresh the display just as `MainWindow` does during normal operation.
- Notify `MainWindow` via callbacks to update the GUI and save. The controller does not perform these operations directly.

### `WhiteboardMcpHttpServer`

- Use Qt HttpServer to provide Streamable HTTP at `/mcp` on the loopback interface.
- Create a separate `WhiteboardMcpController` and a hard-to-guess session ID for each `initialize` request.
- For subsequent POST requests, validate the session ID and negotiated protocol version. Return HTTP 202 for notifications.
- Reject origins other than localhost origins, request bodies that exceed the size limit, and sessions beyond the session limit.
- Return HTTP 405 for GET without providing an SSE stream, and end the session on DELETE.

### `PlatformColorDialog`

- Centralize platform-specific handling for fill color selection.
- Only on Windows and only when the initial color has an alpha of 0, adjust the initial color passed to `QColorDialog::getColor()` to use a visible alpha value.
- Preserve the color returned by the dialog, including an alpha of 0.
- Keep this Windows-specific logic in one place without duplicating it in the UI.

## Interaction State Transitions

### Selection Tool

- On a left click, check for actions in this order: start extending a polyline or Bézier curve, open a closed polyline at a vertex, use a rotation handle, use an arc angle handle, use a vertex handle, use a resize handle, move the selection, or start rubber-band selection.
- A Control-click or Meta-click prioritizes extending a polyline or Bézier curve from an endpoint.
  If there is no eligible endpoint, use `addToSelectionAt()` to add to the existing selection.
- Starting a left-button drag in an empty area enters `DragMode::RubberBand`.
  Use `selectInRect()` to update the visible selection throughout the drag and finalize it on mouse release.
- Dragging near the bounds of a selected element moves it. If multiple elements are selected, move all of them.
- Rectangles, rounded rectangles, ellipses, and circles have corner handles as well as handles on the top, bottom, left, and right edges.
- For a straight line, use its 2 actual endpoints as vertex handles. When an endpoint is dragged, move only that endpoint without swapping the endpoints during normalization of the rectangular bounds.
- Use each point a polyline or Bézier curve passes through as a vertex handle.
- An arc has 2 angle handles, one for the start angle and one for the end angle.
- While elements are selected, pressing an arrow key without modifiers moves them by 1px.
- When a rotation drag starts, store the center of the selection and the initial state of each element in `BoardModel`. During the drag, recalculate each element from its initial state using the absolute rotation angle. Snap to 15-degree increments while Shift is held.
- Rotate the point coordinates of point-based elements and update `rotationDegrees` and the center position of rectangle-based elements. Resize rectangle-based elements in local coordinates obtained by applying the inverse rotation.

### Polyline

- Add a point with each click.
- Double-click or press Enter to finish.
- Press Esc to cancel.
- If there are at least 3 points, clicking near the start point or, during an extension, near the opposite endpoint finishes the polyline as a closed polyline.
- Ctrl+Enter or Ctrl+Shift+C finishes the polyline as a closed polyline.
- Ctrl+Shift+O opens the selected closed polyline.
- Ctrl+Shift+click on a vertex of a closed polyline rotates the point sequence so that the clicked vertex comes first, then opens the polyline.
- Ctrl/Meta+click on an endpoint of an open polyline starts an extension.
  When extending from the start, prepend new points to the existing sequence. When extending from the end, append them.

### Bézier Curve

- Each click adds a point the curve passes through.
- With at least 2 points, double-click or press Enter to finish.
- Press Esc to cancel.
- If there are at least 3 points, clicking near the start point or, during an extension, near the opposite endpoint finishes the curve as a closed Bézier curve.
- Ctrl+Enter or Ctrl+Shift+C finishes the curve as a closed Bézier curve.
- Ctrl+Shift+O opens the selected closed Bézier curve.
- Render a closed Bézier curve smoothly using a cyclic point sequence, without endpoint arrows.
- Ctrl/Meta+click on an endpoint starts extending the existing Bézier curve.
  When extending from the start, prepend new points to the existing sequence. When extending from the end, append them.

### Text

- Edit text in place using a `QPlainTextEdit` on the canvas.
- Create new text where the user clicks with `Tool::Text`.
- Double-click existing text with the selection tool to edit it.
- When editing rotated text, temporarily hide the original rendering and show a horizontal editor within the rotated text's visual bounds. Preserve the rotation angle after committing the edit.
- Commit the edit on Ctrl+Enter, Ctrl+Return, Meta+Enter, Meta+Return, or loss of focus.
- Esc discards the edit and leaves the existing element unchanged.
- Do not create a new text element that contains only whitespace.

## Rendering Contract

- Draw the canvas on a white background, scaling by the model's zoom factor.
- Treat a stroke width of 0 as `Qt::NoPen` rather than as a Qt cosmetic pen.
- Use round line caps and joins.
- Map dotted and solid strokes from `StrokeStyle` to the corresponding Qt pen styles.
- Draw arrows only on straight lines, open polylines, open Bézier curves, and arcs. Do not draw arrows on closed polylines or closed Bézier curves.
- Apply fills only to rectangles, rounded rectangles, ellipses, circles, closed polylines, and closed Bézier curves.
- Indicate selection by drawing a white halo and a dashed teal outline around each selected element's visual bounds. For a single rectangle-based element, follow its rotated outline.
- When multiple elements are selected, draw only the selection outline around each element's bounds, without handles.
- Draw the following handles only for single selections:
  - Rectangles, rounded rectangles, ellipses, and circles have 4 corner handles and 4 edge handles.
  - Straight lines have handles at their 2 actual endpoints.
  - Polylines and Bézier curves have a handle at each point they pass through.
  - Arcs have 4 corner handles plus start and end angle handles.
- Draw a rotation handle for a single selected element other than a circle and for multiple selections. Do not draw resize handles for multiple selections.
- Store `rotationDegrees` in `DrawingElement` JSON. Load existing data without this field as 0 degrees.

## Image Export Contract

- Export only the current page, independently of the zoom factor and scroll position.
- If no elements are selected, export all elements on the current page. If elements are selected, export only those elements.
- Disable the image save action on an empty page.
- Default to a transparent background and offer white as an option. Use `#ffffff` for white.
- Exclude selection outlines, handles, the rubber band, and previews of elements still being created.
- For SVG export, render each `DrawingElement` other than an image as the corresponding SVG shape, path, or text.
  Render image elements as `<image>` elements with Base64 data URIs. Assign the persistent ID to each element's outer `g`.
- Image saving leaves the document, selection state, and Undo/Redo history unchanged.

## Toolbar and UI Contract

- Build the toolbar in `MainWindow::createToolbar()`.
- `PersistentToolBar` owns a single set of widgets for the toolbar items. Based on the available width, it places the leading items
  in the main row and the trailing items that do not fit in the overflow panel. Widget state and signal connections are never duplicated.
- Show the overflow button only when some items do not fit. Each click toggles the panel.
  The panel stays open when the mouse pointer leaves it or the user operates a control inside it. It closes when the toolbar becomes wide enough to fit all items.
- Overlay the overflow panel on `MainWindow` using only the rectangle it needs. Do not create a transparent region or a screen-wide input mask.
  Leave Qt's internal overflow button `qt_toolbar_ext_button` and internal `QMenu` untouched.
- Determine where to wrap the overflow panel's rows by adding up each row's left and right margins, actual control widths, and spacing between controls.
  If a control has a maximum width set by `setFixedWidth()` or a similar method, use that width in the calculation in preference to `sizeHint()`.
  Use `QVBoxLayout` for the outer layout and a left-aligned `QHBoxLayout` with no spacers for each wrapped row. Once the items are in place,
  set the final panel width to the outer layout's `sizeHint()` plus the frame width, so Qt's layout engine receives only the width required.
  Do not use `QGridLayout`, which shares column widths across rows.
- On macOS, set `Qt::WA_LayoutUsesWidgetRect` on managed controls in the shared registration routine so that
  the widget rectangles used in the custom width calculation match Qt's layout item rectangles.
- Register the page controls in the order page number label, Previous, Next, Add, Delete, Lock, with Lock as the last toolbar item.
  Set the page number label's horizontal size policy to `Fixed` and right-align its text. After updating the label, recalculate the overflow layout
  so the panel's right edge follows the label's `sizeHint()` in both the normal and locked states. For the background's right padding,
  measure the distance from the left edge of the outer `QToolBar` to the first control in the main row and use it for both horizontal `contentsMargins`.
  Use the outer `QVBoxLayout::sizeHint()`, which includes both margins, as the final width so that the gap from the first item's left edge to the panel edge
  matches the gap from the last item's right edge to the panel edge.
- Set the `toolbarRole` dynamic property on toolbar `QToolButton` widgets and use muted background colors
  to distinguish basic tools, shape tools, text, editing, styling, zoom, and page controls by role.
  Use cyan tones for basic tools, green for shapes, yellow for text, blue for editing, orange for styling,
  cyan for zoom, rose for page controls, and a stronger red for destructive actions such as deletion.
- Disabled toolbar `QToolButton` widgets retain their `toolbarRole` category colors so users can still identify the category from the background.
  Use a subtle border and a fainter icon to distinguish disabled buttons from enabled or hovered buttons while keeping them visible against the dark background.
- Build the floating actions with `MainWindow::createFloatingActions()` and
  `FloatingActionButton`. Initially, show only the round main button at the right edge.
  Users can drag it up or down.
  Clicking it reveals Select, Reset Style, Undo, Redo, Copy, and Paste in that order.
  Expand the child buttons downward when the main button is in the upper half of the screen, and upward when it is in the lower half.
  `FloatingActionButton` distinguishes clicks from drags and reports them via `activated()` and `draggedTo(int)`.
  `MainWindow` handles only positioning, visibility, and calls to action helpers.
  To expand or collapse the actions, use `QPropertyAnimation` to slide the child-button container's `geometry` by 20px
  while changing the `opacity` of its `QGraphicsOpacityEffect`.
  Do not animate expansion from a height of 0 or use an input mask.
  Keep the overlay panel sized to the smallest rectangle enclosing the main button and any expanded child buttons
  so that transparent areas do not block canvas interactions.
  Do not widen the floating-action overlay panel to accommodate callout labels.
  Keep objects on the right side of the canvas selectable through areas where the panel has no visible content.
  Save the main button's Y position as `BoardSettings::floatingActionDockY`.
  Keep the actions expanded after Undo or Redo is clicked so users can repeat those actions easily.
  Both actions call the same helpers as the toolbar and share its implementation.
- Build the floating action child buttons with `FloatingActionChildButton`.
- When the FAB is in the lower half of its parent widget and expands upward, reverse the layout and tab order so that Select is always next to the main FAB. Reevaluate the direction whenever the position changes during a drag while expanded, and update both the direction and order if the button crosses the screen midpoint.
  Keep button and icon sizes fixed on hover so the buttons do not shift.
  Display action names to the left of the child buttons using `FloatingActionBubbleLabel`.
  Give each label a near-black background, white text, and a pointed right edge aimed at the child button.
  Use the parent widget on the canvas side as the label's parent, and set `WA_TransparentForMouseEvents` on the label itself
  so it does not receive mouse events.
  Determine the label width from the available space to the left of the button and `sizeHint()`, without a fixed maximum width.
  Display FAB child-button action names exclusively through callout labels, without relying on the standard `QToolTip`.
- Use English as the source language for UI strings and define Japanese translations in `translations/whiteboard_ja.ts`.
  In CMake, use `LinguistTools` and `qt_add_translations()` and embed the generated `whiteboard_ja.qm`
  as the resource `:/i18n/whiteboard_ja.qm`.
  At startup, load the Japanese translation with `QTranslator` only if `QLocale::system().language() == QLocale::Japanese`.
  Display the English source strings as supplied in all other locales.
- Use a charcoal gray background of `#3f464d`, a bottom border of `#242a30`, thin separators of `#68737d`,
  and a subtle drop shadow.
- Use 24x24 SVG icons for the tool buttons and make their checked states mutually exclusive with QActionGroup.
- Keep the groups in the following order.
  - Basic tools: Select, Pen, Eraser
  - Shape tools: Line, Rectangle, Rounded Rectangle, Circle, Ellipse, Polyline, Bezier, Arc
  - Text: Text, Font
  - Editing: Undo, Redo, Copy, Paste, Send Backward, Bring Forward, shortcuts to close or open a polyline
  - Styling: Color, Fill, Reset Style, line width, rounded rectangle corner radius, line style, start arrowhead, end arrowhead
  - View controls: Zoom Out, zoom spin box, Zoom In
  - Page controls: page number label, Previous, Next, Add, Delete, Lock
- Set `keyboardTracking(false)` on the zoom spin box and apply changes to the zoom level only on `editingFinished`.
- Give toolbar `QSpinBox` and `QComboBox` controls a consistent pill-shaped appearance with a light gray background,
  rounded corners, and a subtle border. Use a teal border on focus.
- Give toolbar inputs fixed widths sized to their contents to keep excess space on the right inconspicuous.
- Fix the height of toolbar `QComboBox` controls at 44px so they visually align with `QSpinBox` controls that have buttons on both sides.
- Keep the toolbar `QComboBox` control itself at a fixed width and widen its popup enough to show item text in full.
- Use `CenteredComboBox` for toolbar `QComboBox` controls and center only the text displayed in the closed state in `paintEvent()`.
  Preserve standard `QComboBox` behavior for opening and closing the popup and selecting items. Do not make the control editable
  or intercept click events to center the text.
- Use `createSteppedSpinBox()` to build toolbar `QSpinBox` controls with a decrement button on the left and an increment button on the right.
  Hide the spin box's built-in up and down buttons.
  The left and right buttons call only `stepDown()` and `stepUp()`, respectively, and follow the spin box's enabled state.
- Allow values from 0 to 32 in the line width spin box.
- Allow values from 0 to 200 in the rounded rectangle corner radius spin box. When a rounded rectangle is selected,
  apply the value to the selected element with `updateSelectedCornerRadius()`. Otherwise, use
  `setCornerRadius()` to change the default corner radius for subsequently created rounded rectangles.
- The line style combo box displays “Solid” and “Dotted”.
- The start arrowhead combo box displays “Start: None”, “Start: Triangle”, “Start: Open”, and “Start: Diamond”.
  The end arrowhead combo box displays “End: None”, “End: Triangle”, “End: Open”, and “End: Diamond”.
  Store the `ArrowHead` values in the item data and keep the display prefixes out of the logic.
- Initialize Color to the selected element's color when an element is selected. For a selected text element,
  apply the change to the text color with `updateSelectedTextColor()`. For any other selected drawing element,
  apply it to the drawing or outline color with `updateSelectedColor()`. Only when no element is selected,
  use `setSelectedColor()` to change the default drawing color for subsequently created elements.
- Show a confirmation dialog before deleting a page.
- Store the save file as local JSON in the application data directory.

## Keyboard Shortcut Contract

- Tool selection:
  - Select `Ctrl+1`
  - Pen `Ctrl+2`
  - Eraser `Ctrl+3`
  - Line `Ctrl+4`
  - Rectangle `Ctrl+5`
  - Circle `Ctrl+6`
  - Text `Ctrl+7`
  - Polyline `Ctrl+8`
  - Bezier `Ctrl+9`
  - Arc `Ctrl+0`
- Delete / Backspace deletes the selected element.
- Use `QKeySequence::Copy` / `QKeySequence::Paste` for the standard Copy / Paste shortcuts so that
  Command-C / Command-V also work on macOS.
- Use the standard Undo / Redo shortcuts and also register `Ctrl+Shift+Z` for Redo.
- Use `Ctrl+[` and `Ctrl+]` to move an element 1 step backward or forward in the z-order, respectively.
- Use `Ctrl+Shift+[` and `Ctrl+Shift+]` to send an element to the back or bring it to the front, respectively.
- Use `Alt+Left` / `Alt+Right` to navigate between pages.
- Use `Ctrl+Shift+N` to add a page.
- Use `Ctrl+Shift+Backspace` to delete a page.
- Use `Ctrl+Shift+C` to close a polyline or Bézier curve.
- Use `Ctrl+Shift+O` and `Meta+Shift+O` to open a polyline or Bézier curve.
- Handle Control or Meta explicitly in `MainWindow::eventFilter()` for tool selection,
  z-order changes, page addition, and page deletion so that these shortcuts work with the physical Control key
  on macOS as well.
- For the same reason, register both `Ctrl+...` and `Meta+...` on the `QAction` objects for tool selection,
  z-order changes, page addition, and page deletion.

## Saved JSON Contract

- Save the output of `BoardDocument::toJson()` using `QJsonDocument::Indented`.
- Retain the following root keys.
  - `pages`
  - `currentPageIndex`
  - `nextElementId`
  - `settings`
- Retain the following keys for each page.
  - `zoomPercent`
  - `scrollX`
  - `scrollY`
  - `locked`
  - `elements`
- Retain the following keys in `settings`.
  - `zoomPercent`
  - `selectedTool`
  - `selectedColor`
  - `fillColor`
  - `strokeWidth`
  - `cornerRadius`
  - `strokeStyle`
  - `fontFamily`
  - `fontPointSize`
  - `windowWidth`
  - `windowHeight`
  - `startArrowHead`
  - `endArrowHead`
- Retain the following keys for drawing elements.
  - `id`
  - `type`
  - `points`
  - `rect`
  - `text`
  - `color`
  - `fillColor`
  - `strokeWidth`
  - `cornerRadius`
  - `strokeStyle`
  - `fontFamily`
  - `fontPointSize`
  - `closed`
  - `startArrowHead`
  - `endArrowHead`
  - `startConnectionElementId`
  - `endConnectionElementId`
  - `arcStartAngle`
  - `arcSpanAngle`
- Save colors in `QColor::HexArgb` format.
- Use `id` as a persistent identifier for a drawing element in the save file, normally in `element-N` format.
- Use `nextElementId` as the positive integer for the next ID assignment, adjusting it as needed to avoid collisions with existing IDs.
- Do not save selection state, undo and redo stacks, or transient input state.

## Drawing Data Exchange Contract

- `BoardDocumentExchange` uses separate header and source files and handles format identification, JSON validation, page reconstruction, and
  export through `QSaveFile`. Include it in WhiteboardCore and keep it independent of the GUI.
- Exchange files contain `format = WhiteboardApp.DrawingData`, `formatVersion = 1`, and `pages`.
  Do not copy the interaction settings or ID allocation state directly from `BoardDocument::toJson()`.
- `BoardModel::importPages()` checks the lock state and page limit, assigns new IDs and remaps connector references within each page
  on a copy, then adds the pages with a single undo entry. It preserves the current page and interaction settings.
- `MainWindow` handles scope selection, file selection, committing pending text, reporting results, updating the UI, and saving through the normal save workflow.
- Do not use the startup restoration method `loadFromFile()` for external input. External imports must avoid the implicit corrections, truncation to 20 pages, and
  clearing of undo history that occur during startup restoration.
- The dedicated `WhiteboardDocumentExchangeTest` verifies round-tripping for every element type and for images, legacy formats, repeated imports,
  preservation of IDs and connections, Undo/Redo, revisions, limits, locking, corrupt data, and save failures.

## Input Validation and Correction

- Clamp the zoom percentage to the range from `BoardModel::MinZoomPercent` to `BoardModel::MaxZoomPercent`.
- Clamp the line width to a minimum of 0.
- Clamp rounded rectangle corner roundness to the range from 0 to 200, inclusive.
- Save the window size only if it is valid, with a minimum width of 800 and a minimum height of 600.
- Skip additions and updates when the text consists only of whitespace.
- Adjust the bounding boxes of circles and circular arcs to be square.
- Restrict the arc span to `-359..359` and change a span of 0 to 1.
- Maintain a minimum of 1 page and a maximum of 20 pages.
- When loading saved JSON, assign a persistent ID to any existing drawing element that lacks an `id`. Resolve duplicate IDs while preserving the shapes' appearance, coordinates, and stacking order.
- Applying a drawing through MCP is limited to 500 elements, with up to 1000 points per point-based element and up to
  10000 characters of text. Numeric values must be finite, and each element's entire visual extent must lie within the canvas.
- The MCP input path rejects the entire request if it contains an invalid value. Existing interactive operations can correct invalid values implicitly.

## Verification After Regeneration

- After regeneration, run at least the following.
  - Configure with CMake.
  - Build.
  - Run `ctest --output-on-failure`.
- The MCP tests verify that 16 tools are exposed, along with element listing, updates, deletion, combined edits, conflict rejection, page listing, navigation, and management, image retrieval and saving,
  Undo/Redo, a single undo step for a batch apply, PNG output at 1920x1080,
  and the absence of updates when input is invalid or the page is locked.
- The MCP HTTP tests verify loopback listening, Origin restrictions, initialize, session IDs, protocol versions,
  notifications, tool calls, and session termination.
- The image export tests verify export of selected elements only, matching PNG and SVG bounds, transparent and white backgrounds, no clipping due to rotation or line width,
  vector elements in SVG, `<image>` embedding and persistent IDs for image elements, file extension rules,
  and the settings dialog defaults.
- The save and load tests verify persistent IDs for drawing elements, ID assignment for elements in legacy save files, new ID assignment during paste and MCP drawing application, and remapping of connector target IDs.
- The image import tests verify PNG/JPEG/BMP/SVG imports, QImage input, SVG-to-PNG conversion, and saving and loading image elements.
  The canvas tests verify image file drag and drop and rejection when the page is locked.
- The toolbar overflow tests verify opening and closing by click, the panel staying open when the pointer leaves and after an overflow control is used,
  use of the available width in the outer `QToolBar`, left alignment of controls in the regular and overflow rows, alignment of the left edge of the overflow panel background with the left edge of the outer
  `QToolBar`, equal left and right margins measured using the first and last widget positions after layout,
  the width of controls whose fixed width is smaller than `sizeHint()`,
  and automatic collapse when the toolbar is widened enough
  to fit all items.
- To assess how closely regeneration reproduces the current implementation, verify that the tests pass and review diffs in `include/`, `src/`,
  and `CMakeLists.txt`.
- If there are differences, report changes to the functional specifications, changes to the implementation design contract, and differences in how the implementation is expressed as separate categories.
