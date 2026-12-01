# Whiteboard App Implementation Prompt

Treat the following as the higher-level specification and implement the target app accordingly.

Use `whiteboard-app` as the working directory for implementation.

- `source_memo.md`
- `specs/01_usecase_spec.md`
- `specs/02_ui_spec.md`
- `specs/03_business_spec.md`
- `implementation_constraints.md`
- `implementation_design.md`

## Specification Summary

- App type specified: Editor app
- Implement a whiteboard app for instructors or facilitators to use during webinars.
- Use a simple UI with a white canvas, a slim top bar, a toolbar at the top, and subtle teal accents.
- Implement a pen, an eraser, selection-based moving and resizing, text editing, color and font changes for selected text, multiline text, shapes, polylines, text, Undo/Redo, zoom, keyboard shortcuts, page operations, and saving and loading.
- Set the default window width so that all toolbar buttons and controls are visible.
- Implement endpoint arrows for straight lines, open polylines, Bézier curves, and circular arcs. Also implement Bézier curves, circular arcs, circles, and resizing via edge handles for rectangles, ellipses, and circles.
- Implement connectors that attach straight-line endpoints to shapes and follow those shapes when they are moved, resized, rotated, or scaled.
- Implement rubber-band multi-selection with the selection tool, moving and deleting multiple objects at once, and copying and pasting selected objects.
- Save all drawing elements on the current page or only the selected elements as a PNG or SVG cropped to the bounds of the exported elements.
- Import PNG, JPEG, BMP, and SVG image files into the current page as image elements.
- Use the SVG icons under `assets/icons/` for the toolbar and controls.
- Use `assets/appicon/whiteboard-app-icon.png` and `assets/appicon/WhiteboardApp.icns` for the application icon.

## Implementation Approach

- Language: C++.
- Framework: Qt Widgets.
- Build system: CMake.
- On macOS, build an `arm64;x86_64` universal binary by default.
- Testing: Use Qt Test for business logic unit tests and CanvasWidget interaction and rendering tests.
- Use a minimal JSON-RPC implementation specific to WhiteboardApp for MCP, with no dependency on an external qtmcpserver source tree.
  During normal startup, start a Streamable HTTP server at `127.0.0.1:8765/mcp`.
  Allow only loopback connections and localhost origins. If the port is already in use, display a warning and keep the GUI running.
- When launched with `--mcp`, start only the compatibility server that uses standard input and output.
- Use `VERSION` as the source of truth for the version, and keep the CMake project version, application version,
  and MCP `serverInfo.version` in sync with it. Record release changes in `CHANGELOG.md`.
- Treat `whiteboard-app.zip` at the repository root as a generated artifact for local verification and keep it out of Git.
  Create the official source release ZIP at `release/whiteboard-app-<version>-source.zip` and use
  `whiteboard-app-<version>/` as the top-level directory inside the ZIP. Exclude `DECISIONS.md`, `NEXT.md`, `backlog.md`, `docs/`,
  and `release/` from the source release ZIP.
- Expose only these 16 MCP tools: `whiteboard/state`, `whiteboard/elements/list`, `whiteboard/elements/update`,
  `whiteboard/elements/delete`, `whiteboard/pages/list`, `whiteboard/page/navigate`,
  `whiteboard/elements/apply`,
  `whiteboard/page/add`, `whiteboard/page/delete`, `whiteboard/page/lock`,
  `whiteboard/diagram/apply`, `whiteboard/page/render`, `whiteboard/image/export`,
  `whiteboard/image/save`, `whiteboard/history/undo`, and `whiteboard/history/redo`.

## Implementation Requirements

- Separate the UI from the business logic.
- Implement the business logic independently of the UI.
- Follow the business-layer specification for input validation.
- Use the wording in the UI specification for error messages.
- Do not implement features listed as out of scope.
- Place the source code under the target app directory.
- Preserve the `src` and `include` directory structure and add new files as needed.
- Define no more than one class per file.
- Before creating or modifying `CMakeLists.txt`, read and follow `~/AGENTS.cmake.md`.
- Follow `implementation_constraints.md` for project-wide implementation constraints.
- Follow `implementation_design.md` for the implementation design contract that must be preserved during regeneration.
- Do not add convenience features that are absent from the three-document set.

## UI Requirements

