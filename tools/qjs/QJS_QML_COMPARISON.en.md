<!--
genpdf --title 'JavaScript in qjs and QML' --author='SRA' QJS_QML_COMPARISON.en.md
-->

# 1. Overview

JavaScript in `qjs` and JavaScript inside Qt QML share much of the same language. **The environment in which the code runs determines which names and APIs it can use and when expressions are evaluated.**

- Both use Qt's JavaScript engines.
- By default, `qjs` provides a REPL built on `QJSEngine`.
- Start `qjs` with `--engine qml` to try code with `QQmlEngine`.
- JavaScript in QML runs in `QQmlEngine`, in the context of QML objects and bindings.

The syntax and basic operations are largely the same. Access to objects, APIs, and evaluation behavior depends on the host environment.

You can use `qjs` in two ways:

- Use the default `QJSEngine` REPL.
- Start it with `--engine qml`, then use `.load file.qml` or `.qmlopen file.qml` to create and inspect QML objects.

# 2. At a glance

| Aspect | `qjs` | JavaScript in QML |
|---|---|---|
| Main use | Try JavaScript and QML snippets interactively | Describe a UI, bind properties, and handle signals |
| Engine | `QJSEngine` by default, `QQmlEngine` with `--engine qml` | JavaScript running in `QQmlEngine` |
| Execution | Explicit evaluation in the REPL. QML mode can also create QML objects. | Bindings and handlers run as needed. |
| Visible objects | Primarily the global object by default. QML mode can look up objects by `objectName` in a loaded file. | QML context provides access to names such as object IDs, properties, `parent`, and `model`. |
| Access to QML elements | Available for objects loaded with `--engine qml`; unavailable in the default mode | Available |
| `import QtQuick` | Unavailable as a REPL command | Available in a QML document |
| `console.log()` | Available | Available |
| Browser DOM or Node.js APIs | Unavailable | Unavailable |
| Property bindings | Supported inside QML loaded with `--engine qml`; absent in the default mode | Supported |
| Reevaluation | Press Enter or use `.run`. After loading QML, change a value with `.qmlset` or call a function to observe the result. | Bindings are reevaluated automatically when dependencies change. |

# 3. What the two environments share

Most of the common ground is in the core JavaScript language:

- Numbers, strings, arrays, objects, and functions
- Control flow such as `if`, `for`, `while`, and `switch`
- Arithmetic, comparison, and logical operators
- Function definitions, closures, and scope

For example, this code reads much the same way in either environment.

```javascript
function add(a, b) {
    return a + b;
}

console.log(add(1, 2));
```

# 4. How the execution environments differ

## 4.1 The default qjs REPL evaluates plain JavaScript

By default, `qjs` passes JavaScript directly to `QJSEngine`. No QML component or object context is set up in this mode.

For example, these references rely on names supplied by a QML object context:

```javascript
button.text
parent.width
model.name
```

Those names have no meaning on their own in the default REPL.

If you start `qjs` with `--engine qml`, you can use `.load file.qml` or `.qmlopen file.qml` to create and inspect QML objects. This makes more of the QML environment available.

## 4.2 JavaScript in QML runs in an object context

QML uses JavaScript in property expressions, object hierarchies, signal handlers, and bindings.

```qml
Rectangle {
    width: parent.width / 2

    MouseArea {
        anchors.fill: parent
        onClicked: {
            console.log(parent.width)
        }
    }
}
```

Here the QML object context supplies `parent`, so the JavaScript can refer to it directly.

With `qjs --engine qml`, you can load a QML file, create its root object, and inspect properties or methods by looking up objects by `objectName`. You can also inject context properties and evaluate expressions with `.qmlexpr`. This covers part of the context provided by a full QML application.

## 4.3 QML has property bindings

**A QML binding reevaluates its expression when a dependency changes.**

```qml
Text {
    text: slider.value.toFixed(1)
}
```

The expression bound to `text` runs again whenever `slider.value` changes. The default `qjs` mode has no such property binding mechanism.

Bindings do work inside QML objects created by loading a file in `qjs --engine qml`. For example, change a value with `.qmlset root width 100`, then read the dependent property's new value with `.qmlget label text`.

# 5. Examples

## 5.1 Plain JavaScript in qjs

```javascript
let total = 0;
for (let i = 0; i < 3; ++i) {
    total += i;
}
console.log(total);
```

The REPL can evaluate this as ordinary JavaScript.

## 5.2 An example that needs a QML context

```qml
Text {
    id: label
    text: parent.title
}
```

QML's object relationships provide the names `parent` and `label`. Pasting this snippet directly into the default `qjs` REPL will not work.

When QML is loaded with `qjs --engine qml`, bindings can refer to `parent`. To look up an object from outside the component, use its `objectName` rather than its QML `id`.

## 5.3 Similar expressions with different evaluation times

In QML:

```qml
Rectangle {
    width: sourceItem.width * 2
}
```

When `sourceItem.width` changes, `width` follows it.

In `qjs`:

```javascript
let width = sourceItem.width * 2;
```

This calculates the value once, at assignment. Later changes to the source do not update the variable.

# 6. Available APIs

## 6.1 Browser and Node.js APIs

Neither environment supplies browser or Node.js APIs. For example, you cannot assume these names are available:

- `window`
- `document`
- DOM APIs
- Node.js's `fs`, `process`, and `require`

## 6.2 What qjs makes available

In its default mode, this implementation adds at least the following extensions to `QJSEngine`:

- `console`
- `gc()`
- `global`

These globals provide a small environment for interactive experiments.

With `--engine qml`, you can also:

- Create QML objects with `.load file.qml` or `.qmlopen file.qml`.
- Inspect and change properties, call methods, and evaluate expressions with `.qmlget`, `.qmlset`, `.qmlcall`, and `.qmlexpr`.
- Inject context properties with `.qmlcontext` and `.qmlcontextload`.
- List objects by `objectName` with `.qmlobjects`.
- Reset the session with `.reset`.

## 6.3 What QML makes available

In QML, the surrounding context provides names and features such as:

- Objects named by `id`
- `parent`
- `model`
- Component properties
- Arguments in signal handlers
- Types and features from imported QML modules

In practice, the availability of these names makes the biggest difference when moving JavaScript between the two environments.

# 7. Choosing an environment

Use `qjs` to:

- Check JavaScript syntax.
- Prototype a small function or operation.
- See how `QJSEngine` evaluates an expression.
- Test a piece of logic in isolation before putting it into QML.
- Load a QML file for a focused check of a binding or function.

Use JavaScript inside QML to:

- Bind properties.
- Calculate values from UI state.
- Handle signals.
- Refer from one QML object to another.

# 8. Practical guidance

- To try **plain JavaScript**, use the default `qjs`.
- To inspect **part of a QML context**, use `qjs --engine qml`.
- To check **the actual UI or the behavior of the whole application**, run the QML application.

In particular, testing in the default REPL does not establish how the following code will behave inside QML:

- Code that references an `id`
- Code that references `parent` or `model`
- Code that relies on property bindings
- Code that expects to run in a QML signal handler

# 9. Summary

Most JavaScript knowledge carries over between the two environments. Their hosts determine which names resolve and when expressions run.

- Syntax and basic logic are largely shared.
- API availability and name resolution differ.
- QML supplies bindings and an object context.
- The default `qjs` is a `QJSEngine` environment for testing JavaScript without QML.
- With `qjs --engine qml`, you can load QML files and perform focused checks using `objectName` and context properties.
- QML IDs, `modelData`, delegate contexts, and the behavior of a full screen still depend on the surrounding application.
