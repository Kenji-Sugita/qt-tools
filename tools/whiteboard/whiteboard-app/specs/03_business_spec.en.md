# Whiteboard App Business-Layer Specification

## 1. Overview

This document defines the business-layer specification for a whiteboard app designed for online seminars.

## 2. App Type

- Type: Editor app
- Details: The primary purpose is to let users draw on the whiteboard and edit and review its contents during seminars.

## 3. Terminology

| Term | Meaning |
| --- | --- |
| Whiteboard | Drawable area 1920px wide and 1080px high |
| Page | Drawing content on a single whiteboard page |
| Drawing element | Freehand curve, straight line, rectangle, ellipse, polyline, Bézier curve, arc, circle, text, or image |
| Settings | Zoom percentage, selected tool, selected color, stroke width, stroke style, font settings, and window size |
| Tool | Input mode such as pen, eraser, shape, or text |
| Selection state | Temporary state that identifies the drawing elements currently selected on the page |
| Rubber band | Rectangular area displayed while dragging to select multiple elements |
| Copied elements | Drawing elements recorded by the Copy operation |
| Connector | A straight line whose start or end point attaches to a drawing element by its persistent ID and adjusts when that element changes |
| Undo/Redo history | History used to undo and redo edits |

## 4. Operations

| Operation ID | Operation | Description |
| --- | --- | --- |
| BL-001 | Tool Selection | Update the current input tool |
| BL-002 | Drawing Update | Update the drawing content according to the selected tool |
| BL-003 | Selection and Editing | Select drawing elements and move, resize, or delete them, change arc angles or arrowheads, reset styles, edit text, or change the color and font of selected text |
| BL-003a | Rubber Band Selection | Select multiple drawing elements within a rectangular area |
| BL-003b | Copy and Paste | Copy selected drawing elements and duplicate them on the current page |
| BL-004 | Undo/Redo | Revert or restore drawing content based on the edit history |
| BL-005 | Page Management | Add and delete pages, navigate to the previous or next page, and update page numbers |
| BL-006 | Zoom Adjustment | Clamp the zoom percentage to the allowed range and update it |
| BL-007 | Save and Load | Save and load settings, pages, and drawing content |
| BL-009 | Image Export | Save the area enclosing the drawing elements on the current page as a PNG or SVG |
| BL-010 | Image Import | Add a PNG, JPEG, BMP, or SVG file or an image from the OS clipboard to the current page as an image element |

## 5. Data Model

### 5.1 BoardDocument

| Attribute | Type | Required | Description |
| --- | --- | --- | --- |
| pages | Page[] | Required | 1 to 20 pages |
| currentPageIndex | integer | Required | Index of the current page |
| nextElementId | integer | Required | Value used to assign the ID of the next drawing element created |
| revision | integer | Required | Revision number that increases monotonically with each document change. Minimum value is 0 |
| settings | BoardSettings | Required | Settings to save |

### 5.2 Page

| Attribute | Type | Required | Description |
| --- | --- | --- | --- |
| elements | DrawingElement[] | Required | Drawing elements on the page |

Drawing elements later in the `elements` array are rendered in front of earlier elements.

### 5.3 DrawingElement

| Attribute | Type | Required | Description |
| --- | --- | --- | --- |
| id | string | Required | Drawing element ID unique within the document |
| type | enum | Required | freehand, line, rectangle, ellipse, polyline, bezier, arc, circle, text, image |
| geometry | object | Required | Coordinate data specific to the element type |
| color | color | Required | Drawing color |
| strokeWidth | number | Required | Stroke width. A value of 0 disables the outline |
| strokeStyle | enum | Required | Stroke style, either solid or dotted |
| fillColor | color | Optional | Fill color. A value of transparent or an alpha of 0 disables the fill |
| font | font | Conditional | Font settings for a text element |
| text | string | Conditional | Text string for a text element |
| imageData | string | Conditional | Base64-encoded PNG data for an image element |
| imageMimeType | string | Conditional | MIME type for an image element, typically image/png |
| closed | boolean | Optional | For a polyline, whether to connect the first and last vertices |
| startArrowHead | enum | Optional | Arrowhead shape at the start point of a straight line, open polyline, Bézier curve, or arc |
| endArrowHead | enum | Optional | Arrowhead shape at the end point of a straight line, open polyline, Bézier curve, or arc |
| startConnectionElementId | string | Optional | ID of the drawing element to which the start point of a straight line is connected |
| endConnectionElementId | string | Optional | ID of the drawing element to which the end point of a straight line is connected |
| arcStartAngle | integer | Conditional | Start angle of the arc |
| arcSpanAngle | integer | Conditional | Angular span of the arc |

### 5.4 SelectionState

| Attribute | Type | Required | Description |
| --- | --- | --- | --- |
| selectedElementIndex | integer | Optional | Index of the selected drawing element on the current page. A value of -1 indicates an empty selection |
| selectedElementIndexes | integer[] | Optional | List of drawing element indexes when multiple elements are selected |

