---
genpdf:
  format: book
  title: "Detailed Rendering and Behavior Design"
  date: 2026-04-16
---

# Detailed Rendering and Behavior Design

## Purpose

Define how `qeyes` draws its eyes, tracks the pointer, and redraws the display.

## Drawing Elements

Each eye consists of the following elements.

- Outline
- Sclera
- Iris
- Pupil

## 1. Drawing Structure

### Sclera

- Draw it as an ellipse
- Place two ellipses side by side, one on the left and one on the right

### Outline

- Draw it along the perimeter of the sclera ellipse

### Iris

- Place it inside the sclera
- Move it toward the pointer

### Pupil

- Draw it over the center of the iris
- Move it in the same direction as the iris

## 2. Layout Calculations

- Use the area inside the window rectangle after subtracting the inner margins
- Calculate the width, height, and spacing of the two eyes using ratios
- The window size determines the overall shape

## 3. Gaze Tracking

### Inputs

- The center position of each eye
- The global coordinates of the mouse pointer

### Processing

- Calculate the vector from the center of each eye toward the pointer
- Calculate the allowable movement range for the iris and pupil
- Normalize and limit the displacement to keep it within that range

### Constraints

- Keep the iris and pupil inside the sclera
- Keep them clear of the outline and inner margins
- Account for DPI differences when determining the margins

## 4. Redrawing

- Use a timer to call `update()` periodically
- Use an interval of about 16 ms, targeting roughly 60 fps

## 5. Transparent Background

- Clear the entire window to transparent before drawing
- Leave areas outside the eyes transparent

## 6. Color Settings

- Draw the outline, sclera, iris, and pupil using their configured colors
- Use the defaults when no color settings have been saved

## Future Enhancements

- Blinking animation
- Interpolation of gaze movement
- Proportion adjustments when resizing
- Theme switching
