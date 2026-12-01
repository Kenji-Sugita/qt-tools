# Whiteboard App Pre-Specification Notes

These notes collect material for the three-document set.
There is no need yet to divide the material into the use-case specification, UI specification, and business-layer specification.

## Purpose

- Build a whiteboard app for online seminars.
- Use the whiteboard during seminars so instructors or facilitators can explain material to participants.
- Keep the interface clean and simple, with the canvas as the focal point.

## Users

- Instructors or facilitators of online seminars.
- Seminar participants who view the whiteboard while following the explanation.

## App Type

- [ ] Data entry, calculation, and results display app
- [ ] Data management app
- [ ] Viewer app
- [x] Editor app
- [ ] Conversion tool
- [ ] Game / interactive app
- [ ] Other:

Additional notes:

- The primary purpose is to draw, edit, and review content on the whiteboard during seminars.

## Desired Features

- Display a white canvas that is easy to use during seminars.
- Provide access to common editing actions from the top toolbar.
- Place freehand strokes, shapes, polylines, and text on the whiteboard.
- Place Bézier curves, arcs, and circles on the whiteboard.
- Import PNG, JPEG, BMP, and SVG image files and place them as standard drawing elements.
- Add arrowheads to the endpoints of straight lines, open polylines, Bézier curves, and arcs.
- Attach the endpoints of straight lines to rectangles, rounded rectangles, ellipses, circles, text, and images so the endpoints follow the attached elements when they are moved, resized, rotated, or scaled.
- Offer a choice of arrowhead shapes.
- Offer solid and dotted stroke styles for pen strokes, lines, and shapes.
- Reset color, fill, line width, line style, arrowheads, and font to the default style in a single action.
- Delete drawing elements with the eraser.
- Use the selection tool to select, move, resize, and rotate drawing elements.
- Drag in a blank area with the selection tool to display a rubber-band selection rectangle and select multiple objects within it.
- Move or delete all objects selected with the rubber band in a single operation.
- Copy and paste the selected object. When multiple objects are selected, copy and paste them together.
- Drag an edge of a rectangle, ellipse, or circle to resize the shape in the direction perpendicular to that edge.
- Keep the major and minor diameters of an arc equal at all times and allow its angle to be adjusted.
- Keep the major and minor diameters of a circle equal at all times.
- Edit the contents of a selected text object.
- Change the color and font of a selected text object.
- Enter multiple lines of text in a text object.
- Edit text in place on the canvas without opening a dialog.
- Undo and redo actions.
- Use keyboard shortcuts for common actions.
- View the list of keyboard shortcuts from the Help menu.
- Support multiple pages, with controls to add and delete pages, go to the previous or next page, and display the page number.
- Save settings, pages, and drawing content on exit and load them on startup.
- Export the current page as a PNG or SVG image cropped to the bounds of its drawing elements.
- Default to a transparent background for image exports and offer the same white background used on the canvas.
- Save the zoom level, selected tool, selected color, line width, rounded rectangle corner radius, line style, font settings, and window size.
- On first launch, make the window wide enough to display all toolbar buttons and controls.
- Apply the visual direction of the chosen design, `design/whiteboard-concept-1-minimal.svg`, to the app interface.
- Display an app icon based on the chosen design, `design/whiteboard-concept-1-minimal.png`, that clearly depicts a drawing in progress.

## Inputs and Data

- Drawing input on the whiteboard.
- Tool selection.
- Freehand strokes drawn with the pen tool.
- Elements to delete with the eraser tool.
- Drawing elements to select with the selection tool.
- Rubber-band selection area.
- Drawing elements in a multi-object selection.
- Drawing elements to copy and paste.
- How far selected drawing elements are moved and their new sizes.
- Updated text in a selected text object.
- Updated color and font for a selected text object.
- Straight lines, rectangles, rounded rectangles, and circles created with the shape tool.
- Lines with multiple points created with the polyline tool.
- A sequence of 2 or more points that a curve created with the Bézier curve tool passes through.
- The bounding rectangle of the underlying circle, the start angle, and the sweep angle for an arc created with the arc tool.
- The bounding rectangle of a circle created with the circle tool.
- Arrowhead shapes at the start and end of straight lines, open polylines, Bézier curves, and arcs.
- Persistent IDs of the drawing elements to which the start and end points of a straight line are attached.
- The action to reset to the default style.
- Text placed with the text tool.
- Color.
- Line width.
- Rounded rectangle corner radius.
- Line style.
- Font settings.
- Zoom level.
- Pages.
- Settings, pages, and drawing content to save.
- Saved settings include the zoom level, selected tool, selected color, line width, rounded rectangle corner radius, line style, font settings, and window size.
- Saved drawing content includes each drawing element's persistent ID, the IDs of the drawing elements to which straight-line endpoints are attached, and the next element ID to assign.
- Icon images used in the toolbar.
- The app icon image.
- Image export format. Select PNG or SVG.
- Image files to import. Select PNG, JPEG, BMP, or SVG files.
- Image export background. Select transparent or white.
- Image export location and filename.
- Image format and background selected in the image export settings dialog.

## Input Rules