Selection state is temporary UI state and is excluded from saved data.

### 5.5 BoardSettings

| Attribute | Type | Required | Description |
| --- | --- | --- | --- |
| zoomPercent | number | Required | Zoom percentage |
| selectedTool | enum | Required | Selected tool |
| selectedColor | color | Required | Selected color |
| strokeWidth | number | Required | Selected stroke width. A value of 0 disables the outline |
| strokeStyle | enum | Required | Selected stroke style, either solid or dotted |
| fillColor | color | Required | Selected fill color. A value of transparent disables the fill |
| font | font | Required | Font settings |
| startArrowHead | enum | Required | Arrowhead shape at the start point of new line or curve elements |
| endArrowHead | enum | Required | Arrowhead shape at the end point of new line or curve elements |
| windowWidth | integer | Required | Window width to save |
| windowHeight | integer | Required | Window height to save |

The default style uses drawing color `#344054`, a transparent fill, stroke width `3`, stroke style `solid`, start arrowhead `none`, end arrowhead `none`, and font `Sans Serif 18pt`.

### 5.6 Initial Values

| Item | Initial Value | Description |
| --- | --- | --- |
| pages | 1 blank page | Initial page when there is no saved content |
| currentPageIndex | 0 | First page |
| zoomPercent | 100 | Initial zoom percentage |
| windowSize | 1700 x 900 | Initial window size when there is no saved window size |
| selectedTool | pen | Initial tool |
| strokeStyle | solid | Initial stroke style |
| fillColor | transparent | Initial fill color |
| selectedElementIndex | -1 | The selection is initially empty |
| pageLimit | 20 | Maximum number of pages |
| canvasSize | 1920 x 1080 | Drawable area |

## 6. BL-001 Tool Selection

### 6.1 Purpose

Update the current input tool.

### 6.2 Input

| Item | Type | Required | Description |
| --- | --- | --- | --- |
| tool | enum | Required | Tool to select |

### 6.3 Output

On success:

- The selected tool is updated.

On failure:

- None.

### 6.4 Validation Rules

| ID | Rule | Error |
| --- | --- | --- |
| VR-001 | tool must be a supported tool | ValidationError |

### 6.5 Normalization Rules

- None.

### 6.6 Processing Rules

- Set the specified tool as the selected tool.

### 6.7 State Transition Rules

| Current State | Condition | Next State | Result |
| --- | --- | --- | --- |
| Any | Tool selected | Selected tool updated | The selected tool handles subsequent input |

### 6.8 Error Types

| Error Type | Meaning | UI Behavior |
| --- | --- | --- |
| ValidationError | Invalid input value | Reject the invalid input |

### 6.9 Representative Examples and Expected Results

| Example | Input or State | Expected Result |
| --- | --- | --- |
| Select the pen | tool=pen | The selected tool is set to pen |

### 6.10 Test Cases

- Verify that supported tools can be selected.

## 7. BL-002 Drawing Update

### 7.1 Purpose

Update the drawing content on the page according to the selected tool.

### 7.2 Input

| Item | Type | Required | Description |
| --- | --- | --- | --- |
| tool | enum | Required | Current input tool |
| input | object | Required | Coordinate sequences, shape coordinates, text, and other input |
| settings | BoardSettings | Required | Color, stroke width, stroke style, and font settings |

### 7.3 Output

On success:

- Drawing elements on the page are added, updated, or deleted.
- The edit is recorded in the Undo/Redo history.

On failure:

- Reject drawing input if no input device is available.
- End the current drawing operation if drawing input is interrupted.

### 7.4 Validation Rules

| ID | Rule | Error |
| --- | --- | --- |
| VR-001 | Handle drawing coordinates within the canvas bounds | ValidationError |
| VR-002 | The shape type must be a straight line, rectangle, or circle | ValidationError |
| VR-003 | A text element must contain a string | ValidationError |

### 7.5 Normalization Rules

- Use the entire canvas as the drawable area.
- Set the canvas size to 1920px wide and 1080px high.

### 7.6 Processing Rules

- The pen tool draws the drag path as a freehand curve.
- The eraser tool deletes drawing elements that overlap the drag position.
- The shape tool handles straight lines, rectangles, and circles.
- The polyline tool handles a sequence of line segments connecting multiple points.
- A polyline has an open/closed state. When closed, add a segment from the last vertex to the first.
- An open polyline can be extended by adding vertices at either end.
- A Bézier curve has a sequence of 2 or more points through which it passes. Draw a smooth curve through those points.
- Keep the major and minor diameters equal for arcs and circles.
- An arc has a start angle and an angular span.
- Straight lines, open polylines, Bézier curves, and arcs can have arrowheads at their start and end points.
- The arrowhead options are none, triangle, open arrow, and diamond.
- If the start or end point of a straight line lies over a rectangle, rounded rectangle, ellipse, circle, text element, or image, that point can be connected to the target drawing element by its persistent ID.
- Normalize the coordinates of a connected line endpoint to the boundary of the target drawing element. Use rectangular boundaries for rectangles, rounded rectangles, text elements, and images, and elliptical boundaries for ellipses and circles.
- The text tool places the committed text at the clicked position.
- Selection hit testing for straight lines, polylines, Bézier curves, and arcs considers the distance to the line or curve as well as its endpoints.
- Clear the selection when a drawing element is added or deleted.