- Follow the UI specification.
- Follow the design guidelines.
- Use the selected design in `../design/whiteboard-concept-1-minimal.svg`.
- Use a dark charcoal-gray toolbar background and separate the toolbar from the canvas with a bottom border and a subtle shadow.
- Use thin separators to visually distinguish toolbar groups.
- If a window size has been saved, restore it at startup.
- If no window size has been saved, open at a default size that shows all toolbar buttons and controls.
- Use the 24x24 SVGs under `assets/icons/`.
- Use simple line icons with a stroke color of `#344054` as the default style.
- Use the following icons: `select.svg`, `pen.svg`, `eraser.svg`, `line.svg`, `rectangle.svg`, `rounded-rectangle.svg`, `ellipse.svg`, `polyline.svg`, `text.svg`, `undo.svg`, `redo.svg`, `copy.svg`, `paste.svg`, `send-backward.svg`, `bring-forward.svg`, `zoom-in.svg`, `zoom-out.svg`, `page-prev.svg`, `page-next.svg`, `page-add.svg`, `page-delete.svg`, `page-lock.svg`, `page-unlock.svg`, `color.svg`, `fill-color.svg`, `reset-style.svg`, `stroke-width.svg`, and `font.svg`.
- Use `bezier.svg`, `arc.svg`, and `circle.svg` for the additional tools.
- Group the toolbar controls in this order: basic tools, shape tools, text controls, editing actions, style settings, view controls, and page controls.
- Show toolbar items that do not fit within the window width in a custom overflow panel. Toggle the panel by
  clicking the overflow button. Keep it open when the pointer leaves the panel or after an action is performed inside it.
  Close it when the same overflow button is clicked again or when all items fit in the main row.
- Move the same controls between the main row and the overflow panel without manipulating Qt's built-in overflow button or menu after creation.
  Keep canvas input available everywhere outside the visible bounds of the overflow panel.
- After Qt lays out the controls in the overflow panel, measure the left edge of the first control and the right edge of the last control,
  then size the panel so that the background margins are equal on both sides. Do not use a fixed pixel adjustment.
- Add a page lock toggle button to the page controls group. On a locked page, allow only selection, copying, page navigation, zooming, and scrolling. Disable adding drawings, deleting objects, pasting, moving objects, resizing, vertex editing, text editing, style changes, grouping, Undo/Redo, and page deletion.
- Arrange the page controls in this order: page number, previous page, next page, add page, delete page, and page lock.
  Make the page lock button the last item on the toolbar.
- Place the font settings button immediately to the right of the text tool button.
- Place the Copy and Paste buttons in the same editing group as Undo and Redo.
- Allow arrowheads at the start and end of straight lines, open polylines, Bézier curves, and arcs. Offer four arrowhead options: none, triangle, open arrow, and diamond.
- If the start or end of a straight line is over a rectangle, rounded rectangle, ellipse, circle, text object, or image, attach that endpoint to the target object.
  Place attached endpoints on the target object's boundary and update their positions as the object moves, resizes, rotates, scales, or changes its text size or corner radius.
  When an endpoint of an attached or detached line is moved manually, leave that endpoint detached if it is released outside a shape. If it is released over a shape, attach it to that shape.
  When a straight line is resized, detach the endpoint being manipulated.
  When a target shape is deleted, keep the line and remove only the attachment to the deleted target.
  When an attached line and its target shape are copied and pasted together or applied together through MCP, remap the attachment target ID to the new shape ID.
