# Whiteboard App UI Specification

## 1. Overview

This document defines the UI specification for a whiteboard app for online seminars.

## 2. App Type

- Type: Editor app
- Primary purpose: Draw, edit, and review content on the whiteboard during a seminar.

## 3. Common UI

- Use a single-screen layout.
- Make a large white whiteboard canvas the main display area.
- Place a slim top bar and a toolbar at the top.
- Include a Help menu in the menu bar that can display a list of keyboard shortcuts.
- Include a File menu in the menu bar with “Import Image...” and “Save Image...”.
- Use the 24x24 SVG icons under `whiteboard-app/assets/icons/` for the toolbar and controls.
- Arrange the toolbar groups in this order: basic tools, shape tools, text controls, editing actions, style settings, view controls, and page controls.
- In the page controls group, arrange the page number, previous page, next page, add page, delete page, and page lock controls in that order,
  with the page lock button as the last item on the toolbar.
- If any items do not fit within the window width, show an overflow button at the far right of the toolbar. Each click
  toggles the overflow panel. Moving the mouse pointer outside the panel does not close it automatically.
- Keep the overflow panel open while users operate its tools or settings. Outside the panel’s visible area,
  allow clicking, selecting, and dragging on the canvas. Align the first control in the overflow row with the left edge of the main row,
  and extend the panel background to the left edge of the outer toolbar. After Qt lays out the controls, make the background padding
  between the panel edges and the left edge of the first control and right edge of the last control equal on both sides.
- Include tools on the toolbar for adding Bézier curves, arcs, and circles.
- Place the font settings button immediately to the right of the text tool button.
- Place the Copy and Paste buttons in the same editing group as Undo and Redo.
- Provide controls for selecting arrowhead shapes for the start and end of straight lines, open polylines, Bézier curves, and arcs.
- Use the PNG files and macOS icns file under `whiteboard-app/assets/appicon/` for the application icon.
- Base the application icon on the white board shown in `design/whiteboard-concept-1-minimal.png`, with a pen and a stroke in progress overlaid on the board.
- Use simple line art with a stroke color of `#344054` as the default icon style.
- Use a subtle teal accent.
- Omit status indicators such as “Sharing”.
- Omit participant-style cursor indicators.
- Keep error and confirmation messages unobtrusive so they cause minimal disruption.

## 4. Screen List

| Screen ID | Screen Name | Purpose |
| --- | --- | --- |
| UI-001 | Whiteboard Screen | Instructors and facilitators can draw and edit on the whiteboard, manage pages, and save and restore content |

## 5. UI-001 Whiteboard Screen

### 5.1 Screen Purpose

Instructors and facilitators use the whiteboard to illustrate what they are explaining during an online seminar.

### 5.2 Initial Display

- Display the screen based on the selected design, `design/whiteboard-concept-1-minimal.svg`.
- Display a white canvas.
- Display a slim top bar.
- Display the board title.
- Display the toolbar at the top.
- Display the page number.
- Set the initial zoom level to 100%.
- Load and display any saved settings, pages, and drawing content.
- If a window size was saved, restore the size from the previous session.
- If there is no saved content, display a blank page in its initial state.
- If there is no saved window size, use a default width that shows all toolbar buttons and controls.

### 5.3 Inputs