### 7.7 State Transition Rules

| Current State | Condition | Next State | Result |
| --- | --- | --- | --- |
| Page displayed | Drawing input | Drawing updated | Drawing elements on the page are updated |
| Page displayed | Eraser input | Drawing updated | Overlapping drawing elements are deleted |

### 7.8 Error Types

| Error Type | Meaning | UI Behavior |
| --- | --- | --- |
| ValidationError | Invalid input value | Reject the input |

### 7.9 Representative Examples and Expected Results

| Example | Input or State | Expected Result |
| --- | --- | --- |
| Pen drawing | Pen tool, sequence of drag coordinates | A freehand stroke is added |
| Eraser | Eraser tool, coordinates that overlap a drawing element | The overlapping drawing element is deleted |
| Shape placement | Shape tool, rectangle | A rectangle is added |
| Polyline placement | Polyline tool, multiple points | A polyline is added |
| Closed polyline | Polyline, closed=true | The start and end points are connected for rendering and selection hit testing |
| Polyline extension | Open polyline, Ctrl+clicked endpoint, sequence of new vertices | Vertices are appended at the specified endpoint of the existing polyline |
| Closing a polyline during extension | Polyline being extended, opposite endpoint of the existing polyline | The polyline is finalized as a closed polyline that includes the added segments. The opposite endpoint is reused to avoid a duplicate vertex |
| Opening a polyline | Closed polyline, closed=false, vertex at which to open it | The closing segment is removed, and the polyline is treated as open. If a vertex is specified, the polyline opens between that vertex and the preceding vertex |
| Bézier curve placement | Bézier curve tool, sequence of at least 2 points the curve passes through | A smooth Bézier curve is added |
| Bézier curve extension | Bézier curve, Ctrl+clicked endpoint, sequence of new points for the curve to pass through | The new points are appended at the specified endpoint of the existing Bézier curve |
| Circular arc placement | Circular arc tool, bounding rectangle | A circular arc with equal major and minor diameters is added |
| Circle placement | Circle tool, bounding rectangle | A circle with equal major and minor diameters is added |
| Line with an arrowhead | Line-based element, arrowhead shape | The specified arrowhead shape is applied to the start or end point |
| Straight line with a connector | Straight line, endpoint on the target shape | The target shape's ID is stored on the line, and the endpoint is placed on the target shape's boundary |
| Text placement | Text tool, string | A text element is added |

### 7.10 Test Coverage

- Verify that each tool updates the drawing as expected.
- Verify that edits are recorded in the Undo/Redo history.

## 8. BL-003 Selecting and Editing Elements

### 8.1 Purpose

Select drawing elements on the current page and move, resize, rotate, or delete them. For selected text, change its content, color, or font.

### 8.2 Inputs

| Field | Type | Required | Description |
| --- | --- | --- | --- |
| point | point | Conditional | Location of the selection or operation |
| delta | point | Conditional | Displacement |
| rect | rect | Conditional | Bounding rectangle after resizing |
| rotationDegrees | number | Conditional | Rotation angle of the drawing element. Defaults to 0 degrees if unset |
| vertexIndex | integer | Conditional | Index of the polyline vertex to modify |
| point | point | Conditional | New coordinates of the polyline vertex |
| text | string | Conditional | New text for the text object |
| color | color | Conditional | New color for the selected text object |
| font | font | Conditional | New font for the selected text object |

### 8.3 Outputs

On success:

- The selection is updated.
- Moving, resizing, or rotating a drawing element updates its coordinates or rotation angle.
- Editing a polyline vertex updates only that vertex.
- Editing text updates the drawing element's string.
- Changing the color or font of selected text updates the drawing element's display attributes.
- Moves, resizes, rotations, text edits, and changes to the color or font of selected text are recorded in the Undo/Redo history.

On failure:

- If there is no target, clear the selection or ignore the operation.

### 8.4 Processing Rules