- Add a Bézier curve object.
- With the Bézier curve tool, add a point with each click, finish with a double-click or Enter, and cancel with Esc. A Bézier curve must have at least 2 points and be drawn as a smooth curve through them.
- When the user Ctrl+clicks the start or end of a Bézier curve (Control+click on macOS), select the curve and let them extend it by adding points from that endpoint. Finish with a double-click or Enter, and cancel with Esc.
- Add an arc object. Keep the major and minor diameters equal at all times and allow the arc angle to be changed.
- Add a circle object. Keep its major and minor diameters equal at all times.
- Add a rounded rectangle tool that creates a rounded rectangle in the rectangular area defined by dragging.
- Allow the rounded rectangle corner radius to be set to any value of 0 or greater. If a rounded rectangle is selected, apply the change to the selection. Otherwise, use the value as the default corner radius for new rounded rectangles.
- Allow rectangles, rounded rectangles, ellipses, and circles to be resized by dragging an edge in the direction perpendicular to that edge.
- Offer solid and dotted line styles for pen strokes, straight lines, polylines, Bézier curves, arcs, rectangles, rounded rectangles, ellipses, and circles.
- Place the line width, rounded rectangle corner radius, and line style controls near one another. Apply changes to selected drawing objects other than text. Apply corner radius changes only to rounded rectangles.
- With the selection tool active, display a rubber band when the user starts a left-button drag in an empty area.
- While the user is dragging, show objects within the rubber band as selected.
- Finalize the selection of objects within the rubber band when the mouse button is released.
- With the selection tool active, Ctrl+click a drawing object to add it to the existing selection. Use Control+click on macOS.
- Allow selected drawing objects to move 1 step forward or backward in the stacking order. When multiple objects are selected, preserve their relative stacking order.
- With the selection tool active, allow the arrow keys to move selected drawing objects in 1px increments.
- Allow multiple objects selected with the rubber band to be moved together.
- Allow multiple objects selected with the rubber band to be deleted together with Delete / Backspace.
- Allow selected objects to be copied and pasted. When multiple objects are selected, copy and paste them together.
- On macOS, support Command-C / Command-V for copying and pasting.
- When the pointer enters an action button, show help for that action after 2 seconds and hide it 3 seconds after it appears.
- Base the application icon on the white board in `../design/whiteboard-concept-1-minimal.png`, with a pen and a line in progress overlaid on it.
- Set `assets/appicon/whiteboard-app-icon.png` as the Qt window icon.
- Set `assets/appicon/WhiteboardApp.icns` as the macOS application bundle icon.
- Do not display status indicators such as “Sharing.”
- Do not display indicators that resemble participant cursors.
- Initially, place 1 round floating action button at the right edge of the whiteboard. Let the user drag it up or down. On click, expand it upward or downward according to its position to provide quick access to Select, Reset, Undo, Redo, Copy, and Paste. Save the button's vertical position in the application settings.
  Keep the Select child button next to the parent FAB by reversing both the display order and tab order when the menu expands upward. Update the expansion direction and order if the button crosses the vertical midpoint of the screen while being dragged in its expanded state.
  Animate the child buttons in and out with smooth slide and fade transitions.
  Keep the floating action menu expanded after Undo or Redo is clicked.
  When the pointer hovers over an expanded child button, show the action name in a near-black callout immediately to the left of that button.
  Keep child buttons the same size on hover so the button column stays steady.
  Give the callout a pointer on its right edge aimed at the child button, and make it ignore mouse input.
  Size the callout according to the available space to the left of the child button. Avoid a fixed maximum width that would clip long Japanese action names.
  Use the callout as the sole action-name label for FAB child buttons and disable their standard tooltips.
  Show callouts without widening the floating action overlay, so invisible regions do not block object selection on the right side of the canvas.
- Use a dark charcoal-gray background for the top toolbar so the color-coded button accents appear subdued.
- Color-code the top toolbar button backgrounds using shades of cyan for basic tools, green for shapes, yellow for text, blue for editing actions, orange for style settings, cyan for zoom, rose for page controls, and a stronger red for destructive actions such as deletion.
- Give toolbar spin boxes and combo boxes a consistent pill-shaped appearance with a light gray background, rounded corners, and a subtle border.
  Use a split-button layout for spin boxes, with the value centered, the decrement button on the left, and the increment button on the right.
  Match the visual height of the combo boxes to that of the split-button spin boxes.
- Disable the Add Page button when the page count reaches 20.
- Use English for the UI source strings. Display Japanese in Japanese locales and English in all other locales.
  Define the Japanese translations in `translations/whiteboard_ja.ts` and embed them as `:/i18n/whiteboard_ja.qm` using CMake's `LinguistTools` and `qt_add_translations()`.
  At startup, check `QLocale::system()` and use `QTranslator` to load the Japanese translations only for a Japanese locale.
