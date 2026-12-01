---
genpdf:
  format: book
  title: Anker Layout User Guide with Mermaid Diagrams
  subtitle: Explaining XmForm-style attachment layouts with Mermaid diagrams
  author: Anker Layout Project
  version: 0.1.0
  date: 2026-06-30
  font_size: 11pt
  page_numbers: true
---

# Anker Layout User Guide

Anker Layout is a `QLayout` implementation for Qt Widgets that provides a form layout similar to Motif's `XmForm`. It positions each widget by attaching its `left`, `right`, `top`, and `bottom` edges to the form, other widgets, fractional positions, or the widget's own initial position.

## Requirements

- Qt 6 Widgets
- C++20
- CMake 3.16 or later

This project requires C++20 designated initializers.

```cpp
layout->addWidget(editor, {
    .left = attachWidget(label, 8),
    .right = attachForm(),
    .top = attachOppositeWidget(label),
});
```

## Building

Build the entire project.

```bash
cmake -S . -B build
cmake --build build
```

If you encounter a Qt License Service lock error in this environment, run the following command.

```bash
QTFRAMEWORK_BYPASS_LICENSE_CHECK=1 cmake --build build
```

Run the tests.

```bash
QTFRAMEWORK_BYPASS_LICENSE_CHECK=1 ctest --test-dir build --output-on-failure
```

## Basic Usage

Set a `FormLayout` on the parent widget and pass `FormConstraints` as the second argument to `addWidget()`.

```cpp
#include "AnkerFormLayout.h"

#include <QApplication>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QWidget>

using namespace Anker;

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    auto *layout = new FormLayout(&window);
    layout->setContentsMargins(12, 12, 12, 12);

    auto *nameLabel = new QLabel("Name:");
    auto *nameEdit = new QLineEdit;
    auto *okButton = new QPushButton("OK");

    layout->addWidget(nameLabel, {
        .left = attachForm(),
        .top = attachForm(),
    });

    layout->addWidget(nameEdit, {
        .left = attachWidget(nameLabel, 8),
        .right = attachForm(),
        .top = attachOppositeWidget(nameLabel),
    });

    layout->addWidget(okButton, {
        .right = attachForm(),
        .bottom = attachForm(),
    });

    window.resize(420, 160);
    window.show();
    return app.exec();
}
```

## How Constraints Work

`FormConstraints` is a struct that holds attachments for all four edges.

```cpp
struct FormConstraints
{
    FormAttachment left;
    FormAttachment right;
    FormAttachment top;
    FormAttachment bottom;
};
```

An unspecified edge is treated as `attachNone()`. When only one edge on an axis is specified, the widget is placed using its `sizeHint()` and `minimumSize()`. When both edges on an axis are specified, the widget stretches or shrinks to fit between them.

The following diagram shows the basic model.

!mermaid{align=center scale=0.9}
```mermaid
flowchart LR
  form["FormLayout"]:::form
  child["child widget"]:::primary
  top["top"] -->|"top attachment"| child
  left["left"] -->|"left attachment"| child
  right["right"] -->|"right attachment"| child
  bottom["bottom"] -->|"bottom attachment"| child
  form -. "contained by" .-> child

  classDef form fill:#f8fafc,stroke:#64748b,color:#111827;
  classDef primary fill:#dbeafe,stroke:#2563eb,color:#111827;
```

The layout resolves attachments only for the edges you specify.

!mermaid{align=center scale=0.9}
```mermaid
flowchart LR
  oneTitle["one side: left = attachForm(12)"]:::note
  oneForm["Form left edge"]:::form
  oneChild["child<br/>sizeHint width"]:::primary
  twoTitle["two sides: left/right = attachForm(12)"]:::note
  twoLeft["left form edge"]:::form
  twoChild["child stretches"]:::success
  twoRight["right form edge"]:::form

  oneTitle --> oneForm -->|"12px"| oneChild --> twoTitle --> twoLeft -->|"12px"| twoChild -->|"12px"| twoRight

  classDef note fill:#ffffff,stroke:#ffffff,color:#111827;
  classDef form fill:#f8fafc,stroke:#64748b,color:#111827;
  classDef primary fill:#dbeafe,stroke:#2563eb,color:#111827;
  classDef success fill:#dcfce7,stroke:#16a34a,color:#111827;
```

