# Whiteboard App Use-Case Specification

## 1. Overview

This document defines the use cases (UCs) for a whiteboard app for online seminars.

## 2. App Type

- Type: Editor app
- Description: The app is primarily used to draw, edit, and review content on a whiteboard during seminars.

## 3. Scope

In scope:

- Display the whiteboard screen.
- Add freehand strokes, shapes, polylines, and text.
- Add Bézier curves, circular arcs, and circles.
- Set endpoint arrowheads for straight lines, open polylines, Bézier curves, and circular arcs.
- Delete drawing elements.
- Select, move, resize, and rotate drawing elements.
- Select multiple drawing elements with a rubber-band selection.
- Move or delete multiple selected drawing elements in a single operation.
- Copy and paste selected drawing elements.
- Change the stacking order of selected drawing elements.
- Use edge handles to resize rectangles, ellipses, and circles perpendicular to the dragged edge.
- Change the angles of circular arcs.
- Edit the content of text objects.
- Change the color and font of text objects.
- Reset color, fill, line width, line style, arrowheads, and font to the standard style.
- Enter multiline text.
- Undo/Redo.
- Zoom.
- Keyboard shortcuts.
- Display a list of keyboard shortcuts in the Help menu.
- Add and delete pages, navigate between pages, and display the page number.
- Save and load settings, pages, and drawing content.
- Save drawing elements on the current page as a PNG or SVG image.
- Import PNG, JPEG, BMP, or SVG image files or an image from the OS clipboard into the current page.
- Display a toolbar using existing SVG icons.
- Allow an external MCP client to retrieve state, apply a diagram in a single operation, verify the result as a PNG, and undo.

Out of scope:

- Simultaneous editing by multiple users.
- Cloud synchronization.
- Account management.
- Seminar broadcasting.
- Chat.
- Recording.
- Participant management.
- Template management.
- In-app AI inference, chat, and prompt entry UI.
- Implementation of actual shared state.
- Participant cursors.

Assumptions:

- The canvas is 1920px wide and 1080px high.
- The maximum page count is 20.
- The minimum page count is 1. The last remaining page cannot be deleted.
- The zoom level ranges from 10% to 400%, with an initial value of 100%.
- Saved settings include the zoom level, selected tool, selected color, line width, line style, font settings, and window size.

## 4. Actors

| Actor | Description |
| --- | --- |
| Instructor or facilitator | Uses the whiteboard to explain material during a seminar |
| Participant | Views the whiteboard while following the explanation |
| External MCP client | Sends AI instructions as structured MCP tool calls |

## 5. Use Cases

| UC ID | Use Case | Overview |
| --- | --- | --- |
| UC-001 | Edit the whiteboard | The instructor or facilitator selects tools to draw on the canvas and add shapes, polylines, Bézier curves, circular arcs, circles, and text |
| UC-002 | Undo and redo edits | Use Undo/Redo to navigate the edit history |
| UC-003 | Manage pages | Navigate between pages, add and delete pages, and check the page number |
| UC-004 | Change the zoom level | Adjust the zoom level, clamping it to the allowed range |
| UC-005 | Restore saved content | Load saved settings, pages, and drawing content on startup and save them on exit |
| UC-006 | Create a diagram from AI instructions | Apply a diagram from an MCP client in a single operation and verify the result as a PNG |
| UC-007 | Save the current page as an image | Save the area occupied by all drawing elements on the current page or by the selected drawing elements as a PNG or SVG |
| UC-008 | Import an image | Add a PNG, JPEG, BMP, or SVG image file or an image from the OS clipboard to the current page as an image element |

## 6. UC-001 Edit the Whiteboard

### 6.1 Actors

| Actor | Description |
| --- | --- |
| Instructor or facilitator | Edits content on the whiteboard |

### 6.2 Purpose

To illustrate the material during a seminar, the instructor or facilitator adds freehand strokes, shapes, polylines, Bézier curves, circular arcs, circles, and text to the canvas. They can delete unwanted elements, move, resize, or rotate existing elements, and edit arc angles, arrowheads, or text.

### 6.3 Preconditions

- The whiteboard screen is visible.
- An input device is available.
- The UI language follows the system locale. The UI appears in Japanese for Japanese locales and in English for all other locales.

