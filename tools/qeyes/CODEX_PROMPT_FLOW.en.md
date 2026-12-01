# Codex Prompt Flow

## 1. Initial Prompt

```text
Use Qt to build a version of xeyes, the well-known X Window System application.
```

## 2. Specify the Window Behavior

```text
Make the window frameless, give it a transparent background, and keep it on top of other windows.
Let users move it by dragging with the left mouse button and quit by double-clicking with the left mouse button.
```

## 3. If the Build Fails

```text
Keep going until the build succeeds with cmake.
If you encounter build errors, fix them as you go.
```

## 4. If You Want to Launch the App and Verify Its Behavior

```text
Keep going until the app is ready to launch and verify.
I want to check that it displays correctly, the eyes follow the mouse pointer, dragging with the left mouse button moves the window, and double-clicking with the left mouse button quits the app.
```

## 5. If the Design Is Off Target

```text
Even if the design is off target, finish a working implementation first.
Then, if needed, display a screenshot of xeyes to check its appearance and adjust the design based on the differences.
```

## 6. If the Design Still Looks Wrong

```text
If the design still looks wrong, make these changes:
1. Make the eyes taller.
2. Make the outlines thicker.
3. Leave more white space around the pupils.
4. Keep the pupils from extending beyond the whites of the eyes.
5. Revisit the spacing between the two eyes so they sit at a comfortable distance apart.

Screenshots are a good way to communicate design requirements.
For example, show a screenshot of xeyes and ask for the design to match it more closely.
I found that showing a screenshot of xeyes with the initial prompt made my intent clearer.
```

## 7. Making the Colors Configurable

```text
Next, let users change the colors of the eyes.
Make both the existing color settings and any color settings added for this change configurable.
Let users configure the colors in a dialog.
Open the color selection dialog on right-click.
```

## 8. Noticing the Added Irises

```text
I noticed that irises had been added, so I asked why.
The explanation made sense to me.
```

## 10. Color Settings Dialog Design

```text
When the user clicks a color, let them edit it in the color selection dialog.
On macOS, place the OK button on the right.
```