| Input | Required | Type | UI Behavior |
| --- | --- | --- | --- |
| Active tool | Required | Enumeration | Select a tool using its toolbar icon button |
| Pen input | Optional | Sequence of coordinates | Drag across the canvas to draw a stroke |
| Eraser input | Optional | Sequence of coordinates | Drag across the canvas to specify where to erase |
| Selection input | Optional | Coordinates | Click a drawing element to select it, drag it to move it, or drag a corner handle to resize it |
| Rotation input | Optional | Angle | Drag the rotation handle on the selection box. Hold Shift to snap to 15-degree increments |
| Rubber-band selection | Optional | Rectangle | With the selection tool active, drag across a blank area |
| Copy/Paste input | Optional | Action | Run Copy or Paste on the selected drawing elements |
| Shape input | Optional | Coordinates | Create a straight line, rectangle, or circle |
| Connector input | Optional | Coordinates | If either endpoint of a straight line lies on a rectangle, rounded rectangle, ellipse, circle, text object, or image, attach that endpoint to the object |
| Polyline input | Optional | Sequence of coordinates | Click to add each vertex, then double-click or press Enter to finish |
| Bézier curve input | Optional | Sequence of coordinates | Click to add each point the curve passes through, then double-click or press Enter to finish |
| Arc input | Optional | Coordinates | Drag to define the bounding rectangle of the circle from which the arc is drawn |
| Circle input | Optional | Coordinates | Drag to define the bounding rectangle of the circle |
| Arrowhead shape | Optional | Enumeration | Choose an arrowhead shape for each endpoint independently |
| Text input | Optional | Multiline string | Enter text in the in-place editor on the canvas and confirm to place it |
| Text editing input | Optional | Multiline string | With the selection tool active, double-click a text object and confirm the changes in the in-place editor on the canvas |
| Color | Optional | Color | Change the color using the color control |
| Line width | Optional | Number | Change the line width using the line width control |
| Line style | Optional | Enumeration | Use the line style control to choose a solid or dotted line |
| Style reset | Optional | Action | Use the style controls to restore the default style |
| Font settings | Optional | Font settings | Change the font settings using the font settings control |
| Zoom level | Optional | Number | Change the zoom level using the zoom control |
| Page operations | Optional | Action | Use the previous page, next page, add page, and delete page buttons |
| Image save format | Required | Enumeration | Select PNG or SVG |
| Image import source | Optional | File path or OS clipboard image | Select a PNG, JPEG, BMP, or SVG image file through the standard file dialog or use drag and drop. Paste clipboard images such as screenshots |
| Image background | Required | Enumeration | Select transparent or white. The default is transparent |
| Image save location | Required | File path | Specify the save location and filename in the standard file dialog |
| Floating actions | Optional | Action | Drag the round floating action button up or down along the right edge. Clicking it expands the action buttons upward or downward depending on its position, providing access to Select, Reset, Undo, Redo, Copy, and Paste |
| Floating action expansion and collapse | Optional | Display | The child buttons slide smoothly into and out of view as the floating actions expand and collapse |
| Floating action display order | Optional | Display | Reverse the order of the child buttons when expanding upward so the Select button always sits next to the parent FAB. If the FAB is dragged across the middle of the screen while expanded, update the expansion direction and button order |
| Floating Undo/Redo | Optional | Action | Keep the floating actions expanded after the user clicks Undo or Redo |
| Floating action labels | Optional | Display | Hovering over an expanded child button shows its action name in a dark callout to the left. The child button stays the same size |
| Window size | Optional | Width, height | Save the current window size on exit and restore it at the next launch |
| Display language | Optional | String | Display the UI in Japanese when the system locale is Japanese and in English otherwise |

### 5.4 Display Elements