- The Pen tool draws the drag path as a freehand curve.
- The Eraser tool deletes drawing elements that overlap the current drag position.
- The Selection tool selects drawing elements that overlap the clicked point.
- With the Selection tool, pressing the left mouse button on a blank area and dragging displays a rubber band.
- Objects inside the rubber band appear selected while dragging.
- Releasing the mouse button finalizes the selection of the objects inside the rubber band.
- Ctrl-clicking a drawing element with the Selection tool adds it to the existing selection.
- Multiple objects selected with the rubber band can be moved together.
- Multiple objects selected with the rubber band can be deleted together by pressing Delete or Backspace.
- Dragging inside a selected drawing element moves it.
- Dragging a corner handle of a selected drawing element resizes it.
- Dragging the rotation handle rotates a single selected element around its center, or a group or multi-object selection around the center of the selection. Holding Shift snaps rotation to 15-degree increments.
- The resize handles of a rotated rectangular drawing element resize it in its local coordinate system, along its own edges.
- Selecting a polyline displays vertex handles at its endpoints and bends. Dragging a vertex handle reshapes the polyline by moving only that vertex.
- Pressing Delete or Backspace deletes the selected drawing elements.
- Running Copy copies the selected drawing elements. On macOS, use Command-C.
- Running Paste when there are copied elements duplicates them on the current page and selects the duplicates. On macOS, use Command-V.
- Double-clicking a text object with the Selection tool opens an inline editor prefilled with the existing text. Committing the edit updates the text.
- Drawing, erasing, changing pages, or using Undo/Redo clears the selection.
- The selection is transient UI state and is excluded from saved data.
- The shape tools support straight lines, rectangles, rounded rectangles, and circles.
- The Rounded Rectangle tool creates a rounded rectangle with the configured corner radius within the dragged rectangle.
- The corner radius of a rounded rectangle can be set to 0 or greater. A change applies to the selected rounded rectangles, if any. Otherwise, it updates the default corner radius for new rounded rectangles.
- The Circle and Arc tools keep the major and minor diameters equal during creation and resizing.
- Straight lines, open polylines, Bézier curves, and arcs support separate arrowhead settings for their start and end points.
- The arrowhead options are none, triangle, open arrow, and diamond.
- When creating a straight line, if its start or end point lies on a rectangle, rounded rectangle, ellipse, circle, text object, or image, attach that endpoint using the target drawing element's persistent ID. Place each attached endpoint on the boundary of its target drawing element.
- Attached line endpoints follow the target drawing element when it is moved, resized, rotated, or scaled, or when its text size or corner radius changes.
- Deleting a target drawing element leaves the line in place and removes only the attachment to the deleted element.
- When an attached line endpoint is moved manually and released outside a shape, detach that endpoint. If it is released on a shape, reattach it to that shape.
- Resizing an attached straight line detaches the endpoint being manipulated.
- When an attached line and its target shape are copied and pasted together, the pasted line attaches to the pasted shape. If the line is pasted without its target, remove the attachment.
- Pen strokes, straight lines, polylines, Bézier curves, arcs, rectangles, rounded rectangles, ellipses, and circles support stroke widths of 0 or greater. A stroke width of 0 means no outline.
- Changing the stroke width applies the change to selected drawing elements other than text.
- Pen strokes, straight lines, polylines, Bézier curves, arcs, rectangles, rounded rectangles, ellipses, and circles support solid or dotted strokes.
- Changing the stroke style applies the change to selected drawing elements other than text.
- Changing the color updates the drawing or outline color of selected drawing elements other than text.
- Rectangles, rounded rectangles, ellipses, circles, closed polylines, and closed Bézier curves can be filled.
- The fill color can be set to transparent, which leaves the interior unfilled.
- Changing the fill color applies the change to selected rectangles, rounded rectangles, ellipses, circles, closed polylines, and closed Bézier curves.
- Resetting the style restores the standard color, fill, stroke width, rounded rectangle corner radius, stroke style, and arrowheads for selected drawing elements. It also restores the standard font for selected text elements. If nothing is selected, it restores the standard style and font as the defaults for new drawing elements. The standard values are drawing color `#344054`, transparent fill, stroke width `3`, rounded rectangle corner radius `24`, stroke style `solid`, no arrowhead at either endpoint, and font `Sans Serif 18pt`.
- The Polyline tool adds a vertex with each click. Double-click or press Enter to finish, or press Esc to cancel.
- Ctrl-clicking (Control-clicking on macOS) the start or end point of an existing open polyline selects it and allows it to be extended by adding vertices from that endpoint.
- While extending a polyline, clicking near its opposite endpoint can finalize it as a closed polyline that includes the newly added segments. The opposite endpoint is represented by the `closed` closing segment without adding a duplicate vertex.
- Once 3 or more points have been entered with the Polyline tool, clicking near the starting point or pressing Ctrl+Enter connects the first and last points and finalizes a closed polyline.
- Press Ctrl+Shift+C to close a selected open polyline.
- Press Ctrl+Shift+O to reopen a selected closed polyline.
- Ctrl+Shift-clicking a vertex of a closed polyline selects the polyline and reopens it by removing the segment between the clicked vertex and the preceding vertex.
- Once 3 or more points have been entered with the Bézier Curve tool, clicking near the starting point or pressing Ctrl+Enter finalizes a smooth, closed Bézier curve.
- Press Ctrl+Shift+C to close a selected open Bézier curve.
- Press Ctrl+Shift+O to reopen a selected closed Bézier curve.
- Closed Bézier curves hide endpoint arrowheads and are excluded from changes to arrowhead shape.
- Straight lines and polylines can be selected near their endpoints or near the midpoints of their segments.
- Selecting a straight line displays handles at its 2 actual endpoints. Dragging an endpoint handle moves only that endpoint. Normalizing the rectangular bounds preserves endpoint order and handle assignments.
- Bézier curves and arcs can also be selected by clicking near their paths.
- Dragging an edge handle of a rectangle, ellipse, or circle resizes it only in the direction perpendicular to that edge.
- Dragging an arc's corner handle changes its start or end angle.
- The Text tool opens an inline editor at the clicked point and places the text there when the edit is committed.
- The text input field supports multiple lines.
- Moving focus away from the text input field or pressing Ctrl+Enter or Ctrl+Return commits the text.
- When text objects are selected, changing the color or font applies the change directly to those objects in place of updating the settings for future drawing.
- Choose “Import Image...” from the “File” menu to add a PNG, JPEG, BMP, or SVG image file to the current page.
- Imported SVG files are converted to PNG on load and treated as image elements without decomposing them into vector elements.
- Place image elements at the center of the page and scale them down as needed to fit within the canvas at their initial display size. Leave smaller images at their original size.
- Image elements can be selected, moved, resized, rotated, copied, pasted, grouped, and deleted.
- Stroke width, stroke style, fill, arrowheads, font, and style reset do not apply to image elements.
- Embed image data in the saved JSON as Base64-encoded PNG so the images remain available when the saved file is moved to another host.
- Every drawing element has a persistent ID in the saved JSON. If an existing saved file lacks IDs, assign unique IDs on load and preserve the drawing's appearance and coordinates.
- Assign new persistent IDs to drawing elements created by copying, pasting, or applying drawings through MCP. These IDs must differ from those of the copied or input elements.
- Implement settings for color, stroke width, and font.
- Support common input devices such as mice, touchscreens, and pen tablets.
- Set the minimum zoom to 10%, the maximum to 400%, and the initial value to 100%.
- Clamp out-of-range zoom input to the minimum or maximum value, as appropriate.
- Apply changes to the zoom field only when the user presses Enter or moves focus away from the field.
- When the zoom changes, update the displayed canvas size to match the zoom level.
- Set the canvas width to 1920px and its height to 1080px.
- Allow drawing across the entire canvas.
- Limit the document to 20 pages.
- Disable the Add Page button when the document reaches 20 pages.
- Disable the Delete Page button when the document contains 1 page.
- Ignore Undo or Redo when its history is empty.
- Accept drawing input only when an input device is available.
- If drawing input is interrupted, end the current drawing operation.
- Ask for confirmation before deleting a page.
- Save images from the currently displayed page only, independently of the zoom level and scroll position.
- When no drawing elements are selected, crop to the bounding box enclosing all drawing elements on the current page.
- When drawing elements are selected, crop to the bounding box enclosing all selected drawing elements.
- When drawing elements are selected, render only the selected elements in the image.
- Disable image saving when the current page contains no drawing elements.
- Calculate the padding needed from the rendered extents and add it to the crop area to avoid clipping strokes, arrowheads, rotated shapes, and other visible details.
- Use the same crop area for PNG and SVG.
- Save PNG images at 1px per 1 canvas coordinate unit.
- Save standard drawing elements as vectors in SVG, and embed only imported images as `<image>` elements with Base64 data URIs. Assign each drawing element the same persistent ID it has in the saved JSON.
- Default to a transparent background when saving an image, with an option to use the same white background as the displayed canvas.
- Exclude selection outlines, resize handles, rotation handles, and the rubber band from saved images.
- Commit any text edit in progress before saving the image.
- Save only finalized drawing elements and exclude previews of shapes still being created.
- Allow images to be saved even when the page is locked.
- Determine the image format from the save dialog filter or the filename extension.
- If the filename has no extension, automatically append `.png` or `.svg` according to the selected format.
- If the save dialog filter and the filename extension differ, use the entered extension.
- Follow the standard file dialog's behavior for confirming whether to overwrite an existing file.
- If saving an image fails, display an error and allow the same save operation to be retried.
- Choose “Save Image...” from the “File” menu to open the image save settings dialog.
- In the image save settings dialog, the user can choose PNG or SVG and a transparent or white background. The default background is transparent.
- Choosing “Save...” in the image save settings dialog opens the standard file dialog with the chosen image format as its initial filter.
- Canceling either the image save settings dialog or the standard file dialog ends the operation without saving an image.
- If saving an image fails, retain the image save settings and offer “Retry” and “Cancel.”