## Attachment Types

### attachNone()

Leaves the edge unattached.

```cpp
.left = attachNone()
```

Omitting the edge usually has the same effect.

### attachForm(offset)

Attaches to the corresponding edge of the form.

```cpp
layout->addWidget(child, {
    .left = attachForm(12),
    .right = attachForm(12),
    .top = attachForm(12),
});
```

For `left` and `top`, the layout adds the offset to the form edge coordinate. For `right` and `bottom`, it subtracts the offset. In both cases, a positive offset moves the edge inward.

!mermaid{align=center scale=0.85}
```mermaid
flowchart LR
  formLeft["left form edge"]:::form -->|"+12px"| child["child"]:::primary -->|"-12px"| formRight["right form edge"]:::form

  classDef form fill:#f8fafc,stroke:#64748b,color:#111827;
  classDef primary fill:#dbeafe,stroke:#2563eb,color:#111827;
```

### attachWidget(target, offset)

Attaches to the opposite edge of the target widget.

```cpp
layout->addWidget(edit, {
    .left = attachWidget(label, 8),
    .top = attachOppositeWidget(label),
});
```

`.left = attachWidget(label, 8)` places the left edge of `edit` 8 px to the right of the right edge of `label`.

!mermaid{align=center scale=0.85}
```mermaid
flowchart LR
  label["label"]:::label -->|"attachWidget(label, 8)<br/>label right edge + 8px"| edit["edit"]:::primary

  classDef label fill:#fef3c7,stroke:#d97706,color:#111827;
  classDef primary fill:#dbeafe,stroke:#2563eb,color:#111827;
```

If you omit the offset, the layout uses the `FormLayout` spacing.

```cpp
layout->setHorizontalSpacing(12);

layout->addWidget(rightPanel, {
    .left = attachWidget(leftPanel),
});
```

### attachOppositeWidget(target, offset)

Attaches to the corresponding edge of the target widget.

```cpp
layout->addWidget(edit, {
    .left = attachOppositeWidget(reference),
    .right = attachOppositeWidget(otherReference),
    .top = attachWidget(reference),
});
```

Use this to align the top edges of a label and an input field or the left edges of multiple rows.

!mermaid{align=center scale=0.85}
```mermaid
flowchart TB
  sharedLeft["shared left edge"]:::plain
  sharedRight["shared right edge"]:::plain
  reference["reference"]:::label
  otherReference["otherReference"]:::success
  edit["edit"]:::primary

  sharedLeft --> reference
  sharedLeft -->|"left = attachOppositeWidget(reference)"| edit
  edit -->|"right = attachOppositeWidget(otherReference)"| sharedRight
  otherReference --> sharedRight

  classDef plain fill:#ffffff,stroke:#ffffff,color:#111827;
  classDef label fill:#fef3c7,stroke:#d97706,color:#111827;
  classDef success fill:#dcfce7,stroke:#16a34a,color:#111827;
  classDef primary fill:#dbeafe,stroke:#2563eb,color:#111827;
```

### attachPosition(position, offset)

Attaches to a fractional position within the form.

```cpp
layout->setFractionBase(100);

layout->addWidget(leftPane, {
    .left = attachForm(),
    .right = attachPosition(50, 6),
});

layout->addWidget(rightPane, {
    .left = attachPosition(50, 6),
    .right = attachForm(),
});
```

When `fractionBase` is 100, `attachPosition(50)` specifies a position 50% of the way across the form's width or height.

!mermaid{align=center scale=0.85}
```mermaid
flowchart LR
  formLeft["form left"]:::form --> leftPane["leftPane"]:::primary --> gapLeft["6px"]:::split --> split["50%"]:::split --> gapRight["6px"]:::split --> rightPane["rightPane"]:::success --> formRight["form right"]:::form
  leftPane -. "left = attachForm()" .-> formLeft
  leftPane -. "right = attachPosition(50, 6)" .-> split
  rightPane -. "left = attachPosition(50, 6)" .-> split
  rightPane -. "right = attachForm()" .-> formRight

  classDef form fill:#f8fafc,stroke:#64748b,color:#111827;
  classDef primary fill:#dbeafe,stroke:#2563eb,color:#111827;
  classDef success fill:#dcfce7,stroke:#16a34a,color:#111827;
  classDef split fill:#fef9c3,stroke:#ca8a04,color:#111827;
```