- When adding a page, insert a new blank page after the current page and switch to the new page.
- Disable the Delete Page button when there is only 1 page.
- With the selection tool active, let the user click a drawing object to select it and display its selection outline and corner handles.
- Let the user move a selected drawing object by dragging inside it and resize it by dragging a corner handle.
- Display a rotation handle outside the selection outline and let the user drag it to rotate the selection. Snap to 15-degree increments while Shift is held and display the angle during the drag. Rotate a single object around its center. For a group or multiple selected objects, keep the center of the selection bounds at the start of the drag fixed as the pivot.
- Resize rotated rectangular drawing objects along their own edges. Ensure that selection, erasing, area selection, arc handles, copying and pasting, Undo/Redo, page locking, and saving and restoring all account for the rotated position and angle. Treat existing JSON data without `rotationDegrees` as having a rotation of 0 degrees.
- When editing rotated text, temporarily hide the original rendering and show a horizontal inline editor within the rotated bounds. Preserve the rotation angle when the edit is committed.
- Allow straight line and polyline objects to be selected near the middle of their segments as well as at their endpoints.
- When a straight line is selected, show handles at its 2 actual endpoints. Dragging an endpoint handle must move only that endpoint. Normalizing the rectangular bounds must preserve endpoint orientation and correspondence.
- Add a polyline tool that adds a vertex with each click, finishes with a double-click or Enter, and cancels with Esc.
- After at least 3 points have been entered with the polyline tool, allow the user to finish a closed polyline by clicking near the start point or pressing Ctrl+Enter.
- Let the user close a selected open polyline with Ctrl+Shift+C.
- Let the user reopen a selected closed polyline with Ctrl+Shift+O.
- When the user Ctrl+Shift+clicks a vertex of a closed polyline, select the polyline and reopen it by removing the segment between the clicked vertex and the preceding vertex.
- When the user Ctrl+clicks the start or end of an open polyline, select it and let them extend it from that endpoint. Give vertex movement and selection priority on an unmodified click.
- While extending a polyline, let the user click near the opposite endpoint of the existing polyline to finish it as a closed polyline that includes the added segments. Handle the final connection as the closing segment indicated by `closed`, without adding a duplicate vertex at the opposite endpoint.
- Account for the segment from the last vertex to the first when saving, loading, drawing, and hit-testing closed polylines.
- When a polyline is selected, show vertex handles at its endpoints and bends. Dragging a vertex handle must move only the corresponding vertex.
- After at least 3 points have been entered with the Bézier curve tool, allow the user to finish a smooth, closed Bézier curve by clicking near the start point or pressing Ctrl+Enter.
- Let the user close a selected open Bézier curve with Ctrl+Shift+C and reopen a selected closed Bézier curve with Ctrl+Shift+O.
- Hide endpoint arrowheads on closed Bézier curves and exclude those curves from arrowhead style changes.
- Support interior fills for rectangles, rounded rectangles, ellipses, circles, closed polylines, and closed Bézier curves. Allow a transparent fill color and leave the interior unfilled when it is selected.
- When a rectangle, rounded rectangle, ellipse, circle, closed polyline, or closed Bézier curve is selected, apply fill color changes to the selected drawing objects. Otherwise, use the new value as the default fill color for new closed shapes.
- When non-text drawing objects are selected, apply color changes to their stroke or outline color. Otherwise, use the new value as the default drawing color for new drawing objects.
- Place the Reset Style button in the style settings group. If drawing objects are selected, reset their color, fill, line width, rounded rectangle corner radius, line style, and arrowheads to the standard values. Reset the font of selected text objects as well. If no drawing objects are selected, restore the standard default style and font for new drawing objects. The standard values are drawing color `#344054`, transparent fill, line width `3`, rounded rectangle corner radius `24`, line style `solid`, no start arrowhead, no end arrowhead, and font `Sans Serif 18pt`.
- Allow a line width of 0. Render it without an outline and avoid using a Qt zero-width pen.
- Let the user enter and edit text directly on the canvas in an inline editor without opening a dialog.
- Support multiline input in the text editor.
- Commit text when focus leaves the editor or when the user presses Ctrl+Enter or Ctrl+Return.
- With the selection tool active, double-clicking a text object must open an inline editor prefilled with the existing text.
- Apply color or font changes to selected text objects.
- When the zoom level changes, update the canvas display size to match.
- Apply the zoom field's value only when the user commits it by pressing Enter or moving focus out of the field.
- Assign keyboard shortcuts to tool selection, Undo/Redo, zoom, page navigation, adding pages, and deleting pages.
- Use `Ctrl+1` for Select, `Ctrl+2` for Pen, `Ctrl+3` for Eraser, `Ctrl+4` for Straight Line, `Ctrl+5` for Rectangle, `Ctrl+6` for Circle, `Ctrl+7` for Text, `Ctrl+8` for Polyline, `Ctrl+9` for Bézier Curve, `Ctrl+0` for Arc, `Delete` / `Backspace` to delete selected objects, `Ctrl+[` to send selected objects backward 1 step, `Ctrl+]` to bring selected objects forward 1 step, `Ctrl+Shift+[` to send selected objects to the back, and `Ctrl+Shift+]` to bring selected objects to the front. Use the standard shortcuts for Undo/Redo and the standard Zoom In/Out shortcuts for zooming. Use `Alt+Left` / `Alt+Right` for page navigation, `Ctrl+Shift+N` to add a page, and `Ctrl+Shift+Backspace` to delete a page.
- On macOS, use the physical Control key for the shortcuts for tool selection, moving selected objects backward or forward, adding pages, and deleting pages.
- Add a Help menu that can display a list of keyboard shortcuts.
- Add `Import Image...` and `Save Image...` to the File menu. Keep image import and save buttons off the toolbar.
- In `Import Image...`, use a standard file dialog to select PNG, JPEG, BMP, or SVG files. Rasterize SVGs to PNG and store them as image objects without splitting them into vector elements.
- If the OS clipboard contains an image, allow pasting it as an image object. Also allow supported image files dropped onto the canvas to be added as image objects. If an in-app copy is available, give the existing object paste behavior priority.
- Allow image objects to be selected, moved, resized, rotated, copied, pasted, grouped, and deleted. Exclude them from line width, line style, fill, arrowhead, font, and style reset operations.
- In `Save Image...`, first show an image save settings dialog with PNG/SVG and transparent/white background options.
  After the user clicks `Save...`, show the standard file dialog. Default to PNG and a transparent background.
