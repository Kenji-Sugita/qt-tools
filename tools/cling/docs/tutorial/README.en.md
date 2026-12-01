# Working with the LCD slider example

Use `QObject::findChild()` to get the widgets and layout inside the window:

```cpp
auto w = new LCDNumber()
auto layout = w->findChild<QVBoxLayout*>()
auto lcd = w->findChild<QLCDNumber*>()
auto slider = w->findChild<QSlider*>()
```

Use the layout's `setContentsMargins()` to remove the space around it:

```cpp
layout->setContentsMargins(0, 0, 0, 0)
```