## What to Display

- A large white whiteboard canvas.
- A slim top bar.
- The board title.
- A toolbar at the top with controls for the pen, eraser, shapes, text, editing, zoom, and page operations.
- Show a “File” menu in the menu bar with “Import Image...” and “Save Image...” commands.
- Group the top toolbar controls in this order: basic tools, shape tools, text controls, editing actions, style settings, view controls, and page operations.
- Arrange the page controls in this order: page number, previous page, next page, add page, delete page, and page lock.
  Place the page lock button last.
- Show an overflow button when some toolbar items do not fit within the window width. Clicking the button toggles
  the overflow panel. Keep the panel open when the mouse pointer leaves it or the user operates a control inside it.
  Close it when the user clicks the same overflow button again.
- Move the actual toolbar controls into the overflow panel, where they share the same state and behavior.
  Align the first control in the overflow row with the left edge of the regular row, and extend the background to the left edge of the outer toolbar.
  Size the page number label to fit its contents. After Qt lays out the controls, use the left edge of the first control
  and the right edge of the last control to set equal left and right padding for the overflow panel background.
  Canvas interactions remain available outside the visible panel area.
- Use a dark charcoal gray background for the top toolbar to give the color-coded button accents a subdued appearance.
- Use subdued button background colors to distinguish roles on the top toolbar. Use cyan tones for basic tools, green for shape tools, yellow for text, blue for editing, orange for style settings, cyan for zoom, rose for page operations, and a stronger red for destructive actions such as deletion.
- Style toolbar spin boxes and combo boxes consistently as pill-shaped inputs with light gray backgrounds, rounded corners, and subtle borders.
  Use a split-button layout for spin boxes, with the value in the center, the decrement button on the left, and the increment button on the right.
  Match the visual height of the combo boxes to that of the split-button spin boxes.