### 6.4 Trigger

The instructor or facilitator selects an editing tool from the toolbar.

### 6.5 Basic Flow

1. The instructor or facilitator selects the Selection, Pen, Eraser, Shape, or Text tool.
2. The app updates the active tool.
3. The instructor or facilitator interacts with the canvas.
4. The app updates the drawing content according to the active tool.
5. The app records the edit in the Undo/Redo history.

### 6.6 Alternative Flows

| ID | Condition | Behavior |
| --- | --- | --- |
| AF-001 | The Pen tool is active | Draw a freehand stroke along the drag path |
| AF-002 | The Eraser tool is active | Delete drawing elements that overlap the pointer as it is dragged |
| AF-003 | The Shape tool is active | Add a straight line, rectangle, or circle to the canvas |
| AF-004 | The Text tool is active | Show an inline multiline text field at the clicked position and place the text when the user confirms the entry |
| AF-005 | The Selection tool is active | Select a drawing element at the clicked position and let the user drag selected elements to move or resize them |
| AF-005a | The user drags the rotation handle of a selected drawing element | Rotate an individual element around its center. Rotate a multi-selection or group around the center of its selection bounds at the start of the drag. Snap to 15-degree increments while Shift is held |
| AF-006 | The user double-clicks a text object with the Selection tool | Show an inline multiline text field prefilled with the existing text and update the text when the user confirms the edit |
| AF-007 | The user changes the color or font while a text object is selected | Update the selected text object's color or font |
| AF-008 | The user presses Delete or Backspace while a drawing element is selected | Delete the selected drawing element |
| AF-009 | The Polyline tool is active | Add a vertex with each click. Double-clicking or pressing Enter places the polyline |
| AF-010 | The user drags an endpoint or intermediate vertex handle on a selected polyline | Reshape the polyline by moving only the corresponding vertex |
| AF-011 | The user clicks near the start point while creating a polyline or presses Ctrl+Shift+C with a polyline selected | Connect the start and end points to close the polyline |
| AF-012 | The user Ctrl+clicks (Control+clicks on macOS) the start or end point of an open polyline | Select the clicked polyline and extend it by adding vertices from that endpoint |
| AF-012a | The user clicks near the opposite endpoint of the existing polyline while extending it | Finalize the polyline as a closed polyline that includes the added segments. Do not add the opposite endpoint as a duplicate vertex |
| AF-013 | The user selects a closed polyline and presses Ctrl+Shift+O or Ctrl+Shift+clicks one of its vertices | Remove the closing segment to open the polyline. When the user clicks a vertex, open the polyline between that vertex and the preceding one |
| AF-014 | The Bézier Curve tool is active | Add a point for the curve to pass through with each click. Double-clicking or pressing Enter places a smooth Bézier curve through 2 or more points |
| AF-014a | The user Ctrl+clicks (Control+clicks on macOS) the start or end point of a Bézier curve | Select the clicked Bézier curve and extend it by adding points for the curve to pass through from that endpoint |
| AF-015 | The Circular Arc tool is active | Add a circular arc with equal major and minor diameters |
| AF-016 | The Circle tool is active | Add a circle with equal major and minor diameters |
| AF-017 | The user changes the arrowhead style of a straight line, open polyline, Bézier curve, or circular arc | Update the arrowhead styles at the start and end points |
| AF-018 | The user drags an edge handle on a rectangle, ellipse, or circle | Resize the element perpendicular to the dragged edge |
| AF-019 | The user drags an angle handle on a circular arc | Change the start or end angle of the arc |
| AF-020 | The user drags across an empty area with the Selection tool | Display a rubber-band selection box and select the drawing elements within it |
| AF-021 | The user drags multiple selected drawing elements | Move the selected drawing elements together |
| AF-022 | The user presses Delete or Backspace while multiple elements are selected | Delete the selected drawing elements in a single operation |
| AF-022a | The user holds Ctrl and clicks a drawing element with the Selection tool | Add the clicked drawing element to the current selection. On macOS, use Control+click |
| AF-023 | The user invokes Copy with drawing elements selected | Copy the selected drawing elements. On macOS, use Command-C |
| AF-024 | The user invokes Paste when copied elements are available | Duplicate the copied elements on the current page and select the duplicates. On macOS, use Command-V |
| AF-024b | The user invokes Paste when the app has no copied elements and the OS clipboard contains an image | Add the clipboard image as an image element at the center of the visible area |
| AF-024c | The user drags and drops a supported image file onto the canvas | Add an image element based on the drop position |
| AF-024a | The user invokes a bring-forward or send-backward action on selected drawing elements | Move the selected drawing elements forward or backward by 1 level in the stacking order |
| AF-025 | The user resets the style | If drawing elements are selected, restore their standard styles and reset the font of any selected text elements to the standard font. If the selection is empty, reset the default style and font for new drawing elements to the standard values |
| AF-026 | The mouse pointer enters a button used to select an action | After 2 seconds, display help for the action for 3 seconds |