### attachOppositeForm(offset)

Attaches to the opposite edge of the form.

```cpp
layout->addWidget(panel, {
    .left = attachOppositeForm(-320),
    .right = attachForm(),
});
```

For `left`, the reference is the form's right edge. For `right`, the reference is the form's left edge. This lets you position an edge outside the form or set it back inward from the opposite edge.

!mermaid{align=center scale=0.85}
```mermaid
flowchart LR
  formLeft["form left"]:::form
  empty["form interior"]:::form
  panel["panel"]:::danger
  formRight["form right<br/>opposite edge for left"]:::form

  formLeft --> empty --> panel --> formRight
  panel -. "left = attachOppositeForm(-320)" .-> formRight
  panel -. "right = attachForm()" .-> formRight

  classDef form fill:#f8fafc,stroke:#64748b,color:#111827;
  classDef danger fill:#fee2e2,stroke:#dc2626,color:#111827;
```

### attachSelf(offset)

Uses the widget's own initial geometry from before the layout began managing it.

```cpp
selfPanel->setGeometry(420, 300, 220, 72);

layout->addWidget(selfPanel, {
    .left = attachSelf(),
    .top = attachSelf(),
});
```

When used with `setRubberPositioning(true)`, the widget moves as the form resizes to preserve its initial position as a proportion of the form's size.

```cpp
layout->setRubberPositioning(true);
```

!mermaid{align=center scale=0.85}
```mermaid
flowchart LR
  form["form"]:::form --> x["x = 420"]:::plain --> y["y = 300"]:::plain --> selfPanel["selfPanel<br/>220 x 72<br/>left/top = attachSelf()"]:::self

  classDef form fill:#f8fafc,stroke:#64748b,color:#111827;
  classDef plain fill:#ffffff,stroke:#ffffff,color:#111827;
  classDef self fill:#ede9fe,stroke:#7c3aed,color:#111827;
```

## FormLayout Settings

### fractionBase

Sets the base value for `attachPosition()`. The default is `100`.

```cpp
layout->setFractionBase(100);
```

### rubberPositioning

Scales the reference position for `attachSelf()` in proportion to the form's size. The default is `false`.

```cpp
layout->setRubberPositioning(true);
```

### spacing

The layout uses this spacing when you omit the offset in `attachWidget(target)`.

```cpp
layout->setHorizontalSpacing(12);
layout->setVerticalSpacing(10);
```

An explicitly specified offset takes precedence.

```cpp
.left = attachWidget(label, 8)
```

## Changing Constraints

Use `setConstraints()` to change the constraints of a widget already in the layout.

```cpp
layout->setConstraints(panel, {
    .left = attachForm(12),
    .right = attachForm(12),
    .top = attachPosition(50),
});
```

Use `constraintsFor()` to retrieve the current constraints.

```cpp
FormConstraints constraints = layout->constraintsFor(panel);
```

## Examples

You can build all the examples together from the project root.

```bash
cmake -S . -B build
QTFRAMEWORK_BYPASS_LICENSE_CHECK=1 cmake --build build
```

You can also build each example individually.

```bash
cmake -S examples/basic_form -B build-basic_form
QTFRAMEWORK_BYPASS_LICENSE_CHECK=1 cmake --build build-basic_form
```

### examples/basic_form

A basic form with a label, an input field, and buttons.

!mermaid{align=center scale=0.8}
```mermaid
flowchart TB
  row1["Name: | nameEdit"]:::primary
  spacer[" "]:::plain
  buttons["Cancel | OK"]:::button
  row1 --> spacer --> buttons

  classDef primary fill:#dbeafe,stroke:#2563eb,color:#111827;
  classDef button fill:#f8fafc,stroke:#64748b,color:#111827;
  classDef plain fill:#ffffff,stroke:#ffffff,color:#ffffff;
```

### examples/relative_widgets