- Selection outlines, resize handles, and rotation handles for selected drawing elements.
- Controls for color, line width, line style, and font settings.
- Place the font settings button immediately to the right of the text tool.
- Provide Copy and Paste in the top toolbar’s editing group as well as through keyboard shortcuts.
- Initially show 1 round floating action button at the right edge of the whiteboard. The user can drag it vertically to reposition it. Clicking it expands the action list up or down, depending on its position, for quick access to Select, Reset, Undo, Redo, Copy, and Paste.
- Save the vertical position of the floating action button in the settings.
- Keep the floating action menu expanded after the user clicks Undo or Redo.
- Animate the floating action menu’s child buttons so they slide smoothly into and out of view as the menu opens and closes.
- Keep the “Select” child button next to the parent FAB whether the FAB is in the upper or lower half of the screen. Reverse the child button order when the menu expands upward, and update the order if the FAB is dragged across the vertical midpoint of the screen while expanded.
- When the mouse pointer hovers over a child button in the floating action menu, show the action name in a dark callout label to the left of the button.
  Keep the child button at its original size so the expanded button column stays in place.
  Add a pointer on the right edge of the callout aimed at the child button, and let mouse input pass through the callout.
  Display action names independently of standard tooltips, with enough width to show long Japanese labels in full.
  Keep the invisible area of the floating action menu from intercepting object selection on the right side of the canvas.
- Use the system locale to display UI text in Japanese for Japanese locales and in English for all other locales.
- The page number.
- Controls for previous page, next page, add page, and delete page.
- Subtle teal accents.
- Use the SVG icons under `whiteboard-app/assets/icons/` for the toolbar and controls.
- Use the PNG files and the macOS icns file under `whiteboard-app/assets/appicon/` for the application icon.
- Base the application icon on the white board in `design/whiteboard-concept-1-minimal.png`, with a pen and a stroke in progress overlaid on it.
- Icons to use:
  - `select.svg`
  - `pen.svg`
  - `eraser.svg`
  - `line.svg`
  - `rectangle.svg`
  - `rounded-rectangle.svg`
  - `polyline.svg`
  - `bezier.svg`
  - `arc.svg`
  - `circle.svg`
  - `ellipse.svg`
  - `text.svg`
  - `undo.svg`
  - `redo.svg`
  - `copy.svg`
  - `paste.svg`
  - `send-backward.svg`
  - `bring-forward.svg`
  - `zoom-in.svg`
  - `zoom-out.svg`
  - `page-prev.svg`
  - `page-next.svg`
  - `page-add.svg`
  - `page-delete.svg`
  - `page-lock.svg`
  - `page-unlock.svg`
  - `color.svg`
  - `fill-color.svg`
  - `stroke-width.svg`
  - `font.svg`

## Operations

- Open the whiteboard screen.
- Select an editing tool from the toolbar.
- Use the pen tool to draw freehand curves on the whiteboard.
- Use the eraser tool to delete drawing elements.
- Use the selection tool to select drawing elements.
- With the selection tool active, drag across an empty area to select multiple objects with a rubber-band selection box.
- Drag a selected drawing element to move it.
- Drag multiple selected drawing elements to move them together.
- Copy and paste selected drawing elements.
- Move selected drawing elements forward or backward by 1 position in the stacking order.
- Drag a corner handle to resize a selected drawing element.
- Use the shape tools to place straight lines, rectangles, rounded rectangles, and circles.
- Use the polyline tool to place a polyline with multiple points.
- With the Bézier curve tool, click to add each point the curve passes through. Double-click or press Enter to finish, or press Esc to cancel.
- Use the arc tool to place a circular arc and adjust its angles.
- Use the circle tool to place a circle.
- Change the arrowhead shapes at the endpoints of straight lines, open polylines, Bézier curves, and circular arcs.
- Use the text tool to place text.
- Change the color, line width, corner radius of rounded rectangles, line style, and font settings.
- Change the color while a non-text drawing element is selected to update its drawing or outline color.
- Undo an action.
- Redo an undone action.
- Check or change the zoom level.
- Go to the previous or next page.
- Add a page.
- Confirm before deleting a page.
- Save when the application exits.
- Load saved content when the application starts.
- Save the currently displayed page as a PNG or SVG image.
- Import PNG, JPEG, BMP, or SVG image files into the current page.
- Choose “Save Image...” from the “File” menu to open the image save settings dialog, then specify the format and background and save the image.
- Use keyboard shortcuts to select tools, undo or redo, zoom, navigate between pages, add pages, and delete pages.
- Use the following keyboard shortcuts: Select `Ctrl+1`, Pen `Ctrl+2`, Eraser `Ctrl+3`, Line `Ctrl+4`, Rectangle `Ctrl+5`, Circle `Ctrl+6`, Text `Ctrl+7`, Polyline `Ctrl+8`, Bézier Curve `Ctrl+9`, Arc `Ctrl+0`, start extending a polyline or Bézier curve `Ctrl+click endpoint` (`Control+click` on macOS), close a polyline or Bézier curve `Ctrl+Shift+C`, open a polyline or Bézier curve `Ctrl+Shift+O`, delete selected elements `Delete` / `Backspace`, move selected elements backward by 1 position `Ctrl+[`, move selected elements forward by 1 position `Ctrl+]`, send selected elements to the back `Ctrl+Shift+[`, and bring selected elements to the front `Ctrl+Shift+]`. Use the standard Undo/Redo and Zoom In/Out shortcuts. Use `Alt+Left` / `Alt+Right` to navigate between pages, `Ctrl+Shift+N` to add a page, and `Ctrl+Shift+Backspace` to delete a page.
- On macOS, use the physical Control key for shortcuts that select tools, move selected elements backward or forward in the stacking order, add pages, or delete pages.
- When the mouse pointer enters an action button, show help after 2 seconds and keep it visible for 3 seconds.
- Add “Keyboard Shortcuts” to the Help menu to display the shortcut list.

