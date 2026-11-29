---
genpdf:
  Format: book
  Title: QJS User Guide
  Subtitle: Version 1.0
  Author: SRA, Inc.
---

# 1. Overview

`qjs` is a JavaScript REPL built on Qt's `QJSEngine` and `QQmlEngine`. This guide shows how to develop JavaScript in `qjs` and use it in QML.

The two environments share much of the JavaScript language. Functions that work with ordinary JavaScript values are a good place to start. You can test these functions in `qjs` before bringing them into the QML application, where UI objects and bindings give them their full context.

# 2. Which code can you reuse in QML?

The following kinds of code transfer readily from `qjs` to QML:

- Calculations and string processing
- Transformations of arrays and objects
- Pure functions that return a result for their input

Other code needs a particular environment:

- Code that refers to QML names such as `parent`, `model`, and `id`
- Expressions that rely on bindings being reevaluated
- Steps written to be run manually at the REPL
- The REPL's own commands

Use `qjs` to build up the functions that will make up your QML application's JavaScript modules.

# 3. Writing reusable functions

Pass inputs as arguments and return the result. Keep dependencies on external state to a minimum, and keep QML object names out of the function.

This function is easy to try in the REPL and call from QML:

```javascript
function fullName(firstName, lastName) {
    return (firstName + " " + lastName).trim();
}
```

The following version depends on a particular object:

```javascript
function fullName() {
    return userModel.firstName + " " + userModel.lastName;
}
```

Testing it requires a `userModel` object, and reusing it in QML requires the same object to be in scope.

# 4. Starting qjs

The default engine is `QJSEngine`:

```text
$ qjs
>
```

Select `QQmlEngine` when you want a QML context:

```text
$ qjs --engine qml
>
```

The `>` prompt means the REPL is ready for input.

# 4.1 Inspecting a QML context

Start with `--engine qml` to load a QML file and inspect its objects:

```text
> .load examples/qml/01_width_binding.qml
Loaded QML root: root (QQuickItem_QML_0)
> .qmlget label text
wide
> .qmlset root width 100
ok
> .qmlget label text
narrow
> .qmlcall root doubledWidth()
200
```

Commands address an object by its `objectName`. The `id` used in QML source has a different scope.

Find JavaScript examples for `.load` in `examples/qjs/` and examples for exploring a QML context in `examples/qml/`. For example, you can supply a context property before loading a component and then inspect the resulting objects:

```text
> .qmlcontext userName "Ada"
Set context property: userName
> .load examples/qml/06_nested_object_lookup.qml
Loaded QML root: root (QQuickItem_QML_0)
> .qmlobjects
root (QQuickItem_QML_0)
panel (QQuickItem)
message (QQuickText)
```

- `.qmlcontext <name> <value>` supplies a context property to QML.
- `.qmlcontexts` lists the configured context properties.
- `.qmlcontextclear [name]` removes one property or clears them all.
- `.qmlobjects` lists loaded objects that have an `objectName`.
- In `.qmlexpr`, you can refer to `root` and to any named object whose `objectName` is a valid JavaScript identifier.

In QML mode, `.qmlopen` and `.load file.qml` can both open a QML file. To see the bundled examples first, use:

```text
> .examples
[qjs]
  examples/qjs/01_basic_math.js
...
[qml]
  examples/qml/01_width_binding.qml
...
```

# 5. A first function

Try a small function before using it in QML:

```text
> function fullName(firstName, lastName) {
>     return (firstName + " " + lastName).trim();
> }
>
undefined
> fullName("Ada", "Lovelace")
>
Ada Lovelace
```

Check the syntax and the return value, then vary the arguments and check that the function still behaves as expected. Once you are satisfied, use `.save` to put the code in a file for QML.

# 6. Preparing code for QML

## 6.1 Define a function in qjs

This function assembles a label for display:

```text
> function statusLabel(count, isActive) {
>     return (isActive ? "Active" : "Inactive") + " (" + count + ")";
> }
>
undefined
> statusLabel(3, true)
>
Active (3)
```

## 6.2 Save it to a file

```text
> .save status.js
Saved: status.js
```

The file contains the JavaScript in the edit buffer.

## 6.3 Call the function from QML