- Disable image saving on blank pages. Enable it on pages with drawing objects, including locked pages.
- If saving fails, retain the image format, background, and destination, and offer Retry or Cancel.

## Image Export Requirements

- Export only the current page. Zoom level and scroll position must have no effect on the output.
- If nothing is selected, export all drawing elements on the current page. If elements are selected, export only those elements.
- Calculate the padding needed to avoid clipping strokes, arrowheads, rotated shapes, or antialiased pixels,
  and use the same crop bounds for PNG and SVG.
- For PNG, use 1px per canvas coordinate unit and export with either a transparent or white background.
- For SVG, export standard drawing elements as SVG shapes, paths, or text, and embed only imported images as `<image>` elements with Base64 data URIs.
  Give each drawing element the same persistent ID it has in the saved JSON. For directly generated elements that lack an ID, assign a unique fallback ID that identifies the element type.
- Exclude selection outlines, resize, rotation, vertex, and arc-angle handles, rubber-band outlines, and previews of elements being created.
  Commit any text being edited before exporting.
- If the filename has no extension, append `.png` or `.svg` according to the selected format.
  If the file filter and the entered extension differ, use the entered extension.
- Use the standard file dialog's overwrite confirmation behavior. Exporting an image must leave the document,
  selection, and Undo/Redo history unchanged.

## Drawing Data Exchange Requirements

- Add drawing data import and export commands to the File menu. Allow exporting all pages or the current page
  as a `.whiteboard` file (JSON with format identifier `WhiteboardApp.DrawingData`, format version 1, and a `pages` field).
- Use `BoardDocumentExchange` to validate the entire document and handle file input and output. Also accept legacy autosave JSON after validation.
- Use `BoardModel::importPages()` to insert imported pages immediately after the current page and remap all persistent element IDs and connector references.
  Keep the current page and interaction settings unchanged, and make the import a single Undo/Redo operation.
- Reject imports before applying them if the current page is locked, the total would exceed 20 pages, or any element, image, or connection is invalid.
  Allow export of empty and locked pages, and use QSaveFile to verify that both the write and the commit succeed.
- Commit any pending text edits before exporting or applying an import. Preserve existing PNG/SVG export and autosave behavior.
- Use `WhiteboardDocumentExchangeTest` to verify round trips, legacy format support, absence of ID collisions, connections, Undo/Redo, and that invalid input leaves the document unchanged.

## Save and Persistence Requirements