## State and Processing Flow

- On first launch, display a white canvas, slim top bar, top toolbar, board title, and page number in accordance with the chosen design.
- Load any saved settings, pages, and drawing content at startup.
- If a saved window size is available, restore the window to the size it had when the application last exited.
- If no window size has been saved, start at the default size, which shows all toolbar buttons and controls.
- Selecting a tool makes it the active input tool.
- Drawing updates the canvas content according to the active tool.
- Selecting a drawing element with the selection tool displays a selection outline and corner handles.
- Moving or resizing a selected drawing element updates the drawing content.
- Committing a text edit to a text object updates the drawing content.
- Record editing actions in the Undo/Redo history.
- Treat actions executed from the floating action button as the same editing actions and enable or disable them according to the history, selection state, and clipboard contents.
- When adding a page, create a new blank page immediately after the current page and switch to it. The application supports up to 20 pages.
- When the document reaches the 20-page limit, disable the Add Page button to prevent further additions.
- When the user invokes Delete Page, ask for confirmation before removing the target page.
- When only 1 page remains, disable the Delete Page button to prevent deletion of the last page.
- When zooming, clamp the zoom level to the range from 10% to 400%.
- Save settings, pages, and drawing content when the application exits.

## Protection Against Save and Restore Failures

- Trigger normal saves on exit, after document changes through MCP, and after successful imports of drawing data or image files. Keep the existing behavior for routine drawing operations and settings changes, which do not trigger a save each time.
- For a normal save, write all data to a temporary file and report success only after confirming that the replacement is complete. If the write is interrupted or replacement fails, retain the original file and do not fall back to writing to it directly.
- If saving fails, retain the document, settings, and Undo/Redo history and suspend saving. Editing remains available under the existing lock conditions, but automatic saving stops.
- Notify the user of the save location and the reason for the failure. Provide access to details and a “Retry Save” action from the persistent save status indicator. Avoid duplicate notifications for the same failure.
- When the user explicitly retries, save the latest document and settings. Resume normal saving only after all of that data has been saved successfully.
- If saving fails on exit, offer “Retry Save,” “Cancel Exit,” and “Exit Without Saving.” Default to “Cancel Exit.” After the user chooses “Exit Without Saving,” do not attempt another save.
- When checking for unsaved changes, account for drawing content, the current page, settings such as the active tool and color, zoom level, scroll position, window size, and FAB position. The document revision alone is insufficient.
- At startup, distinguish a missing file from access denial, read failure, or corruption. Start with a new document only after confirming that the file is absent.
- For an existing file, read it in full, parse the JSON, and validate its structure before applying the entire document. Treat a page count outside 1–20, invalid structures or types, corrupted images, and unresolvable connections as restore failures. Do not truncate the data or apply it partially.
- Preserve defaults for optional keys in legacy data, the handling of missing and duplicate IDs, migration to per-page zoom, and existing numeric normalization.
- If restoration fails, suspend editing and normal saving to protect the original file. On exit, leave the original intact and avoid writing default state or window settings over it. Lift these restrictions only after “Reload Saved Data” succeeds in full from the same save location.
- If the file disappears after a restore failure, keep the current session from switching to a new document. Show instructions for manually repairing the original file or moving it to a safe location, then reloading or restarting.
- If the file is confirmed absent but the new save directory cannot be created, retain the new document with saving suspended. Allow the user to recover by explicitly retrying the save.
- While saving is suspended, exporting all pages to `.whiteboard` can recover the drawing content. Because the export excludes application settings, it does not count as a successful normal save. Reject all file exports, including image exports, that resolve to the same underlying file as the normal save destination.
- Do not add backup version management, partial recovery, save location switching, periodic saving, or a new MCP save tool.

## Detailed Interaction Review

Because the application includes complex editing, shape and object manipulation, drag operations, keyboard shortcuts, and state transitions, document the actions for each tool and the objects they act on.

