# Diagrams you can create with the MCP-enabled whiteboard

## About this document

This document describes the diagrams AI can create by calling the MCP tools for shape creation
on WhiteboardApp's built-in MCP server, along with the limits of what those diagrams can represent.

When WhiteboardApp starts normally, it launches a Streamable HTTP MCP server
at `http://127.0.0.1:8765/mcp`. MCP clients connect to the running app using this URL.
The `--mcp` option also supports connections over standard input and output for compatibility.

The `/mcp` endpoint accepts JSON-RPC POST requests. It does not provide an SSE stream over GET,
so a GET request such as `curl -i http://127.0.0.1:8765/mcp` returns `405 Method Not Allowed`.
This response is expected. To verify connectivity, send an `initialize` request via POST with
`Content-Type: application/json` and `Accept: application/json, text/event-stream`.

## How to create diagrams

The user describes the diagram they want to create to the AI in natural language.
The AI converts the instructions into data such as shapes, coordinates, text, colors, lines, and groups,
then calls WhiteboardApp's MCP tools.
When giving instructions to a client with multiple output options, such as Codex,
explicitly saying “Use WhiteboardApp's MCP tools” and “Do not use HTML or visualize”
helps prevent the client from creating a separate visualization file by mistake.

The intended workflow is as follows.

1. The AI retrieves the page count, current page, canvas size, and lock status.
2. The AI determines the diagram's structure and layout.
3. The AI sends a single request that includes the page and its shapes.
4. WhiteboardApp displays the proposed changes and asks the user to confirm them.
5. WhiteboardApp displays and saves the diagram only if the user approves the changes.
6. The AI retrieves a PNG of the page it created and checks the layout and whether the text fits.
7. As needed, the AI specifies persistent IDs to update or delete only the intended existing elements.

The resulting diagrams consist of standard whiteboard objects. After creation, users can use the mouse and keyboard
to move, resize, rotate, and group objects, edit text, change colors, and more.

WhiteboardApp exposes 16 tools for retrieving state and listing elements, updating and deleting elements by persistent ID, listing pages, switching between pages,
adding, deleting, and locking pages, applying combined element changes, applying diagrams, retrieving the current page as a PNG, retrieving and saving PNG/SVG, and undoing or redoing changes.
You can apply a diagram to a new page, add it to the current page, or replace the current page with it. To edit part of an existing diagram
without rebuilding the entire page, use `whiteboard/elements/update` and `whiteboard/elements/delete`.
To add, update, and delete elements in a single operation, use `whiteboard/elements/apply`. Pass the `revision` returned by the element list
as `expectedRevision`. If another change has occurred in the meantime, the entire request is rejected.

## Business and procedural diagrams

### Flowcharts

Use shapes and arrows to represent process steps, decisions, start and end points, and branches.

Examples:

- A workflow from request submission to approval
- Data entry, validation, saving, and error handling
- A workflow from receiving an inquiry to responding
- Incident response procedures

Example prompt:

> Create a process flow with 4 stages: input, validation, transformation, and saving to JSON.
> Use green arrows for the normal flow and red arrows for error handling.

### Business process diagrams

Organize steps by person or department to show handoffs and the order in which the steps occur.

Examples:

- Order processing across sales, engineering, and accounting
- Seminar planning, registration, delivery, and follow-up
- Review, revision, approval, and publication

### State transition diagrams

Use rounded rectangles for states, arrows for transitions, and text for conditions.

Examples:

- Unsaved, editing, saved
- Waiting, running, succeeded, failed
- Before submission, submitted, approved, returned for revision

### Timelines and roadmaps

Place planned activities, events, and milestones along a time axis.

Examples:

- Development schedules
- Product release plans
- Seminar preparation schedules
- A timeline from incident onset to recovery

## Software design diagrams

### System structure diagrams

Show components such as applications, services, databases, and external systems, and how they connect.

Examples:

- The relationship between a desktop app and the files it saves
- A 3-tier system with a client, an API, and a database
- Connections among the MCP client, WhiteboardMcpController, and BoardModel

### Architecture diagrams

Show layers organized by responsibility, modules, and the direction of dependencies.

Examples:

- UI, application logic, model, and persistence layers
- Class responsibilities in a Qt Widgets application
- Relationships between plugins and the host application

### Data flow diagrams

Use arrows to connect data sources, transformations, storage destinations, and output destinations.

Examples:

- Loading and saving JSON files
- The flow from user interaction to a drawing update
- The flow from AI instructions to MCP tool execution

### Module dependency diagrams

Show relationships among libraries, executables, tests, and external dependencies.

Examples:

- Dependencies among WhiteboardApp, WhiteboardCore, and WhiteboardPlatform
- Dependencies between the application's built-in MCP server and GUI / Core
- How build and test targets are organized

### Simplified class diagrams

Use rectangles and lines to show class names, primary responsibilities, and key relationships.
WhiteboardApp can create class relationship diagrams to explain a design, although it does not validate strict UML notation.

### Simplified ER diagrams

Show entity names, key attributes, and relationships between entities.
Use text or symbols at the ends of lines to indicate cardinality.

### Simplified sequence diagrams