A QML component can import the file and call the function through the import name:

```qml
import QtQuick
import "status.js" as Status

Text {
    text: Status.statusLabel(3, true)
}
```

This uses the same logic you tried in `qjs`.

# 7. Where to test your code

## 7.1 Logic to try in qjs

- Formatting and input validation
- Aggregation and value conversion
- Array operations such as sorting and filtering

For example:

```javascript
function clamp(value, min, max) {
    return Math.max(min, Math.min(max, value));
}
```

## 7.2 Behavior to check in QML

- Code that refers to `parent`, `children`, or an `id`
- Operations that depend on a `model`
- Signal handler behavior
- Reevaluation of property bindings
- Creation of and references to UI objects

For example:

```qml
Text {
    text: parent.width > 100 ? "wide" : "narrow"
}
```

This expression depends on the surrounding QML item. To see how it responds to width changes, evaluate it in that context.

# 8. REPL basics

## 8.1 Evaluate a single expression

```text
> 1 + 2
>
3
```

Press Enter on an empty line to evaluate the current input block.

## 8.2 Evaluate multiline code

```text
> function add(a, b) {
>     return a + b;
> }
>
undefined
> add(1, 2)
>
3
```

The REPL collects your lines in the current input block. An empty line submits the block for evaluation. On success, the code becomes part of the edit buffer.

# 9. The edit buffer and the session

## 9.1 The edit buffer

The edit buffer represents the complete code currently visible in the REPL. It includes code already evaluated successfully and the input block you are still typing. Both `.show` and `.save` operate on the whole buffer.

## 9.2 The session

Code entered at the prompt and JavaScript evaluated with `.load` run in the current JavaScript session. Once you define a function, you can call it repeatedly in that session.

## 9.3 Preparing session code for reuse

When your code works in the session, check whether its inputs are explicit, whether you can extract it as a standalone function, and whether the saved `.js` file is easy to read.

# 10. Command reference

| Command | Short form | Description |
|---|---|---|
| `.help` | `.h`, `.?` | Show help. |
| `.examples [qjs\|qml]` | | List the bundled examples. |
| `.edit` | `.e` | Open the edit buffer in an external editor. After the editor closes, reevaluate the entire buffer from the beginning. |
| `.show [range]` | `.sh` | Display the edit buffer with line numbers. |
| `.run` | `.r` | Reevaluate the entire edit buffer from the beginning. |
| `.discard` | `.d` | Clear the buffer and current input block. The JavaScript session retains previously evaluated definitions. |
| `.open <file>` | `.o <file>` | Replace the buffer with the file contents for editing, without evaluating them. |
| `.load <file>` | `.l <file>` | Evaluate a JavaScript file in the current session. In QML mode, load a `.qml` file as a QML component. |
| `.save [file]` | `.s [file]` | Save the edit buffer. |
| `.reset` | | Reset the JavaScript session, QML runtime, and edit buffer. |
| `.quit` | `.q` | Exit. |

Additional commands in `--engine qml` mode:

| Command | Description |
|---|---|
| `.qmlopen <file>` | Load a QML file and create its root object. |
| `.qmlreload` | Reload the current QML file. |
| `.qmlroot` | Display the current root object. |
| `.qmlobjects` | List loaded objects that have an `objectName`. |
| `.qmlget <object> <property>` | Read a QML object's property. |
| `.qmlset <object> <property> <value>` | Change a QML object's property. |
| `.qmlcall <object> <method(args)>` | Invoke a function on a QML object. |
| `.qmlexpr <expr>` | Evaluate an expression in the QML root context. |
| `.qmlcontext <name> <value>` | Set a context property for the next load. |
| `.qmlcontextload <file>` | Load a set of context properties from a JSON file. |
| `.qmlcontexts` | Display configured context properties. |
| `.qmlcontextclear [name]` | Remove one context property, or clear them all. |

# 11. Commands for preparing code for QML

## 11.1 `.show`

Display the edit buffer with line numbers:

```text
> .show
```

Before importing the code into QML, use this listing to find any lines left over from experiments.

## 11.2 `.edit`

Open the edit buffer in an external editor:

```text
> .edit
```