### Operations by State

| State | Action | Behavior | Priority and notes |
| --- | --- | --- | --- |
| Pen tool active | Drag on the canvas | Draw the drag path as a freehand curve | Clear the selection after drawing |
| Eraser tool active | Drag over drawing elements | Delete drawing elements that overlap the drag position | Clear the selection after deleting |
| Selection tool active | Click a drawing element | Select the drawing element at the click position | If multiple elements overlap, select the frontmost one |
| Selection tool active | Hold Ctrl and click a drawing element | Add the drawing element at the click position to the current selection | Use Control+click on macOS. Extending a polyline or Bézier curve from an endpoint takes priority |
| Selection tool active | Press the left mouse button in a blank area and drag | Show a rubber-band rectangle and highlight the objects within it as selected | Finalize the selection when the mouse button is released |
| Selection tool active | Drag inside a selected drawing element | Move the selected drawing elements | Dragging a corner handle takes priority and resizes the selection |
| Selection tool active | Arrow keys | Move the selected drawing elements by 1px | Available only when drawing elements are selected |
| Selection tool active | Drag a corner handle on a selected drawing element | Resize the selected drawing elements | Dragging a polyline vertex handle takes priority and moves that vertex |
| Selection tool active | Drag the rotation handle on a selected drawing element | Rotate the selected drawing elements | Hold Shift to rotate in 15-degree increments. For multiple selections and groups, rotate around the center of the selection bounds as they were when the drag began |
| Selection tool active | Double-click the rotation handle of a single element | Reset the rotation angle to 0 degrees | Individual circles cannot be rotated |
| Polyline object selected | Drag the vertex handle at an endpoint or bend | Reshape the polyline by moving only that vertex | Vertex handle operations take priority over moving or resizing |
| Text object selected | Double-click | Open an inline editor populated with the existing text and update the text when the edit is committed | The text editor supports multiline input |
| Editing text | Move focus, press Ctrl+Enter, or press Ctrl+Return | Commit the input | Apply the committed text to the text object |
| Polyline tool active | Click the canvas | Add a vertex | Double-clicking, pressing Enter or Esc, and clicking near the start point take priority |
| Creating a polyline | Double-click or press Enter | Commit the vertices entered so far as a polyline | With 3 or more points entered, clicking near the start point or pressing Ctrl+Enter commits a closed polyline |
| Creating a polyline | Esc | Cancel the polyline in progress | Uncommitted vertices do not become drawing elements |
| Open polyline selected | Ctrl+click the start or end point | Select the polyline and extend it from that endpoint by adding vertices | Use Control+click on macOS. A regular click gives priority to vertex movement or selection |
| Extending a polyline | Click near the opposite endpoint of the existing polyline | Commit a closed polyline that includes the added segments | Treat the connection as the `closed` closing segment without adding the opposite endpoint as a duplicate vertex |
| Bézier curve selected | Ctrl+click the start or end point | Select the Bézier curve and extend it from that endpoint by adding points the curve passes through | Use Control+click on macOS. A regular click gives priority to vertex movement or selection |
| Extending a Bézier curve | Double-click or press Enter | Commit the Bézier curve with the added points | Press Esc to cancel the extension |
| Creating a Bézier curve | Click near the start point or press Ctrl+Enter | Commit the points entered so far as a smooth, closed Bézier curve | Available only when 3 or more points have been entered |
| Open polyline selected | Ctrl+Shift+C | Close the polyline by connecting its start and end points |  |
| Closed polyline selected | Ctrl+Shift+O | Remove the closing segment to reopen the polyline |  |
| Closed polyline selected | Ctrl+Shift+click a vertex | Reopen the polyline by breaking it between the clicked vertex and the preceding vertex |  |
| Open Bézier curve selected | Ctrl+Shift+C | Turn the curve into a smooth, closed Bézier curve | Remove the endpoint arrowheads |
| Closed Bézier curve selected | Ctrl+Shift+O | Reopen the Bézier curve |  |
| Drawing elements selected | Delete or Backspace | Delete the selected drawing elements |  |
| Drawing elements selected | Copy | Copy the selected drawing elements | Use Command-C on macOS |
| Copied elements available | Paste | Duplicate the copied elements on the current page and select the duplicates | Use Command-V on macOS |
| Editing the zoom level | Press Enter or move focus | Clamp the input to the range from 10% to 400% and apply it | The display zoom stays unchanged while the value is being edited |

### Interaction targets

| Target | Action | Behavior |
| --- | --- | --- |
| Interior of a drawing element | Drag with the Selection tool | Move the drawing element |
| Corner handle on a drawing element | Drag with the Selection tool | Resize the drawing element |
| Polyline endpoint | Drag while the polyline is selected | Move only that vertex |
| Polyline bend | Drag while the polyline is selected | Move only that vertex |
| Start or end point of an open polyline | Ctrl+click | Extend the polyline from that endpoint |
| Start or end point of a Bézier curve | Ctrl+click | Extend the Bézier curve from that endpoint |
| Vertex of a closed polyline | Ctrl+Shift+click | Break the polyline between the clicked vertex and the preceding vertex |
| Near the midpoint of a straight line or a polyline segment | Click with the Selection tool | Select the corresponding straight line or polyline |
| Text object | Double-click with the Selection tool | Open the inline editor to change the text |
| Blank area | Click with the Selection tool | Clear the selection if there is no object to select |
| Blank area | Drag with the Selection tool | Select the objects within the rubber-band rectangle |