| Element | Description |
| --- | --- |
| Whiteboard canvas | Drawable area 1920px wide and 1080px high |
| Board title | Displays the whiteboard title |
| Toolbar background | A dark charcoal gray background tones down the color accents on the buttons |
| Toolbar button backgrounds | Use cyan for basic tools, green for shapes, yellow for text, blue for editing actions, orange for style settings, cyan for zoom, rose for page controls, and a stronger red for destructive actions such as deletion |
| Toolbar input controls | Display spin boxes and combo boxes as pill-shaped inputs with light gray backgrounds, rounded corners, and subtle borders. Use a split-button design for spin boxes, with the value in the center, the decrease button on the left, and the increase button on the right. Make the combo boxes visually consistent in height with the split-button spin boxes |
| Top toolbar | Provides access to editing tools, Undo/Redo, zoom, and page controls |
| Toolbar overflow panel | Shows controls that do not fit within the available width. Click the overflow button at the far right to open or close the panel. It stays open when the mouse pointer moves outside it |
| Page number | Displays the current page number and the total number of pages |
| Zoom level | Displays the current zoom level |
| Color, line width, line style, and font settings | View and change the current drawing settings |
| Confirmation prompt | Prompts for confirmation before deleting a page |
| Floating action callout | Shows the action name in white text on a dark, rounded label with a point on the right aimed at the child button. The callout does not intercept mouse input. Use a custom label independent of standard tooltips and make it wide enough to display long Japanese action names in full |
| Selection box and corner handles | Show the position of selected drawing elements and provide handles for resizing them |
| Rotation handle | Shows a round handle outside the selection box. Display the angle while the handle is being dragged. Double-click the handle for a single selected element to reset its rotation to 0 degrees |
| Rubber band | Shows the selection rectangle while dragging |
| Polyline vertex handles | Mark the endpoints and bends of a selected polyline and let the user move the vertices |
| Edge handles | Mark the sides of selected rectangles, ellipses, and circles and let the user resize perpendicular to the corresponding side |
| Arc angle handles | Indicate the start and end angles of a selected arc and let the user adjust them |
| Application icon | Icon used in the OS app listing, application window, and app bundle |

### 5.5 Operations