### 6.7 Exception Flows

| ID | Condition | Behavior |
| --- | --- | --- |
| EF-001 | No input device is available | Do not accept drawing input |
| EF-002 | Drawing input is interrupted | End the current drawing operation |

### 6.8 Postconditions

On success:

- The drawing content is updated.
- The edit is recorded in the Undo/Redo history.

On failure:

- The app either rejects input or ends the drawing operation at the point of interruption.

### 6.9 Verification Criteria

- The Pen tool produces freehand strokes.
- The Eraser tool deletes drawing elements it overlaps.
- The Selection tool can select, move, resize, and rotate drawing elements.
- Rotated rectangular drawing elements can be resized along their own edges.
- A multi-selection or group can rotate around the fixed center of its selection bounds.
- The arrow keys move selected drawing elements in 1px increments.
- Delete or Backspace deletes selected drawing elements.
- A rubber-band selection can select multiple drawing elements.
- Multiple selected drawing elements can be moved or deleted in a single operation.
- Selected drawing elements can be copied and pasted.
- Images from the OS clipboard can be pasted, and supported image files can be imported by drag and drop.
- The stacking order of selected drawing elements can be changed.
- The content of a text object can be edited.
- The color and font of a text object can be changed.
- Text can be entered on multiple lines.
- The Shape tool can add straight lines, rectangles, and circles.
- The Polyline tool can add polylines with multiple vertices.
- A polyline can be closed.
- An existing open polyline can be extended from an endpoint.
- A straight-line object can be selected near its midpoint.
- A polyline can be reshaped by dragging its endpoints and intermediate vertices.
- Bézier curves, circular arcs, and circles can be added.
- Straight lines, open polylines, Bézier curves, and circular arcs support multiple endpoint arrowhead styles.
- Rectangles, ellipses, and circles can be resized using edge handles.
- The angles of a circular arc can be changed.
- Text is placed after the user confirms the entry.

## 7. UC-002 Undo and Redo Edits

### 7.1 Actors

| Actor | Description |
| --- | --- |
| Instructor or facilitator | Uses the edit history |

### 7.2 Purpose

Undo the most recent edit and redo it as needed.

### 7.3 Preconditions

- The whiteboard screen is visible.

### 7.4 Trigger

The instructor or facilitator invokes Undo or Redo.

### 7.5 Basic Flow

1. The instructor or facilitator invokes Undo or Redo.
2. The app checks whether the corresponding history entry is available.
3. If an entry is available, the app updates the drawing content.

### 7.6 Alternative Flows

| ID | Condition | Behavior |
| --- | --- | --- |
| AF-001 | The Undo/Redo history is empty | Ignore the operation and leave the drawing content unchanged |

### 7.7 Exception Flows

| ID | Condition | Behavior |
| --- | --- | --- |
| EF-001 | None | None |

### 7.8 Postconditions

On success:

- The corresponding edit is undone or reapplied.

On failure:

- If the history is empty, nothing changes.

### 7.9 Verification Criteria

- Undo reverses the most recent edit.
- Redo reapplies the edit that was undone.
- The app ignores the operation when the history is empty.

## 8. UC-003 Manage Pages

### 8.1 Actors

| Actor | Description |
| --- | --- |
| Instructor or facilitator | Manages pages |

### 8.2 Purpose

Organize seminar content across multiple pages.

### 8.3 Preconditions

- The whiteboard screen is visible.