- Select the drawing element that overlaps the click location.
- If multiple drawing elements overlap at that location, select the frontmost one.
- The user can select multiple drawing elements within the rubber-band rectangle.
- Dragging inside a selected drawing element moves that element.
- Pressing an arrow key while a drawing element is selected moves that element by 1px.
- Dragging inside any of several selected drawing elements moves all selected elements together.
- Recalculate the endpoints of connected straight lines when a target drawing element is moved, resized, rotated, or scaled, or when its text size or corner rounding changes.
- Dragging a corner handle of a selected drawing element resizes it.
- Dragging a rotation handle of a selected drawing element rotates it. For a multiselection or group, use the center of the selection bounds and each element's initial state at the start of the drag as fixed inputs for recalculating the rotation.
- Calculate resizing for a rotated rectangular drawing element in the element's own local coordinates.
- For a selected polyline, dragging a vertex handle at an endpoint or bend moves only that vertex.
- The user can close a selected open polyline.
- The user can reshape a selected Bézier curve by dragging a point the curve passes through.
- The user can change the start or end angle of a selected circular arc by dragging a corner handle.
- For a selected rectangle, ellipse, or circle, dragging an edge handle resizes the element perpendicular to that edge.
- The user can change the arrowhead shapes at the start and end points of a selected straight line, open polyline, Bézier curve, or circular arc.
- Pressing Delete or Backspace while a drawing element is selected deletes that element.
- Pressing Delete or Backspace while multiple drawing elements are selected deletes all selected elements together.
- Running Copy while drawing elements are selected marks those elements for copying.
- Running Paste when there are elements marked for copying duplicates those elements on the current page and selects the duplicates.
- Assign each drawing element duplicated through Copy or Paste a new persistent ID distinct from the original element's ID.
- When a connected straight line and its target shape are pasted together, update the target ID to the duplicate shape's ID. If the pasted elements omit the target shape, remove the connection.
- Deleting a target drawing element removes only the connection to that element and leaves the straight line in place.
- If the user manually drags an endpoint of a connected straight line and releases it outside any shape, disconnect that endpoint. If the user releases it on a shape, reconnect it to that shape.
- Resizing a connected straight line disconnects the endpoint used to resize it.
- The user can edit the string of a selected text element.
- The user can change the color and font of a selected text element.
- Text can contain multiple lines.
- Clear the selection when drawing, erasing, navigating between pages, using Undo/Redo, saving, or loading.
- Exclude the selection state from saved data.

### 8.5 Representative Examples and Expected Results

| Example | Input or State | Expected Result |
| --- | --- | --- |
| Selection | Click a drawing element | The target element is selected |
| Rubber-band selection | Drag from a blank area to define a rectangle | Multiple drawing elements within the rectangle are selected |
| Move | Drag a selected drawing element | The target element moves |
| Move with the keyboard | Press an arrow key while a drawing element is selected | The target element moves by 1px |
| Move multiple elements | Drag with multiple drawing elements selected | The selected drawing elements move together |
| Resize | Drag a corner handle | The target element is resized |
| Move a polyline vertex | Drag a polyline vertex handle | Only the target vertex moves |
| Delete a selected element | Select a drawing element and press Delete or Backspace | The target element is deleted |
| Delete multiple selected elements | Select multiple elements and press Delete or Backspace | All selected drawing elements are deleted together |
| Copy and paste | Copy and paste the selected drawing elements | The duplicates are added to the current page and selected |
| Connection follows the target shape | Move, resize, rotate, or scale the target shape | The connected straight line's endpoint moves to the target shape's boundary |
| Reconnect a line | Drag an endpoint of a connected or disconnected straight line onto a shape and release it | The dragged endpoint connects to that shape |
| Edit text | Select a text element and edit its string | The target element's string is updated |
| Change text color | Select a text element and change its color | The target element's color is updated |
| Change the text font | Select a text element and change its font | The target element's font is updated |

### 8.6 Test Coverage

- Verify that drawing elements can be selected.
- Verify that rubber-band selection can select multiple drawing elements.
- Verify that a selected drawing element can be moved.
- Verify that the arrow keys move a selected drawing element in 1px increments.
- Verify that multiple selected drawing elements can be moved together.
- Verify that a selected drawing element can be resized.
- Verify that selected drawing elements and groups can be rotated and that the rotation is reflected in Undo/Redo and preserved when saving and restoring.
- Verify that the endpoints and bends of a selected polyline can be moved.
- Verify that a selected drawing element can be deleted.
- Verify that multiple selected drawing elements can be deleted together.
- Verify that selected drawing elements can be copied and pasted.
- Verify that a connected straight line follows its target shape when the shape is moved, resized, rotated, or scaled.
- Verify that releasing a straight line's endpoint on a shape reconnects the endpoint to that shape.
- Verify that copying and pasting a connected straight line and its target shape together updates the target ID to the duplicate shape's ID.
- Verify that a text object's string can be edited.
- Verify that a text object's color and font can be changed.
- Verify that text can contain multiple lines.
- Verify that moves, resizes, text edits, and color and font changes to selected text are recorded in the Undo/Redo history.

## 9. BL-004 Undo/Redo