Use the editor to prepare the `.js` file for QML. When you close it, `qjs` **reevaluates the entire edited buffer from the beginning**, much as `.run` does.

If reevaluation fails, the buffer still displays the edited code. The JavaScript session retains the state from the last successful evaluation. At that point the buffer and the running session can differ.

The editor is selected in this order:

1. `QJS_EDITOR`
2. `VISUAL`
3. `EDITOR`
4. `vim`

## 11.3 `.save [file]`

Write the edit buffer to a file:

```text
> .save util.js
Saved: util.js
```

Use this command to save a collection of reusable functions as a `.js` file.

## 11.4 `.open <file>`

Read a file into the edit buffer without evaluating its contents:

```text
> .open util.js
Loaded into edit buffer: util.js
```

Use this to review an existing JavaScript file and prepare it for QML.

## 11.5 `.load <file>`

Evaluate a JavaScript file in the current session and replace the edit buffer with its contents:

```text
> .load util.js
undefined
```

This lets you load saved functions and exercise them. In QML mode, you can also load a QML file directly:

```text
> .load examples/qml/01_width_binding.qml
Loaded QML root: root (QQuickItem_QML_0)
> .qmlget label text
wide
```

For a QML file, the command creates QML objects.

## 11.6 `.run`

Reevaluate the entire buffer from the beginning:

```text
> .run
```

Use this to check the file as a whole before passing it to QML.

## 11.7 `.discard`

Clear the edit buffer and the current input block:

```text
> .discard
Edit buffer cleared.
```

Functions and variables that have already been evaluated remain available in the JavaScript session. To start with a clean session, restart `qjs` or use `.reset`.

## 11.8 `.reset`

Reset the JavaScript session, QML runtime, and edit buffer together:

```text
> .reset
Session reset.
```

Use `.reset` when you want to begin again with a fresh environment.

## 11.9 `.examples [qjs|qml]`

List the bundled examples:

```text
> .examples qml
[qml]
  examples/qml/01_width_binding.qml
  examples/qml/02_parent_child.qml
```

Omitting the argument lists both `qjs` and `qml` examples.

# 12. Worked examples

## 12.1 Define a function in qjs

```text
> function priceWithTax(price, rate) {
>     return Math.round(price * (1 + rate));
> }
>
undefined
> priceWithTax(100, 0.1)
>
110
```

## 12.2 Save it

```text
> .save price.js
Saved: price.js
```

## 12.3 Call it from QML

```qml
import QtQuick
import "price.js" as Price

Text {
    text: Price.priceWithTax(100, 0.1)
}
```

This lets you try the logic in `qjs` before importing it into QML.

## 12.4 Inspect the QML context

```text
$ qjs --engine qml
> .qmlcontext userName "Ada"
Set context property: userName
> .load examples/qml/06_nested_object_lookup.qml
Loaded QML root: root (QQuickItem_QML_0)
> .qmlget message text
Hello, Ada
> .qmlobjects
root (QQuickItem_QML_0)
panel (QQuickItem)
message (QQuickText)
> .qmlexpr message.text
Hello, Ada
```

This session supplies a context property, finds objects in the QML tree, and inspects the result of a binding. To load several context properties from JSON, use:

```text
> .qmlcontextload values.json
Loaded 2 context properties from values.json
> .qmlcontexts
userName = Ada
theme = light
```

The top-level JSON value in `values.json` must be an object.

# 13. Patterns that make reuse difficult

Code may work in a particular REPL session but become hard to reuse if it:

- Depends heavily on global variables
- Reads external state instead of taking explicit arguments
- Mixes one-off test expressions with reusable functions
- Uses UI object names in the logic layer

In this example the result depends on the current value of a global:

```javascript
let currentRate = 0.1;

function priceWithTax(price) {
    return Math.round(price * (1 + currentRate));
}
```

Passing the rate as an argument makes the function easier to reuse in QML:

```javascript
function priceWithTax(price, rate) {
    return Math.round(price * (1 + rate));
}
```

# 14. Summary

Develop and test pure JavaScript functions in `qjs`, use `.save` to write them to a `.js` file, and combine them with the UI and its bindings in QML. This gives you a place to exercise the logic before you integrate it into the application.