### 8.4 Trigger

The instructor or facilitator performs a page operation.

### 8.5 Basic Flow

1. The instructor or facilitator invokes Previous Page, Next Page, Add Page, or Delete Page.
2. The app checks the page state.
3. Depending on the operation, the app switches the current page, adds a page, or deletes a page.
4. The app updates the displayed page number.

### 8.6 Alternative Flows

| ID | Condition | Behavior |
| --- | --- | --- |
| AF-001 | The page count has reached 20 | Disable the Add Page button and do not add a page |
| AF-002 | Page deletion is requested when there are 2 or more pages | Ask for confirmation, then delete the requested page once confirmed |
| AF-003 | There is 1 page | Disable the Delete Page button and prevent deletion of the last page |

### 8.7 Exception Flow

| ID | Condition | Behavior |
| --- | --- | --- |
| EF-001 | None | None |

### 8.8 Postconditions

On success:

- The page state and page number are updated.

On failure:

- No page is added once the page limit is reached.

### 8.9 Verification Criteria

- Pages can be added until the total reaches 20.
- The Add Page button is disabled when the page count reaches 20.
- The app asks for confirmation before deleting a page.
- The Delete Page button is disabled when there is only 1 page.

## 9. UC-004 Change the Zoom Level

### 9.1 Actors

| Actor | Description |
| --- | --- |
| Teacher / Coordinator | Changes the zoom level |

### 9.2 Objective

Display the canvas at a zoom level that makes it easy to see.

### 9.3 Preconditions

- The whiteboard screen is displayed.

### 9.4 Trigger

The Teacher / Coordinator initiates a zoom operation.

### 9.5 Basic Flow

1. The Teacher / Coordinator enters a zoom level and commits it by pressing Enter or moving focus away from the field.
2. The app checks the entered zoom level.
3. The app clamps the value to the range of 10% to 400% and updates the zoom level.

### 9.6 Alternative Flow

| ID | Condition | Behavior |
| --- | --- | --- |
| AF-001 | The entered zoom level is below 10% | Clamp it to 10% |
| AF-002 | The entered zoom level exceeds 400% | Clamp it to 400% |

### 9.7 Exception Flow

| ID | Condition | Behavior |
| --- | --- | --- |
| EF-001 | None | None |

### 9.8 Postconditions

On success:

- The zoom level is updated.

On failure:

- None.

### 9.9 Verification Criteria

- The initial zoom level is 100%.
- The zoom level is clamped to a minimum of 10% and a maximum of 400%.

## 10. UC-005 Restore Saved Content

### 10.1 Actors

| Actor | Description |
| --- | --- |
| Teacher / Coordinator | Uses saved content |

### 10.2 Objective

On the next launch, restore the settings, pages, and drawing content from the previous session.

### 10.3 Preconditions

- The app is launched or closed.

### 10.4 Trigger

On launch or exit.

### 10.5 Basic Flow

1. On launch, the app loads the saved settings, pages, and drawing content.
2. If saved content exists, the app applies it to the display.
3. If a saved window size exists, the app restores the window to its size at the end of the previous session.
4. On exit, the app saves the settings, window size, pages, and drawing content.

### 10.6 Alternative Flow

| ID | Condition | Behavior |
| --- | --- | --- |
| AF-001 | No saved content exists | Launch in the initial state |

### 10.7 Exception Flow

| ID | Condition | Behavior |
| --- | --- | --- |
| EF-001 | Save failure | No handling |
| EF-002 | Load failure | No handling |

### 10.8 Postconditions

On success:

- Saved content is restored on launch.
- Settings, pages, and drawing content are saved on exit.

On failure:

- Save and load failures are not handled.

### 10.9 Verification Criteria

- The saved settings include the zoom level, selected tool, selected color, line width, line style, font settings, and window size.
- Pages and drawing content are saved and loaded.
- On first launch, the window opens wide enough to show all toolbar buttons and controls.
- On relaunch, the window returns to its size at the end of the previous session.
- The UI text appears in Japanese when the system locale is Japanese and in English for all other locales.
- Hovering over a child button of the floating action button shows a tooltip with the action name immediately to the left of the child button, without interfering with object selection on the right side of the canvas.

## 11. Data in Scope