### 9.1 Purpose

Use the edit history to undo or restore changes to the drawing.

### 9.2 Inputs

| Field | Type | Required | Description |
| --- | --- | --- | --- |
| action | enum | Yes | undo or redo |

### 9.3 Outputs

On success:

- The drawing is updated according to the edit history.

On failure:

- If the history is empty, ignore the operation.

### 9.4 Validation Rules

| ID | Rule | Error |
| --- | --- | --- |
| VR-001 | action must be undo or redo | ValidationError |

### 9.5 Normalization Rules

- None.

### 9.6 Processing Rules

- Undo reverses the most recent edit.
- Redo reapplies the edit that was undone.
- If the corresponding Undo/Redo history is empty, ignore the operation.
- Clear the selection after Undo/Redo.

### 9.7 State Transition Rules

| Current State | Condition | Next State | Result |
| --- | --- | --- | --- |
| Undo history available | Undo | Drawing updated | The most recent edit is undone |
| Redo history available | Redo | Drawing updated | The edit that was undone is reapplied |
| No history | Undo/Redo | No change | The operation is ignored |

### 9.8 Error Types

| Error Type | Meaning | UI Handling |
| --- | --- | --- |
| ValidationError | Invalid input | Reject the input |

### 9.9 Representative Examples and Expected Results

| Example | Input or State | Expected Result |
| --- | --- | --- |
| Undo | Run Undo after drawing | The most recent edit is undone |
| Redo | Run Redo after Undo | The edit that was undone is reapplied |
| Empty history | Run Undo with no history | The operation is ignored |

### 9.10 Test Coverage

- Verify that Undo and Redo behave as expected with both populated and empty histories.

## 10. BL-005 Page Management

### 10.1 Purpose

Add and delete pages, navigate to the previous or next page, and update page numbers.

### 10.2 Inputs

| Field | Type | Required | Description |
| --- | --- | --- | --- |
| action | enum | Yes | prev, next, add, delete |
| confirmed | boolean | Conditional | Whether page deletion was confirmed |

### 10.3 Outputs

On success:

- The page state and current page are updated.

On failure:

- Once the page count reaches 20, prevent further additions.
- If page deletion is unconfirmed, keep the page.
- If only 1 page remains, keep it.

### 10.4 Validation Rules

| ID | Rule | Error |
| --- | --- | --- |
| VR-001 | The page count must be between 1 and 20, inclusive | ValidationError |
| VR-002 | The current page must be within the range of existing pages | ValidationError |

### 10.5 Normalization Rules

- The maximum page count is 20.
- The minimum page count is 1.

### 10.6 Processing Rules

- The previous-page operation makes the preceding page current.
- The next-page operation makes the following page current.
- If there are fewer than 20 pages, insert a new blank page immediately after the current page and make the new page current.
- When the page count reaches the maximum of 20, disable the button for adding pages to prevent further additions.
- Request confirmation before deleting a page and delete the target page once confirmed.
- If only 1 page remains, disable the button for deleting pages and keep the last page.

### 10.7 State Transition Rules

| Current State | Condition | Next State | Result |
| --- | --- | --- | --- |
| Fewer than 20 pages | Add page | Page added | Insert a blank page immediately after the current page, make the new page current, and update the page numbers |
| 20 pages | Add page | No change | Disable the button for adding pages |
| 1 page | Delete page | No change | Disable the button for deleting pages |
| 2 or more pages | Page deletion confirmed | Page deleted | Delete the target page and update the page numbers |

### 10.8 Error Types

| Error Type | Meaning | UI Handling |
| --- | --- | --- |
| ValidationError | Invalid page state | Reject the operation |

### 10.9 Representative Examples and Expected Results

| Example | Input or State | Expected Result |
| --- | --- | --- |
| Add a page | Add a page when there are 19 pages | The page count reaches 20, and the page numbers are updated |
| Maximum page count | 20 pages | The button for adding pages is disabled, preventing additions |
| Delete a page | Confirm deletion when there are 2 or more pages | The target page is deleted |
| Minimum page count | 1 page | The button for deleting pages is disabled, preserving the remaining page |

### 10.10 Test Coverage

- Behavior at the maximum page count when adding pages.
- Confirmation behavior when deleting pages.
- Behavior at the minimum page count when deleting pages.
- Page number updates.

## 11. BL-006 Change Zoom

### 11.1 Purpose

Clamp the zoom level to the allowed range and apply it.

### 11.2 Input

| Field | Type | Required | Description |
| --- | --- | --- | --- |
| zoomPercent | number | Required | Requested zoom level |

### 11.3 Output

On success:

- The zoom level clamped to the range from 10% to 400%.

On failure:

- None.

### 11.4 Validation Rules

| ID | Rule | Error |
| --- | --- | --- |
| VR-001 | zoomPercent must be numeric | ValidationError |

### 11.5 Normalization Rules