Arrange participants horizontally, show time vertically, and use arrows to represent messages.
You can create static diagrams that show lifelines and message order.

### Network and deployment diagrams

Use shapes to represent devices, servers, network boundaries, deployment targets, and similar components.

Examples:

- Development workstations and CI servers
- Distribution layouts for macOS, Windows, and Linux
- Deployment layouts for applications, shared libraries, and the Qt Framework

## Diagrams for organizing and evaluating information

### Mind maps

Arrange related topics radially or hierarchically around a central theme.

### Organization charts and hierarchy diagrams

Show parent-child relationships among organizations, teams, functions, directories, and similar items.

### Comparison tables and matrices

Use rows and columns to compare options.

Examples:

- Comparison of technology options
- A table mapping features to target users
- Comparison of Qt QSizePolicy options
- A list of risks and mitigations

### 2-axis maps and 4-quadrant diagrams

Classify items along 2 evaluation axes, such as importance and urgency or impact and cost.

### SWOT analysis

Organize strengths, weaknesses, opportunities, and threats into 4 sections.

### Issue maps

Arrange issues, causes, impacts, and responses into groups, and connect related items with lines.

### Sticky-note idea boards

Place short text in color-coded rectangles and group the notes by theme or priority.

## UI design diagrams

### Desktop app wireframes

Lay out windows, toolbars, sidebars, input fields, buttons, lists, status areas, and other interface elements.

### Qt Widgets screen mockups

Use shapes to represent common widgets available in Qt Designer.

Examples:

- QPushButton
- QToolButton
- QLineEdit
- QTextEdit
- QComboBox
- QCheckBox
- QRadioButton
- QSlider
- QProgressBar
- QTabWidget
- QGroupBox
- QListView
- QTreeView
- QTableView

### Dialogs and settings screens

Create forms with aligned labels, input fields, options, and confirmation buttons.

### Screen transition diagrams

Represent each screen as a small rectangle and use arrows to show transitions triggered by user actions.

## Supported drawing elements and properties

MCP uses WhiteboardApp's existing drawing features to support the following.

- Straight lines and arrows
- Straight connectors that move with their attached shapes
- Polylines and closed polylines
- Bézier curves
- Rectangles and rounded rectangles
- Circles and ellipses
- Circular arcs
- Single-line and multiline text
- Stroke and fill colors
- Text colors and fonts
- Line widths and solid or dotted lines
- Arrowheads at the start and end of lines
- IDs of the elements connected to line endpoints
- Object rotation
- Object grouping
- Stacking order, such as positioning objects in front of or behind others
- When WhiteboardApp applies a change, it assigns each drawing element a persistent ID that can be retrieved with `whiteboard/state`
- Input elements in `whiteboard/diagram/apply` can specify an `id` for temporary references. For straight lines,
  `startConnectionElementId` and `endConnectionElementId` identify the connected elements. After applying the diagram,
  WhiteboardApp replaces these references with the persistent IDs it has assigned

The logical canvas size is 1920 x 1080, and the AI places all objects within these bounds.

## AI review and revision

Shape data alone cannot fully indicate whether the text fits or the layout is visually balanced.
The workflow therefore returns a PNG of the completed page to the AI so it can check the following.

- Whether any objects extend beyond the canvas
- Whether any text spills outside its shape
- Whether any shapes overlap awkwardly
- Whether spacing and alignment are consistent
- Whether the arrows and their targets are easy to follow
- Whether the text has sufficient contrast against its background
- Whether the diagram has enough space around its edges

To make revisions, replace the entire page or add objects to the current page.
Each AI update counts as one undo step, so the user can revert the change.

## Limitations

The resulting diagrams are static vector drawings made from WhiteboardApp shapes.
WhiteboardApp lacks a dedicated UML, ER, or flowchart engine, so the following capabilities are unavailable as automatic features.

- Continuous automatic layout after shapes are added
- Automatic line rerouting and crossing avoidance
- Semantic validation of UML notation or ER diagram cardinality
- Validation of sequence diagram execution semantics
- Bidirectional synchronization with Mermaid, PlantUML, or Graphviz
- Placement of images, photographs, or videos
- 3D shapes
- Charts linked to spreadsheet data
- Partial updates or deletions by individual object ID

The AI can create static diagrams with a similar appearance, but those diagrams lack the semantics and automatic update capabilities of dedicated formats.

## Unsuitable uses

WhiteboardApp's current drawing features alone are unsuitable for the following uses.

- Creating formal UML models for code generation
- Large-scale circuit schematics or CAD drawings
- Visualizing networks with hundreds to thousands of nodes
- Dashboards that update automatically as the underlying data changes
- Designs centered on photographs or other image assets
- Pixel-perfect final screen designs

For these uses, create the source data in a dedicated tool and use WhiteboardApp for explanations, discussions, annotations,
and seminar presentations.

## Summary

With MCP support, WhiteboardApp can create explanatory diagrams, business workflows,
software design diagrams, diagrams for organizing information, and Qt Widgets wireframes from natural-language instructions given to the AI.

It is particularly well suited to creating clear, editable static diagrams for online seminars and design reviews.
In the typical workflow, the AI creates the initial layout and checks it visually, and the user makes final adjustments and approves the result.