### Reversible operations and state transitions

- Support creating, extending, closing, reopening, reshaping by moving vertices, canceling, and saving polylines, as well as rendering and hit testing after loading.
- Close an open polyline with Ctrl+Shift+C or by clicking near the start point while creating it.
- Reopen a closed polyline with Ctrl+Shift+O or by Ctrl+Shift+clicking a vertex.
- Support creating, extending, closing, reopening, reshaping by moving points the curve passes through, canceling, and saving Bézier curves, as well as rendering and hit testing after loading.
- Close an open Bézier curve with Ctrl+Shift+C or by clicking near the start point while creating it.
- Reopen a closed Bézier curve with Ctrl+Shift+O.
- Clear the selection after Undo/Redo, page navigation, drawing, or erasing.
- Include the `closed` closing segment in rendering and hit testing after saving and reloading.
- Saving an image leaves the document, selection, and Undo/Redo history unchanged.

### OS and input device differences

- On macOS, use Control+click for the polyline extension action that uses Ctrl+click.
- On macOS, use Control+click for the Bézier curve extension action that uses Ctrl+click.
- Use Delete or Backspace to delete selected drawing elements.
- Support common input devices, including mice, touchscreens, and pen tablets.

## Representative examples and expected results

| Example | Input or action | Expected result |
| --- | --- | --- |
| Initial display | Launch the app | The app displays a white canvas, a slim top bar, a toolbar at the top, the board title, and the page number, consistent with the chosen design |
| Restore window size | Resize the window, quit the app, and relaunch it | The window opens at the size it had when the app last closed |
| Select a tool | Choose an editing tool from the toolbar | The chosen tool becomes the active input tool |
| Draw with the pen | Select the Pen tool and drag on the whiteboard | The drag path appears as a freehand curve |
| Erase | Select the Eraser tool and drag over drawing elements | Drawing elements that overlap the drag position are deleted |
| Select an element | Choose the Selection tool and click a drawing element | A selection outline and corner handles appear on the drawing element |
| Move with the mouse | Drag from inside a selected drawing element | The selected drawing elements move by the drag distance |
| Move with the keyboard | Select drawing elements and press an arrow key | The selected drawing elements move by 1px |
| Resize | Drag a corner handle on a selected drawing element | The selected drawing elements are resized |
| Reshape a polyline at a vertex | Select a polyline object and drag an endpoint or bend handle | Only the dragged vertex moves, reshaping the polyline |
| Delete selected elements | Select drawing elements and press Delete or Backspace | The selected drawing elements are deleted |
| Edit text | Double-click a text object with the Selection tool, edit the text, and commit the change | The text object displays the updated text |
| Change text color | Select a text object and change its color | The selected text object changes color |
| Change the text font | Select a text object and change its font | The selected text object uses the new font |
| Enter multiline text | Enter multiple lines in the text field and commit the input | Multiline text is placed on the canvas |
| Place shapes | Use the Shape tool to create straight lines, rectangles, rounded rectangles, and circles | The chosen shape is placed on the canvas |
| Adjust rounded corners | Select a rounded rectangle and adjust its corner roundness | The corners of the selected rounded rectangle change |
| Place a polyline | Click to add multiple vertices with the Polyline tool, then double-click or press Enter to commit | A polyline connecting the points is placed on the canvas |
| Extend a polyline | Ctrl+click the start or end point of an open polyline (Control+click on macOS) and add vertices | New segments are added at the endpoint of the existing polyline |
| Extend a Bézier curve | Ctrl+click the start or end point of a Bézier curve (Control+click on macOS), add points for the curve to pass through, and double-click or press Enter to commit | The new points are added at the selected end of the existing Bézier curve |
| Close a polyline | Enter 3 or more points with the Polyline tool and click near the start point, or select a polyline and press Ctrl+Shift+C | The start and end points are connected to form a closed polyline |
| Open a polyline | Select a closed polyline and press Ctrl+Shift+O, or Ctrl+Shift+click a vertex of a closed polyline | The closing segment is removed, leaving an open polyline |
| Close a Bézier curve | Enter 3 or more points with the Bézier Curve tool and click near the start point, or select a Bézier curve and press Ctrl+Shift+C | The result is a smooth, closed Bézier curve |
| Open a Bézier curve | Select a closed Bézier curve and press Ctrl+Shift+O | The result is an open Bézier curve |
| Select a straight line near its midpoint | Click near the midpoint of a straight line with the Selection tool | The straight-line object is selected |
| Place text | Use the Text tool to click a position, enter text, and commit the input | The committed text is placed at the click position |
| Undo | Invoke Undo after drawing | The most recent edit is undone |
| Redo | Invoke Redo after Undo | The undone edit is restored |
| Empty Undo/Redo history | Invoke Undo or Redo when the history is empty | The action has no effect and the drawing stays the same |
| Zoom outside the supported range | Enter a zoom level below 10% or above 400% | The zoom level is clamped to the minimum of 10% or the maximum of 400% |
| Add a page | Invoke Add Page | A new blank page is inserted after the current page, up to a maximum of 20 pages. The app switches to the new page and updates the page number |
| Page count upper limit | Check whether a page can be added when there are 20 pages | The Add Page button is disabled and no page is added |
| Delete a page | Invoke Delete Page | A confirmation prompt appears before deletion. The page is deleted once confirmed |
| Page count lower limit | Check whether a page can be deleted when only 1 page remains | The Delete Page button is disabled and the last remaining page cannot be deleted |
| Save and load | Change the drawing and settings, quit the app, and relaunch it | The saved settings, pages, and drawing content are loaded |
| Save all drawing elements as an image | Save an image with no drawing elements selected | The area enclosing all drawing elements on the current page is saved in the specified PNG or SVG format |
| Save the selection as an image | Select multiple drawing elements and save an image | The area enclosing all selected drawing elements is saved in the specified PNG or SVG format |
| Import an image | Import a PNG, JPEG, BMP, or SVG file, or an image from the OS clipboard | The image is added as an image element at the center of the visible area when selected through the file picker or pasted, or at the drop position when dragged and dropped. The image is embedded in the saved JSON as PNG data |