| Data | Description |
| --- | --- |
| Whiteboard | A drawable area 1920px wide and 1080px high |
| Page | Drawing content on 1 whiteboard page |
| Drawing element | Freehand stroke, straight line, rectangle, ellipse, polyline, Bézier curve, arc, circle, text, or image |
| Settings | Zoom level, selected tool, selected color, line width, line style, font settings, and window size |
| Icon images | SVG files under `whiteboard-app/assets/icons/` |

## 12. States and Processing Flow

| State or Operation | Trigger | Next State or Result |
| --- | --- | --- |
| Initial display | App launch | Load saved content if available. Otherwise, display the initial state |
| Tool selection | Toolbar interaction | Switch the active input tool |
| Drawing update | Canvas input | Update the drawing content according to the selected tool |
| Selection and editing | Interaction with drawing elements using the selection tool | Apply selection, movement, and resizing |
| Undo/Redo | History operation | Update the drawing content if a corresponding history entry exists. Otherwise, ignore the operation |
| Add page | Add Page action | If there are fewer than 20 pages, insert a blank page after the current page and switch to the new page. At 20 pages, disable the Add Page button |
| Delete page | Delete Page action when there are 2 or more pages | Delete the requested page after confirmation |
| Zoom change | Zoom operation | Update the zoom level within the range of 10% to 400% |
| Keyboard shortcut | Matching key input | Select the corresponding tool or perform the corresponding action |
| Show help | Select Keyboard Shortcuts from the Help menu | Display the list of keyboard shortcuts |
| Save | App exit | Save the settings, pages, and drawing content |

## 13. Business Rules

- The canvas is 1920px wide and 1080px high.
- The maximum page count is 20.
- Disable the Add Page button when the page count reaches 20.
- Disable the Delete Page button when there is only 1 page.
- Clamp the zoom level to the range of 10% to 400%.
- Apply the value from the zoom field only when the user commits the entry.
- Use these keyboard shortcuts: Select `Ctrl+1`, Pen `Ctrl+2`, Eraser `Ctrl+3`, Line `Ctrl+4`, Rectangle `Ctrl+5`, Circle `Ctrl+6`, Text `Ctrl+7`, Polyline `Ctrl+8`, Bézier Curve `Ctrl+9`, Arc `Ctrl+0`, delete selected elements `Delete` / `Backspace`, standard Undo/Redo shortcuts, standard Zoom In/Out shortcuts, page navigation `Alt+Left` / `Alt+Right`, Add Page `Ctrl+Shift+N`, and Delete Page `Ctrl+Shift+Backspace`.
- Ignore Undo/Redo operations when the corresponding history is empty.
- Exclude the selection state from saved data.
- When the zoom level changes, resize the displayed canvas to match it.
- Ask for confirmation before deleting a page.
- Save, load, and export failures are not handled.

## 14. Optional Patterns

| Pattern | Included | Details |
| --- | --- | --- |
| Adding and deleting data | Yes | Add and delete pages and drawing elements |
| Administration screen | No | No administration screen is planned |
| State management | Yes | Track the selected tool, page, zoom level, and Undo/Redo history |
| Aggregation, differences, and validation | No | No aggregation or display of differences |
| Saving and loading | Yes | Save and load settings, pages, and drawing content |

## 15. UC-006 Create a Diagram Based on AI Instructions

- The actors are the user and an external MCP client.
- On normal startup, the app exposes a Streamable HTTP Server at `127.0.0.1:8765/mcp`, and
  the MCP client connects by URL to the running app.
- When launched with `--mcp`, the app uses a standard input/output connection for compatibility.
- The MCP client retrieves the current state and applies a diagram of up to 500 elements in one batch using `new_page`, `append_current`,
  or `replace_current`.
- The MCP client can retrieve the elements and their persistent IDs for the current page or a specified page.
- The MCP client can update or delete up to 500 elements on the current page in a batch by persistent ID.
- The MCP client can apply up to 500 total add, update, and delete operations in a single request.
- Element list and state requests return the document revision. Update, delete, and combined change requests must specify that same revision.
  If the document has changed since it was read, the app rejects changes based on the stale revision.