| Action | Behavior |
| --- | --- |
| Select a tool | Switch the current input tool |
| Draw with the pen | Draw the drag path as a freehand stroke |
| Erase | Delete drawing elements that overlap the pointer as it is dragged |
| Select | Select the drawing element under the click and display its selection outline and corner handles |
| Rubber-band selection | With the selection tool active, drag from a blank area with the left mouse button to highlight drawing elements within the selection rectangle. Release the mouse button to finalize the selection |
| Add to the selection | With the selection tool active, hold Ctrl and click a drawing element to add it to the existing selection. On macOS, use Control+click |
| Move | Drag from inside a selected drawing element to move it |
| Move with the keyboard | Use the arrow keys to move selected drawing elements in 1px increments |
| Move multiple elements | Drag from inside any of the selected drawing elements to move them together |
| Resize | Drag a corner handle of a selected drawing element to resize it |
| Rotate | Drag the rotation handle to rotate the drawing elements. Rotate a single element around its center. For a multiple selection or group, rotate around the center of the selection bounds at the start of the drag |
| Move a polyline vertex | Drag an endpoint or bend handle on a selected polyline to move that vertex |
| Delete a selected element | With a drawing element selected, press Delete or Backspace to delete it |
| Delete multiple selected elements | With multiple drawing elements selected, press Delete or Backspace to delete them together |
| Copy | Copy the selected drawing elements. On macOS, use Command-C |
| Paste | Duplicate the copied elements on the current page and select the duplicates. On macOS, use Command-V |
| Paste a connected straight line | If a connected straight line and its target shape are pasted together, connect the pasted line to the pasted shape. If the target shape is omitted, remove the connection |
| Disconnect and reconnect | Manually drag an endpoint of a connected straight line. Release it outside a shape to disconnect that endpoint, or release it over a shape to reconnect it to that shape. Resizing the line disconnects the endpoint used for resizing. Deleting a target shape removes only that connection and leaves the line in place |
| Edit text | With the selection tool active, double-click a text object and edit its multiline text in place |
| Change the color of selected text | Changing the color while a text object is selected applies the new color to the selected text object |
| Change the font of selected text | Changing the font while a text object is selected applies the new font to the selected text object |
| Place a shape | Place a straight line, rectangle, or circle on the canvas |
| Place a polyline | Place a polyline with multiple points on the canvas |
| Place a Bézier curve | Place a smooth Bézier curve that passes through 2 or more points on the canvas |
| Place a circular arc | Place an arc with equal major and minor diameters on the canvas |
| Place a circle | Place a circle with equal major and minor diameters on the canvas |
| Change arrowheads | Use the current settings to display an arrowhead at the start or end of a straight line, open polyline, Bézier curve, or circular arc |
| Resize with an edge handle | Drag an edge of a rectangle, ellipse, or circle to resize it perpendicular to that edge |
| Change a circular arc angle | Drag an angle handle on a circular arc to change its start or end angle |
| Extend a polyline | Ctrl+click the start or end point of an open polyline (Control+click on macOS) to select it and add vertices at that end. While extending the polyline, click near the opposite endpoint to finalize it as a closed polyline |
| Extend a Bézier curve | Ctrl+click the start or end point of a Bézier curve (Control+click on macOS) to select it and add points for the curve to pass through at that end. Double-click or press Enter to confirm, or press Esc to cancel |
| Close a polyline | Click near the start point while creating a polyline, or press Ctrl+Shift+C while a polyline is selected, to connect the start and end points |
| Open a polyline | Press Ctrl+Shift+O while a closed polyline is selected, or Ctrl+Shift+click a vertex of a closed polyline, to break the connection |
| Place text | Open an in-place editor at the click location. Place the multiline text when the editor loses focus or when the user presses Ctrl+Enter or Ctrl+Return |
| Change the color | Change the current color |
| Change the line width | Set the current line width to 0 or greater. A width of 0 hides the outline. Apply the new width to any selected non-text drawing elements |
| Change the line style | Set the current line style to solid or dotted. Apply the new style to any selected non-text drawing elements |
| Change the fill color | Change the current fill color. Apply it to any selected rectangles, ellipses, circles, or closed polylines. A transparent fill leaves the interior unfilled |
| Reset the style | If drawing elements are selected, reset their color, fill, line width, line style, and arrowheads to the standard values. Also reset the font of selected text elements. If nothing is selected, restore the default style and font for newly created drawing elements to the standard values |
| Change font settings | Change the font settings |
| Place a connector | When creating a straight line, place its start or end point on a rectangle, rounded rectangle, ellipse, circle, text object, or image to connect that endpoint to the target. The connected endpoint appears on the target's boundary and follows the target as it moves, resizes, rotates, or scales |
| Change stacking order | Move the selected drawing elements forward or backward by 1 level. When multiple elements are selected, preserve their relative order |
| Show help for an action button | After the pointer has been over an action button for 2 seconds, display help for that action for 3 seconds |
| Undo | Undo the most recent edit. Ignore the action if the history is empty |
| Redo | Restore an undone edit. Ignore the action if the history is empty |
| Change the zoom level | When the user presses Enter or the zoom field loses focus, clamp the entered value to the range from 10% to 400% and update the displayed zoom level |
| Keyboard shortcuts | Perform the corresponding tool selection, Undo/Redo, zoom, or page action |
| Help menu | Display the list of keyboard shortcuts |
| Previous page | Go to the previous page |
| Next page | Go to the next page |
| Add a page | If there are fewer than 20 pages, insert a new blank page after the current page and switch to it |
| Delete a page | Ask for confirmation, then delete the specified page if the user confirms |
| Import an image | Use `Import Image...` on the File menu, paste an image from the system clipboard, or drag and drop an image file to add a PNG, JPEG, BMP, SVG, or clipboard image as an image element. Image import is unavailable while the page is locked |
| Save an image | Save the area enclosing the drawing elements on the current page in the specified format, PNG or SVG. Image saving is available even while the page is locked |
| Exit the application | Save settings, pages, and drawing content |
| Resize the window | Let the user resize the window and save its size when the application exits |

### 5.6 Behavior in response to input changes