- Set values below 10% to 10%.
- Set values above 400% to 400%.
- Use the zoom level as the value that determines the canvas display size.
- In the UI zoom field, invoke this operation only when the user commits the value.

### 11.6 Processing Rules

- Set the initial value to 100%.
- Always clamp the zoom level to the range from 10% to 400% when updating it.

### 11.7 State Transition Rules

| Current State | Condition | Next State | Result |
| --- | --- | --- | --- |
| Any | Zoom change | Zoom updated | The clamped zoom level is applied |

### 11.8 Error Types

| Error Type | Meaning | UI Handling |
| --- | --- | --- |
| ValidationError | Invalid input value | Reject the input |

### 11.9 Representative Examples and Expected Results

| Example | Input or State | Expected Result |
| --- | --- | --- |
| Initial value | Startup | 100% |
| Below minimum | 5% | 10% |
| Above maximum | 500% | 400% |

### 11.10 Test Coverage

- Zoom levels at the lower bound, at the upper bound, and within the range.

## 12. BL-007 Save and Load

### 12.1 Purpose

Save the settings, window size, pages, and drawing content, and load them at startup.

### 12.2 Input

| Field | Type | Required | Description |
| --- | --- | --- | --- |
| document | BoardDocument | Required | Document to save |

### 12.3 Output

On success:

- Saving stores the settings, window size, pages, and drawing content.
- Loading restores the saved content.

On failure:

- Save and load failures are outside the scope of this operation.

### 12.4 Validation Rules

| ID | Rule | Error |
| --- | --- | --- |
| VR-001 | The page count must be between 1 and 20, inclusive | ValidationError |
| VR-002 | The settings must include the zoom level, selected tool, selected color, line width, line style, font settings, and window size | ValidationError |

### 12.5 Normalization Rules

- Clamp the zoom level to the range from 10% to 400% before saving or after loading.
- If a loaded drawing element has a missing or duplicate ID, assign it a persistent ID that is unique within the document.

### 12.6 Processing Rules

- Save the settings, window size, pages, and drawing content when the app exits.
- Load the saved settings, window size, pages, and drawing content when the app starts.
- When filling in persistent IDs in existing save files, preserve each drawing element’s coordinates, shape, color, text, image data, and stacking order.
- When drawing elements are created, pasted, or added by applying an MCP diagram, assign them new IDs using the next element ID in the sequence.
- Start in the initial state if there is no saved content.
- If there is no saved window size, start at the default size that displays all toolbar buttons and controls.
- Check the system locale at startup. Display the Japanese UI for a Japanese locale and the English UI for all other locales.
- The callout labels for floating actions provide visual assistance and do not interfere with selecting or editing objects on the canvas.

### 12.7 State Transition Rules

| Current State | Condition | Next State | Result |
| --- | --- | --- | --- |
| Starting | Saved content exists | Restored | Display the saved content |
| Starting | No saved content | Initial state | Start with 1 blank page |
| Exiting | Save | Saved | Save the settings, window size, pages, and drawing content |

### 12.8 Error Types

| Error Type | Meaning | UI Handling |
| --- | --- | --- |
| ValidationError | The document to save is invalid | Reject the input |

### 12.9 Representative Examples and Expected Results

| Example | Input or State | Expected Result |
| --- | --- | --- |
| Save and load | Change the drawing content and settings, then exit and restart the app | The app loads the saved settings, pages, and drawing content |
| Restore window size | Resize the window, then exit and restart the app | The app restores the window size from the previous session |
| No saved content | First startup | The app starts with 1 blank page |

### 12.10 Test Coverage

- The settings include font settings.
- The settings include the line style.
- The settings include the window size.
- The app saves and loads pages and drawing content.
- Drawing element IDs are unique after creating or pasting elements, applying MCP diagrams, and loading older save files.
- The initial state when there is no saved content.

## 13. Optional Processing Patterns by Type

| Pattern | Used | Processing |
| --- | --- | --- |
| Add and delete data | Yes | Add and delete pages and drawing elements |
| Save and load | Yes | Save and load settings, pages, and drawing content |
| Search, filter, and sort | No | No searching, filtering, or sorting |
| Aggregate, compare, and validate | No | No aggregation, display of differences, or validity assessment |
| Generate managed items | Yes | Generate new pages and drawing elements |
| Track completion and similar statuses | No | No tracking of complete, incomplete, or similar statuses |

## 14. Common Error Types

| Error Type | Meaning | UI Handling |
| --- | --- | --- |
| ValidationError | Invalid input value or state | Reject the input or operation |

## 15. BL-008 Apply MCP Diagrams

- During normal startup, restrict HTTP connections to loopback and localhost Origins. For requests after `initialize`,
  require the session ID and negotiated protocol version to match.