- A combined change request can assign temporary IDs to elements it adds, and the response can return a mapping from those IDs to the assigned persistent IDs.
- The app displays a confirmation dialog before a write operation. If the user declines, the app applies no changes.
- A successful batch application is recorded as 1 Undo operation, and the current page can be reviewed as a 1920x1080 PNG.
- A successful batch update or batch deletion is also recorded as 1 Undo operation per batch.
- Before making changes, the app rejects additions to or replacements of locked pages, operations that would exceed the page limit, and elements that are outside the canvas or invalid.

## 16. UC-007 Save the Current Page as an Image

### 16.1 Actors

| Actor | Description |
| --- | --- |
| Teacher / Coordinator | Saves the drawing content on the current page as an image file |

### 16.2 Preconditions

- The whiteboard screen is displayed.
- The page currently displayed is the page to be saved.
- The operation is available even when the page is locked.

### 16.3 Basic Flow

1. The Teacher / Coordinator chooses “Save Image...” from the “File” menu.
2. The app commits any text currently being edited.
3. The app uses the bounding box of all selected drawing elements as the crop area. If no drawing elements are selected, it uses the bounding box of all drawing elements on the current page.
4. The app displays the image save settings dialog.
5. The Teacher / Coordinator chooses PNG or SVG and a transparent or white background. The default background is transparent.
6. The Teacher / Coordinator chooses “Save...”.
7. The app opens the standard file dialog with the selected image format as the initial filter.
8. The Teacher / Coordinator specifies the destination and file name.
9. The app saves the image in the specified format regardless of the zoom level or scroll position.

### 16.4 Output Rules

- PNG and SVG use the same crop area.
- If drawing elements are selected, export only the selected elements.
- Calculate the necessary padding from the drawing bounds and add it to the crop area to avoid clipping strokes, arrowheads, rotated shapes, or other parts of the drawing.
- For PNG output, 1 canvas coordinate unit equals 1px.
- For SVG output, export regular drawing elements as vectors. Embed only imported images as `<image>` elements using Base64 data URIs.
- Give each drawing element in the SVG a clear, unique ID.
- Use a transparent background by default and offer the same white background used in the canvas display as an option.
- Exclude selection outlines, resize handles, rotation handles, and rubber-band outlines from the output.
- Export only committed drawing elements and omit in-progress shape previews.
- Determine the file format from the save dialog filter or the file name extension.
- If the file name has no extension, automatically append `.png` or `.svg` according to the selected format.
- If the save dialog filter and the file name extension differ, use the entered extension.
- Use the standard file dialog's overwrite confirmation for existing files.
- Saving an image leaves the document, selection state, and Undo/Redo history unchanged.

### 16.5 Alternative Flow

- Image saving is unavailable when the current page has no drawing elements.
- If the user cancels the image save settings dialog or the standard file dialog, the app saves no image.
- If the app fails to save the image, it retains the settings, displays an error, and lets the user choose “Retry” or “Cancel”.

## Import and Export Drawing Data

- The user chooses `Export Drawing Data...` from the File menu, selects either all pages or the current page, and
  exports a `.whiteboard` file using the standard save dialog. The export includes all elements on the chosen pages regardless of selection.
- When the user selects a `.whiteboard` file or a legacy autosave `.json` file through `Import Drawing Data...`,
  the app inserts the file's pages in order immediately after the current page, preserving the existing pages.
- Validate the page count, elements, embedded images, and connections for the entire import. If validation fails, preserve the existing document and history and display the reason.
- On success, report how many pages were added and keep the current page displayed. The import supports 1 Undo/Redo operation.
- If importing would bring the total above 20 pages, reject the entire import without truncating it. Disable import when the current page is locked or the document already contains 20 pages.
- Export is available even when the page is locked or empty. Canceling creates no file and leaves the existing document unchanged.
- Commit any uncommitted text after successful file selection and input validation, and before applying the import or writing the export.
  Exclude in-progress shape previews.

## 17. Out of Scope

- Simultaneous editing by multiple users.
- Cloud sync.
- Account management.
- Seminar streaming.
- Chat.
- Recording.
- Participant management.
- Template management.
- In-app AI inference, chat, and prompt entry UI.
- Implementation of shared state.
- Participant cursors.

## 18. Open Issues

- None