## Design guidelines

- Use `design/whiteboard-concept-1-minimal.svg` as the design reference.
- Keep the interface simple and uncluttered, with ample whitespace.
- Make the canvas the focal point and keep the toolbar and status indicators understated.
- Use a white canvas, a slim top bar, and subtle teal accents.
- Use a dark charcoal gray toolbar background, with a bottom border and a subtle shadow to distinguish it from the canvas.
- Use thin separators to distinguish groups in the toolbar.
- Use the 24x24 SVG icons under `whiteboard-app/assets/icons/`.
- Use simple line icons with `#344054` strokes, consistent with the chosen design.
- Omit status indicators from the chosen design, such as “Sharing.”
- Omit the participant-style cursors shown in the chosen design.
- Keep error messages and confirmation prompts unobtrusive so they interrupt the workflow as little as possible.
- Treat a locked page as a template for copying. Allow only selection, copying, page navigation, zooming, and scrolling.

## Creating diagrams with AI

- On normal startup, the application runs as a Streamable HTTP MCP server at `127.0.0.1:8765/mcp`.
- MCP clients connect by URL to the running application and do not launch it automatically.
- When launched with `--mcp`, the application runs as an MCP server over standard input and output for compatibility.
- HTTP connections are restricted to loopback addresses and localhost origins. The server validates the session ID and protocol version.
- AI can retrieve the current state and the elements on each page, apply a diagram in one operation, batch-update and delete
  elements on the current page by persistent ID, retrieve a PNG of the current page, and undo the most recent change.
- A diagram can be applied to a new page, appended to the current page, or used to replace the contents of the current page.
- The application validates all elements before applying a diagram and treats each call as a single Undo operation.
- For batch updates and deletions by ID, the application also validates all requests before executing them and treats each call as a single Undo operation.
- Use the element list to obtain the document `revision`, and pass the same value as `expectedRevision` for updates, deletions, and combined changes.
  If the document has changed since it was read, the application rejects requests based on the stale state.
- `whiteboard/elements/apply` batches additions, updates, and deletions and returns the mapping from each new element's `clientId` to its persistent ID.
- The application rejects additions to or replacement of the current page while it is locked. A new page is inserted immediately after the current page, subject to the 20-page limit.
- Diagram application is automatically approved in all modes. For other changes, such as Undo, the application asks the user for confirmation before proceeding and leaves the state unchanged if the user declines. Save and restore protection checks also apply to automatically approved operations.
- Under normal conditions, the application attempts to save successful changes to the same location used for regular operations. While saving is suspended, changes are applied in memory and autosave is skipped. The saved JSON format remains unchanged.
- MCP status and document change results include `persistence`. If an edit is applied but saving fails, the result still reports successful application and retains the ID mapping, while returning `persisted:false` and the failure status. A save failure alone does not trigger a retry of the same edit.
- While restore protection is active, MCP rejects document reads and changes with `restore_blocked`. `initialize` and `tools/list` remain available, and status requests report `documentAvailable:false`.
- MCP supports the application's existing shapes, image elements, and straight connectors that follow the elements they attach to. No UML-specific elements are added.

## Exchanging Drawing Data

- Use the drawing data import and export commands in the File menu to exchange all pages or just the current page in editable form
  using a `.whiteboard` file. The file contains JSON with a format identifier and version.
- All elements, embedded images, groups, connector attachments, stacking order, page locks, and per-page view positions are preserved.
- Import inserts pages immediately after the current page and preserves existing pages, the page currently displayed, and operation settings.
  The application assigns new persistent IDs and remaps connector endpoints in a single operation that can be undone or redone as one step.
- The application rejects the entire import if it would exceed the 20-page limit or if the format, elements, images, or connections are invalid. No partial import is applied.
  Legacy autosave JSON is accepted after validation, and elements without IDs are assigned IDs during import.
- Import is disabled while the current page is locked. Export is available even when the page is locked or empty.
- Exchange files omit operation settings such as window size and the selected tool, along with Undo/Redo history.
  Full document replacement, exporting only selected elements, and adding MCP tools are outside the initial scope.

## Out of Scope

- Simultaneous editing by multiple users.
- Cloud synchronization.
- Account management.
- Seminar streaming.
- Chat.
- Recording.
- Participant management.
- Template management. Page locking to protect pages intended only for copying is in scope.
- In-app AI inference, chat, and prompt entry UI. AI integration uses an external MCP client.
- Implementation of actual shared state.
- Participant cursors.

## Open Issues

- None