- When a tool is selected, update the current input tool indicator.
- When a drawing element is selected, display its selection outline and corner handles.
- During a rubber-band drag, display the selection rectangle and highlight the drawing elements within it as selected.
- When the rubber-band selection is finalized, select the drawing elements within the rectangle as a multiple selection.
- Ctrl+clicking a drawing element adds it to the existing selection.
- When the selection tool is active and drawing elements are selected, use the arrow keys to move the selected elements in 1px increments.
- When selected drawing elements are moved forward or backward, reorder the elements in the page's array to update their drawing order.
- Update the endpoints of connected straight lines when a target shape moves, resizes, rotates, or scales, or when its text size or corner rounding changes.
- Clear the selection outline when drawing, erasing, switching pages, or performing Undo/Redo.
- When the color, line width, line style, or font settings change, update the settings used for subsequent drawing or text placement.
- When the color or font changes while a text object is selected, apply the change to the selected text object.
- When the style is reset, apply the standard values to the selected drawing elements if any are selected. Otherwise, apply them to the default style and font.
- Keep the current zoom level while the user edits the zoom field. When the user presses Enter or the field loses focus, clamp the entered value to the range from 10% to 400% and update the zoom level.
- When the zoom level changes, update the displayed canvas size to match it.
- Disable the Add Page button when the page count reaches 20.
- Enable the Add Page button when the page count drops below 20.
- Disable the Delete Page button when the page count is 1.
- Enable the Delete Page button when the page count is 2 or more.
- Disable image saving when the current page contains no drawing elements and enable it when the page contains drawing elements.
- Disable image import while the page is locked and enable it when the page is unlocked.
- Ignore Undo/Redo actions when the corresponding history is empty.

### 5.7 Display on success

- Update the canvas after drawing, deleting, placing shapes or text, moving or resizing selected drawing elements, or editing text.
- Keep connected straight lines visibly attached to the boundaries of their target shapes after those shapes change.
- Update the canvas after rubber-band selection, moving or deleting multiple elements, and copying or pasting.
- Show Bézier curves, circular arcs, circles, and arrowheads on the canvas, and update the canvas after resizing with an edge handle or changing a circular arc angle.
- Update the page number after a page action.
- Update the zoom level indicator after the zoom level changes.
- When an image is saved successfully, create the file at the location specified in the standard file dialog.
- When an image is imported successfully, display it as an image element. Center the image in the visible area when it is imported through file selection or pasting. When it is dragged and dropped, position it relative to the drop location.

### 5.8 Display on failure

- If no input device is available, do not accept drawing input.
- If drawing input is interrupted, end the current drawing operation.
- At the maximum page count, disable the Add Page button and prevent additional pages from being added.
- At the minimum page count, disable the Delete Page button and retain the last remaining page.
- Save and load failures are outside the scope of this specification.
- If image import fails, display an error and leave the page contents unchanged.
- If image saving fails, display an error and allow the user to retry the same save operation.

### 5.9 Error messages

| Error | Display text |
| --- | --- |
| Confirm page deletion | Delete this page? |
| Maximum page count | None. Disable the Add Page button |
| Minimum page count | None. Disable the Delete Page button |
| Empty Undo/Redo history | None. Ignore the action |

### 5.10 Empty and unselected states

- If there is no saved content, display 1 blank page.
- If there is no saved window size, use the default size that shows all toolbar buttons and controls.
- Always keep a tool selected, starting with the initial tool.
- Hide the selection outline and corner handles when no drawing elements are selected.

## 6. Boundary between the UI and the business layer

UI responsibilities:

- Display the toolbar, canvas, page number, settings controls, and expandable floating action button at the right edge.
- Receive user input and pass it to the business layer.
- Display the page deletion confirmation.
- Show whether the Add Page and Delete Page buttons are enabled or disabled.
- Display the selection outline and corner handles.
- Display the rubber-band selection rectangle.
- Display icon images.
- Set the application icon.
- Assign keyboard shortcuts to `QAction` instances.
- Use `Ctrl+1` for the selection tool, `Ctrl+2` for the pen, `Ctrl+3` for the eraser, `Ctrl+4` for straight lines, `Ctrl+5` for rectangles, `Ctrl+6` for circles, `Ctrl+7` for text, `Ctrl+8` for polylines, `Ctrl+9` for Bézier curves, `Ctrl+0` for circular arcs, `Ctrl+click an endpoint` to start extending a polyline (`Control+click` on macOS), `Ctrl+Shift+C` to close a polyline, `Ctrl+Shift+O` to open a polyline, `Delete` / `Backspace` to delete selected elements, the standard shortcuts for Undo/Redo, the standard Zoom In/Out shortcuts for zooming, `Alt+Left` / `Alt+Right` to switch pages, `Ctrl+Shift+N` to add a page, and `Ctrl+Shift+Backspace` to delete a page.
- Use the standard Copy/Paste shortcuts. On macOS, use Command-C / Command-V.
- Add a `QAction` to the Help menu that displays the list of keyboard shortcuts.
- Show “Import Image...” and “Save Image...” on the File menu.
- When the user selects “Import Image...”, display the standard file dialog for choosing a PNG, JPEG, BMP, or SVG file.
- Display imported images as image elements that users can select, move, resize, rotate, copy, paste, group, and delete.
- Disable line width, line style, fill, arrowhead, font, and style reset actions for image elements.
- When the user selects “Save Image...”, display the image save settings dialog.
- Receive the image format, background, and save destination and pass them to the business layer.