- Saving is required.
- Save to a local file.
- Save settings, pages, and drawing content.
- Save the zoom level, selected tool, selected color, line width, rounded rectangle corner radius, line style, font settings, and window size.
- Include each drawing element's persistent ID and the next element ID to assign in the saved drawing content.
- Include the IDs of drawing elements connected to straight-line endpoints in the saved drawing content.
- If an existing save file has missing or duplicate drawing element IDs, assign unique IDs when loading it and preserve the shapes' appearance, coordinates, and stacking order.
- Assign fresh persistent IDs to drawing elements created by copying, pasting, or applying a diagram through MCP. These IDs must differ from the source IDs.
- Exclude the selection state from saved data.
- If saved content exists at startup, load and display it.
- If no saved content exists, start with 1 blank page.
- Save the current window size in the settings on exit and restore it at the next startup.
- Save and load failures are outside the scope of the specification. Omit custom recovery features and notifications for these failures.
- Limit external integrations and cloud synchronization to those specified.

## Testing Requirements

- Add tests for business logic and for CanvasWidget interactions and rendering.
- Derive test scenarios for normal, alternate, and exception flows from the three-document set.
- Organize test targets and test files according to the CMake target structure in `implementation_design.md`.
- At a minimum, test the following.
  - Tool selection.
  - Drawing updates for the pen, eraser, shapes, and text.
  - Drawing updates, corner radius changes, and saving and reloading for rounded rectangles.
  - Polyline drawing updates.
  - Selecting the midpoint of a straight line.
  - Reshaping a polyline by moving its endpoints and bend points.
  - Closing a polyline.
  - Closing a Bézier curve.
  - Extending an existing polyline from one of its endpoints.
  - Selecting, moving, and resizing drawing elements.
  - Editing the text in a text object.
  - Changing the color and font of a text object.
  - Multiline text.
  - Undo/Redo, including when the history is empty.
  - Clamping the zoom level to the range from 10% to 400%.
  - Enforcing the maximum of 20 pages when adding pages.
  - Preventing page deletion when only 1 page remains.
  - Inclusion of font settings in the saved settings.
  - Inclusion of line style in the saved settings.
  - Inclusion of the rounded rectangle corner radius in the saved settings.
  - Inclusion of window size in the saved settings.
  - MCP exposes only the 16 Whiteboard-specific tools.
  - Successful operations and rejection conditions for listing, navigating, and managing pages, retrieving and saving PNG/SVG images, and performing Undo/Redo through MCP.
  - Applying a diagram through MCP creates a single Undo step, and invalid input or a locked page leaves the document unchanged.
  - MCP page rendering returns a 1920x1080 PNG.
  - Image export with no selection, a single selection, multiple selections, a blank page, and a locked page.
  - PNG and SVG use the same crop bounds and preserve the full extent of strokes, arrowheads, and rotated shapes.
  - PNG supports transparent and white backgrounds. SVG exports standard elements as vectors, embeds imported images as `<image>` elements, and gives each drawing element a persistent ID.
  - Drawing element IDs are unique after creating elements, copying and pasting, applying diagrams through MCP, and loading legacy save files.
  - Importing PNG/JPEG/BMP/SVG images and QImage objects, pasting clipboard images, dragging and dropping image files, saving and reloading image elements, copying imported images, grouping, and exporting to PNG/SVG.
  - Automatic extension appending, precedence of the entered extension, and defaults in the image export settings dialog.
  - Opening and closing the toolbar expansion with its button, keeping it visible after the pointer leaves and after using an item in it,
    and collapsing it when the window is widened.

## Out of Scope

- Simultaneous editing by multiple users.
- Cloud synchronization.
- Account management.
- Seminar broadcasting.
- Chat.
- Recording.
- Participant management.
- Template management. Page locking to protect copy-only pages is in scope.
- In-app AI inference, chat, and prompt-entry UI. AI integration is handled by external MCP clients.
- Implementation of an actual shared state.
- Participant cursors.

## Cautions

- Follow the requirements in the three-document set and avoid adding requirements on your own.
- Flag any open issues that affect implementation before starting.
- List any ambiguities in the specifications as questions to resolve before proceeding.
- If this implementation prompt is incomplete or otherwise unusable, issue a warning and pause before implementation.
- List any remaining blank fields, gaps in referenced specifications, unspecified implementation approaches, and open issues that need to be resolved before implementation.

## Open Issues to Resolve Before Implementation

- None