- The input consists of an application mode and 1 to 500 drawing elements.
- The supported modes are creating a new page, appending to the current page, and replacing the current page.
- The supported elements are straight lines, polylines, Bézier curves, rectangles, rounded rectangles, ellipses, circles, arcs, and text.
- Accept the input elements’ `id` values as temporary references and replace them with new persistent IDs when applying the diagram.
- Straight line elements can identify connection targets using `startConnectionElementId` and `endConnectionElementId`. When creating a new page or replacing the current page, targets can be temporary IDs from the same input. When appending to the current page, targets can be temporary IDs from the same input or persistent IDs already on that page.
- Validate coordinates, rectangles, point sequences, colors, lines, fonts, arrows, closed curves, and rotation angles. Apply the entire batch only if all elements
  fit within the 1920x1080 canvas.
- Do not apply partial batches. Each successfully applied batch creates 1 Undo snapshot of the entire document.
- When appending, preserve the input’s grouping relationships and remap group IDs to avoid collisions with existing group IDs.
- Remap connection target IDs to the persistent IDs in effect after applying the diagram. Disconnect the endpoint if its target does not exist.
- Insert a new page immediately after the current page. Reject append and replace operations if the current page is locked.
- After MCP changes, update the display and invoke the existing save routine. Do not add MCP-specific fields to the save format.
- Retrieving state and rendering PNGs leave the model unchanged. Reject Undo if there is no history.

## 15A. BL-008A List, Update, and Delete MCP Elements

- `whiteboard/elements/list` returns the elements and their persistent IDs from the current page or an existing page specified by `pageIndex`. It leaves the displayed page unchanged.
- For image elements, the list returns the MIME type and whether image data is present, omitting the embedded image data itself.
- `whiteboard/elements/update` updates 1 to 500 elements on the current page in a batch using their persistent IDs.
- `whiteboard/elements/delete` deletes 1 to 500 elements on the current page in a batch using their persistent IDs.
- State retrieval and element listing return the document-wide `revision`. Updates and deletions require `expectedRevision` and
  reject requests whose value differs from the current revision without making any changes.
- `whiteboard/elements/apply` accepts 1 to 500 total add, update, and delete operations. It validates
  the entire request before applying the batch as 1 Undo unit. It rejects the request if `expectedRevision` differs from the current revision.
- Each element added in a combined change has a `clientId` that is unique within the request. The response returns the mapping
  from each `clientId` to its assigned persistent ID. Updates and deletions refer to persistent IDs on the current page.
- Updates cannot change `id` or `type`. For image elements, updates can change only the rectangle, rotation angle, and group ID.
- Reject the entire request if it contains any nonexistent ID, duplicate ID, invalid attribute, out-of-canvas result, or unsupported connection target.
- Reject updates and deletions while the page is locked. Each successful call counts as 1 Undo unit.
- Recalculate connector endpoints after updating a target shape. If a target is deleted, keep the connector and remove only the invalidated connection.
- Obtain user approval before performing updates or deletions. After success, update the display and run the standard save routine.

## 16. BL-009 Save as Image

### 16.1 Input

- The currently displayed page.
- The current selection.
- The output format, either PNG or SVG.
- The background, either transparent or white. The default is transparent.
- The destination file path.

### 16.2 Processing Rules

- Export only the currently displayed page.
- If no drawing elements are selected, use the bounding box enclosing all drawing elements on the current page as the crop area.
- If drawing elements are selected, use the bounding box enclosing all selected drawing elements as the crop area.
- If drawing elements are selected, export only the selected elements.
- The operation is unavailable if the current page has no drawing elements.
- Calculate the necessary padding from the drawing bounds and add it to the crop area to prevent clipping of strokes, arrowheads, rotated shapes, and similar details.
- Use the same crop area for PNG and SVG.
- The zoom level and scroll position do not affect the output.
- Export PNG at 1px per 1 canvas coordinate unit.
- Export standard drawing elements in SVG as vectors and embed only imported images as `<image>` elements with Base64 data URIs.
- Give each drawing element in the SVG the same persistent ID it has in the saved JSON.
- Use a transparent background by default. If white is selected, use the same white as the canvas display.
- Exclude selection outlines, resize handles, rotation handles, and rubber-band outlines from the output.
- Commit any text edits before exporting and exclude previews of shapes still being created.
- Allow export while the page is locked.
- Determine the file format from the save dialog filter or the filename extension.
- If the filename has no extension, automatically append `.png` or `.svg` according to the selected format.
- If the save dialog filter and filename extension differ, use the format specified by the entered extension.
- Follow the standard file dialog’s behavior for confirming whether to overwrite an existing file.

### 16.3 State Transition Rules

- Saving an image leaves the document, selection, and Undo/Redo history unchanged.

### 16.4 Error Handling

- If the current page has no drawing elements, disable the save-as-image action in the UI so it cannot generate a request.
- If saving the image fails, return an error and preserve the state so the operation can be retried with the same inputs.
- If the user cancels the image export settings dialog or the standard file dialog, the UI does not invoke the save-as-image operation.