Arranges several labels and input fields by attaching them to other widgets.

!mermaid{align=center scale=0.8}
```mermaid
flowchart TB
  title["Title: | titleEdit"]:::primary
  gap["16px"]:::plain
  body["Body: | bodyEdit"]:::success
  title --> gap --> body

  classDef primary fill:#dbeafe,stroke:#2563eb,color:#111827;
  classDef success fill:#dcfce7,stroke:#16a34a,color:#111827;
  classDef plain fill:#ffffff,stroke:#ffffff,color:#111827;
```

### examples/position_anchors

Uses `attachPosition()` and `fractionBase` to divide the form into proportional sections.

!mermaid{align=center scale=0.8}
```mermaid
flowchart LR
  left["0-50%"]:::primary
  top["50-100%<br/>top"]:::success
  bottom["50-100%<br/>bottom"]:::label
  left --> top
  left --> bottom

  classDef primary fill:#dbeafe,stroke:#2563eb,color:#111827;
  classDef success fill:#dcfce7,stroke:#16a34a,color:#111827;
  classDef label fill:#fef3c7,stroke:#d97706,color:#111827;
```

### examples/opposite_edges

Uses `attachOppositeWidget()` to align the edges of several widgets.

!mermaid{align=center scale=0.8}
```mermaid
flowchart TB
  header["form left | 25% | 50% | form right"]:::plain
  host["Host: | hostEdit"]:::primary
  port["Port: | portEdit"]:::success
  protocol["Protocol: | protocolCombo"]:::self
  header --> host --> port --> protocol

  classDef plain fill:#ffffff,stroke:#ffffff,color:#111827;
  classDef primary fill:#dbeafe,stroke:#2563eb,color:#111827;
  classDef success fill:#dcfce7,stroke:#16a34a,color:#111827;
  classDef self fill:#ede9fe,stroke:#7c3aed,color:#111827;
```

### examples/resizable_dialog

Arranges a list, a details pane, and buttons in a resizable dialog.

!mermaid{align=center scale=0.8}
```mermaid
flowchart TB
  header["form left | 35% | form right"]:::plain
  labels["Items | Details"]:::label
  content["list | detail"]:::primary
  buttons["OK | Cancel"]:::button
  header --> labels --> content --> buttons

  classDef plain fill:#ffffff,stroke:#ffffff,color:#111827;
  classDef label fill:#fef3c7,stroke:#d97706,color:#111827;
  classDef primary fill:#dbeafe,stroke:#2563eb,color:#111827;
  classDef button fill:#f8fafc,stroke:#64748b,color:#111827;
```

### examples/full_attachments

Demonstrates the additional features together.

!mermaid{align=center scale=0.8}
```mermaid
flowchart TB
  top["FORM<br/>left/top + right=50% &nbsp;&nbsp; | &nbsp;&nbsp; WIDGET<br/>uses default spacing"]:::top
  oppositeWidget["OPPOSITE_WIDGET<br/>aligned to first row"]:::label
  lower["OPPOSITE_FORM<br/>right from opposite left edge &nbsp;&nbsp; | &nbsp;&nbsp; SELF<br/>initial rectangle"]:::lower
  button["Bottom right"]:::button
  top --> oppositeWidget --> lower --> button

  classDef top fill:#d7ecff,stroke:#2563eb,color:#111827;
  classDef label fill:#fff0c9,stroke:#d97706,color:#111827;
  classDef lower fill:#ffd9d6,stroke:#dc2626,color:#111827;
  classDef button fill:#f8fafc,stroke:#64748b,color:#111827;
```

- `attachOppositeForm()`
- `attachSelf()`
- `setRubberPositioning(true)`
- `setHorizontalSpacing()`
- `setVerticalSpacing()`
- `attachWidget(target)` with the offset omitted

## Caveats

- Avoid attachments that create circular dependencies. The layout resolves constraints in multiple passes, but circular constraints can lead to unintended placements.
- `attachSelf()` uses the widget's `geometry()` from before the layout began managing it. To set the initial position, call `setGeometry()` before `addWidget()`.
- Because `attachOppositeForm()` uses the opposite edge of the form as its reference, the sign of the offset can place the attached edge outside the form.