Outside the UI's responsibilities:

- Define the data structure or storage format for drawing elements.
- Manage the contents of the Undo/Redo history.
- Independently determine how far selected elements move or what dimensions they have after resizing.
- Independently determine whether a zoom level is within range or what value it is clamped to.
- Independently define the maximum page count or what content is saved.

## 7. Optional UI patterns by category

| Pattern | Used | UI behavior |
| --- | --- | --- |
| Add or delete data | Yes | Add pages, delete pages, and delete drawing elements |
| List and detail views | No | Omit list and detail views |
| Administration screen | No | Omit an administration screen |
| Status indicators | Yes | Display the page number, page lock status, zoom level, selected tool, and disabled states of the Add Page and Delete Page buttons |
| Aggregation and results | No | Omit aggregation and results displays |
| Progress and logs | No | Omit progress and log displays |

## 8. Design guidelines

- Use `design/whiteboard-concept-1-minimal.svg` as the design reference.
- Keep the design simple and uncluttered, with ample whitespace.
- Make the canvas the focal point and keep the toolbar and status indicators understated.
- Use a white canvas, a slim top bar, and subtle teal accents.
- Use a dark charcoal-gray toolbar background, with a bottom border and a subtle shadow to separate it from the canvas.
- Use thin separators to distinguish toolbar groups visually.
- Use the 24x24 SVG icons in `whiteboard-app/assets/icons/`.
- Use simple line icons with `#344054` as the default stroke color.
- Use the following icons: `select.svg`, `pen.svg`, `eraser.svg`, `line.svg`, `rectangle.svg`, `ellipse.svg`, `polyline.svg`, `text.svg`, `undo.svg`, `redo.svg`, `copy.svg`, `paste.svg`, `send-backward.svg`, `bring-forward.svg`, `zoom-in.svg`, `zoom-out.svg`, `page-prev.svg`, `page-next.svg`, `page-add.svg`, `page-delete.svg`, `page-lock.svg`, `page-unlock.svg`, `color.svg`, `fill-color.svg`, `stroke-width.svg`, `font.svg`.
- Place a page lock toggle in the page controls group. On a locked page, allow only selection, copying, page navigation, zooming, and scrolling. Disable adding and deleting drawing elements, pasting, moving, resizing, rotating, editing vertices, editing text, changing styles, grouping, Undo/Redo, and deleting the page.
- Use `bezier.svg`, `arc.svg`, and `circle.svg` for the additional tools.
- Use `assets/appicon/whiteboard-app-icon.png` and `assets/appicon/WhiteboardApp.icns` as the application icons.
- Base the application icon on the white board shown in `design/whiteboard-concept-1-minimal.png`, with a pen overlaid on a stroke in progress.
- Do not display status indicators from the selected design, such as “Sharing.”
- Do not display the simulated participant cursors shown in the selected design.

## 9. MCP Action Confirmation