### 16.5 Test Coverage

- Only the current page is exported.
- The crop area follows the applicable rules when nothing is selected and when multiple elements are selected.
- When drawing elements are selected, only the selected elements are exported.
- The save-as-image action is disabled on a blank page.
- The crop area does not clip strokes, arrowheads, rotated shapes, or similar details.
- Changing the zoom level or scroll position leaves the output area and content unchanged.
- PNG output uses 1px per 1 canvas coordinate unit.
- In SVG output, standard drawing elements are vectors, imported images are embedded as `<image>` elements, and each drawing element has the same persistent ID it has in the saved JSON.
- PNG and SVG use the same crop area.
- The background is transparent by default, and white is also available.
- The output excludes editing aids and previews of shapes still being created.
- Export is available while the page is locked.
- The extension for the selected format is automatically appended to filenames that lack an extension.
- If the filter and extension differ, the output uses the format specified by the entered extension.
- A save failure returns an error and allows a retry.
- The document, selection, and Undo/Redo history remain unchanged after saving an image.

## 17. BL-010 Import Images

### 17.1 Input

- An image file path or an image from the OS clipboard.
- The currently displayed page.
- For drag and drop, the drop position on the canvas.

### 17.2 Processing Rules

- Support PNG, JPEG, BMP, and SVG.
- Load PNG, JPEG, and BMP files as images. Convert SVG files to PNG images without breaking them into vector elements.
- Convert images from the OS clipboard to PNG.
- Store image elements internally as Base64-encoded PNG data and set `imageMimeType` to `image/png`.
- When importing through file selection or paste, center the image element in the visible area. When importing by drag and drop, use the drop location as the placement reference.
- If an image does not fit on the canvas, scale it down while preserving its aspect ratio. Do not scale up small images.
- Allow image elements to be selected, moved, resized, rotated, copied, pasted, grouped, and deleted.
- Line width, line style, fill, arrows, font, and style reset do not apply to image elements.
- Disable image import while the page is locked.

### 17.3 State Change Rules

- If image import succeeds, add the image element to the current page and record the change in the Undo/Redo history.
- If image import fails, leave the document, selection state, and Undo/Redo history unchanged.

### 17.4 Error Handling

- Return an error if the file cannot be read or decoded as an image.
- Do not invoke the image import operation if file selection is canceled in the UI.
- Take no action if the clipboard contains no image or if the dropped item is not a supported image.

### 17.5 Test Criteria

- Verify that a PNG image can be imported as an image element.
- Verify that an SVG image can be converted to PNG and imported as an image element.
- Verify that an image from the OS clipboard can be pasted as an image element.
- Verify that a supported image file can be dragged and dropped onto the canvas.
- Verify that image elements are saved as Base64 in the JSON file and restored when it is loaded.
- Verify that image elements are included in PNG and SVG exports.
- Verify that image import is disabled while the page is locked.

## Drawing Data Exchange

- Use UTF-8 JSON with the `.whiteboard` extension and the following root fields:
  `format: "WhiteboardApp.DrawingData"`, `formatVersion: 1`, and `pages`.
  Version the exchange format independently of the application. Leave the autosave format unchanged.
- Use the existing storage format for pages and drawing elements in `pages`. Exclude operation settings, the current page number, revision,
  nextElementId, selection state, and Undo/Redo history from the exchange format.
- Also accept the legacy format with a root `pages` array. Use the zoom value from the legacy settings only when a page has no zoom value of its own.
  Ignore all other operation settings from the source.
- Validate the JSON structure, recognized element types, line styles and arrows, numeric values, colors, PNG images, duplicate IDs within each page, and connection references.
  Each connection must reference a connectable shape on the same page. Allow missing IDs and assign them in the destination document.
- After validating all data, insert the imported pages immediately after the current page. Assign new IDs to all elements and remap connection targets on each page.
  Group IDs are scoped to each page, so preserve them on a per-page basis. Also preserve element order, coordinates, lock state, and view position.
- Increment the destination revision by 1 and record the entire import as 1 Undo operation. Ignore the source revision.
  Preserve the existing Undo/Redo behavior that prevents ID reuse and ensures revisions increase monotonically.
- Reject the import if it would bring the total above 20 pages, if the current page is locked, or if the data is invalid. Leave the document, selection, and history unchanged.
- Use `QSaveFile` to replace the destination file on export, and check the results of both the write and the commit.

## 18. Out of Scope

- Simultaneous editing by multiple users.
- Cloud synchronization.
- Account management.
- Seminar broadcasting.
- Chat.
- Recording.
- Participant management.
- Template management.
- In-app AI inference, chat, and a prompt input UI.
- Implementation of actual shared state.
- Participant cursors.

## 18. Open Issues

- None