- For MCP requests to apply a diagram, show the application mode and object count in the confirmation dialog.
- For MCP requests to update or delete elements, show the number of objects to be updated or deleted on the current page in the confirmation dialog.
- For MCP requests that combine element changes, show separate counts for objects to be added, updated, and deleted in the confirmation dialog.
- For MCP Undo requests, state in the confirmation dialog that the most recent change will be undone.
- Make the decline button the default. If the user declines, leave the canvas, pages, history, and saved content unchanged.
- Retrieving state or a PNG is read-only and does not require a confirmation dialog.
- If the local MCP HTTP Server cannot start during normal startup, show a warning dialog.
  Keep the whiteboard window open so the user can continue working normally.
- Do not add a persistent MCP-specific toolbar, chat pane, or progress pane.

## 10. Saving Images

- Place “Save Image...” in the menu bar’s File menu. Do not add a save image button to the top toolbar.
- When the user selects “Save Image...”, show the image save settings dialog.
- In the image save settings dialog, offer PNG and SVG as image formats and transparent and white as background options.
- Select the transparent background by default.
- Show “Save...” and “Cancel” in the image save settings dialog.
- When the user selects “Save...”, open the standard file dialog with the selected image format as the initial filter.
- If the user selects “Cancel” in either the image save settings dialog or the standard file dialog, do not save the image.
- If saving fails, retain the image format, background, and save location, display an error, and let the user choose “Retry” or “Cancel.”
- Save only the page currently displayed.
- If no drawing elements are selected, crop to the bounding box around all drawing elements on the current page. If elements are selected, crop to the bounding box around all selected drawing elements.
- If drawing elements are selected, include only those elements in the saved image.
- Calculate the necessary padding from the drawing bounds and add it to the crop area so that strokes, arrowheads, rotated shapes, and similar details are not clipped.
- Keep the saved image independent of the current zoom level and scroll position.
- Use the same crop area for PNG and SVG.
- Save PNG images at a scale of 1px per canvas coordinate unit.
- Save standard drawing elements as vectors in SVG and embed only imported images as `<image>` elements with Base64 data URIs. Give each drawing element the same persistent ID used in the saved JSON.
- Use a transparent background by default and offer the same white as the on-screen canvas as an option.
- Exclude selection outlines, resize handles, rotation handles, and rubber bands from the saved image.
- Commit any text being edited before saving and exclude previews of shapes still being drawn.
- Keep image saving available when the page is locked.
- Determine the file format from the save dialog filter or the filename extension.
- If the filename has no extension, automatically append `.png` or `.svg` according to the selected format.
- If the save dialog filter and the filename extension differ, use the extension the user entered.
- Use the standard file dialog’s overwrite confirmation for existing files.

## Drawing Data Import and Export UI

- Place `Import Drawing Data...` (“Import Drawing Data…”) and
  `Export Drawing Data...` (“Export Drawing Data…”) at the top of the File menu, with a separator between them and the existing image commands.
- For export, first show a dialog with two fixed choices, “All Pages” and “Current Page,” and select “All Pages” by default.
  Then open the standard save dialog. Use `drawing.whiteboard` as the default filename.
  Append `.whiteboard` if the extension is omitted, and show an error if another extension is entered. Use the standard dialog to confirm overwrites.
- Use `*.whiteboard *.json` as the import filter. Disable import when the current page is locked or the document has reached 20 pages.
- After a successful import, notify the user that “N pages were imported immediately after the current page” and that “You can undo the import.”
  Keep the current page displayed and update the page count and Undo state.
- Show a dialog explaining the cause if the page limit would be exceeded, the file is corrupt, the format is unsupported, or writing fails.
  Keep export available even if the page is empty or locked, whether or not any elements are selected.

## 11. Out of Scope

- Simultaneous editing by multiple users.
- Cloud synchronization.
- Account management.
- Seminar broadcasting.
- Chat.
- Recording.
- Participant management.
- Template management. Page locking to protect pages intended only for copying is in scope.
- In-app AI inference, chat, and prompt input UI.
- Implementation of live sharing status.
- Participant cursors.

## 12. Open Issues

- None
