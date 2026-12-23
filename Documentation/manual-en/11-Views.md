# 11\. Views and drawing

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](./index.html)

---------------------------------------------------------------

Views divide a window into areas. Each view has an id, its own coordinate
system starting at 0,0 in its top left corner, and can hold drawings, widgets
and further views. The window itself is a view, and many simple programs get
away with drawing widgets directly on the window. but there are advantages to
using views as an intermediary structure. You can destroy a view, with all its
widgets, when you no longer need it.

## view

`view x1, y1 to x2, y2, id$, parent$` creates a plain view inside `parent$`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
view 10, 10 to 190, 180, "Area", "Main"
draw set "bgcolor", 220, 220, 255, "Area"
```
This is the most basic kind of view - it gives no visual indication that it
exists.

**view get**

`view get id$, option$` returns a property: `"Position-X"`, `"Position-Y"`, `
"Width"`, `"Height"`, `"Exists"` or `"Focused"`. The last two return 1 or 0.

```basic
print view get "Area", "Width"
print view get "Area", "Focused"
```
### view remove

`view remove id$` deletes a view and everything in it. The window itself cannot
be removed this way; use `window close`. Removing views while menus or dropboxes
exist elsewhere can clear their internal information, and a view that carries a
menu shortcut must never be removed. Unlike a window id$, a view id$ can be re-used after
removal.

```basic
view 10, 10 to 100, 100, "Temp", "Main"
view remove "Temp"
```
### view dropzone

`view dropzone id$` makes a view accept files dropped on it. The dropped paths
arrive as a message, in reverse order when several files are dropped.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
view 10, 10 to 190, 190, "Drop", "Main"
view dropzone "Drop"
if (instr(message$, "Drop")) print "a file was dropped on Drop"
```
### view scale

`view scale id$, option$, factor` scales a view and everything drawn in it. The
factor 1.0 is the normal size.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
view 10, 10 to 190, 180, "Area", "Main"
draw rect 0, 0 to 100, 100, "Area"
view scale "Area", "Scale", 0.5
```
### view replicant

`view replicant id$` makes the view `id$` a replicant container. A replicant can
then be dragged onto the view. The replicant stays inside the bounds of the
view. The view must already exist.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
view 10, 10 to 190, 190, "Shelf", "Main"
view replicant "Shelf"
```



## boxview

`boxview x1, y1 to x2, y2, id$, label$, lineType, parent$` creates a view with a
labelled border. Line type 0 is no border, 1 a simple line and 2 a fancy line.
If the label is empty, no label is shown. The usable area of the boxview starts
a little inside its frame so that drawing cannot cover the border, and children
use coordinates relative to that inner area.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
boxview 10, 10 to 190, 190, "Box", "Options", 0, "Main"
```
### boxview set

`boxview set id$, option$, value$` changes the `"Label"` or the `"Line"` type.

```basic
boxview set "Box", "Label", "Settings"
boxview set "Box", "Line", "1"
```
![boxview](../manual-images/11.0.png)

A boxview is removed with `view remove`.

## canvas

`canvas x1, y1 to x2, y2, id$, parent$` is a view that draws into a bitmap, so
it never flickers and needs no `draw flush`. It has a fixed size, cannot be
resized, and starts white, with black as the default drawing colour. `draw flush`
cannot clear a canvas: the drawing goes straight into the bitmap, so there is
no queue to clear.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
canvas 10, 10 to 190, 190, "Pad", "Main"
draw circle 90, 90, 60, "Pad"
```
![canvas](../manual-images/11.14.png)

**layout**

`layout layout$, view$` sets the resize behaviour of widgets created after this
command on the view's window; drawings are not affected.

- `"Standard"`: widgets follow the bottom and right edges, except listboxes and
  text edits, which follow all sides;
- `"All"`: follow all sides and resize;
- `"None"`: follow the top and left edges;
- a combination of a horizontal and a vertical part, in that order: `"Left"`, `
  "Right"`, `"Left, Right"`, `"H-Center"`, and `"Top"`, `"Bottom"`, `"Top,
  Bottom"`, `"V-Center"`, e.g. `"Right, Top"`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
layout "All", "Main"
button 10, 10 to 100, 40, "Ok", "Ok", "Main"
```
## Scrollbars

`scrollbar id$, type, view$` makes a view scrollable. `scrollbar get` returns
the position, and `scrollbar set` changes border, position, range and step sizes.

```basic
window open 100, 100 to 300, 300, "MainWindow", "Main"
view 0,0 to 185,200, "Main", "MainWindow"
scrollbar "Box", 1, "Main"
print scrollbar get "Box", "Vertical"
```
![A view with a scrollbar](../manual-images/11.1.png)

As you can see from the above example, your view needs to leave some space
(about 15 pixels) for the scrollbar - it is stuck on the side (or bottom)
rather than part of the view itself

`scrollbar set` accepts a border option (`"no-border"`, `"plain-border"`, `
"fancy-border"`) or one of the options `"Vertical Position"`, `"Horizontal
Position"`, `"Vertical Range"` with a minimum and maximum, `"Horizontal Range"`, `
"Vertical Steps"` and `"Horizontal Steps"` with small and big steps. The
defaults are position 0, range 1000 and steps 1 and 10.

```basic
scrollbar set "Box", "plain-border"
scrollbar set "Box", "Vertical Range", 0, 500
scrollbar set "Box", "Vertical Steps", 5, 50
```
Even though a window is a kind of view, you cannot add a scrollbar directly to
a window.

Consider carefully if you really want to scroll your view. It is a tricky thing
to get right and you may end up with a scrollbar in the middle of a window
after the user resizes it. If your window is not big enough for all your
widgets, perhaps you should split it into a tabbed view (see below). Many
widgets also have scrollbars of their own.

## Split views

`splitview x1, y1 to x2, y2, id$, vertical, normalStyle, parent$` creates two
views, `id$1` and `id$2`, separated by a draggable divider. `vertical` chooses a
vertical divider (side by side), `normalStyle` a thick divider.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
splitview 10, 10 to 390, 290, "Split", true, true, "Main"
draw set "bgcolor", 220, 220, 255, "Split1"
draw set "bgcolor", 255, 240, 220, "Split2"
```
![splitview](../manual-images/11.2.png)

`splitview get id$, "Divider"` returns the divider position; ```splitview set
id``$, "Divider", position``` moves it, and ```splitview set id$``,
"MinimumSizes", a, b``` limits how far it can move.

```basic
splitview set "Split", "Divider", 100
print splitview get "Split", "Divider"
```
## Stack views

`stackview x1, y1 to x2, y2, id$, count, parent$` creates `count` views on top
of each other, named `id$1`, `id$2` and so on. Only one is visible.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
stackview 10, 10 to 390, 290, "Stack", 3, "Main"
draw set "bgcolor", 255, 200, 200, "Stack1"
draw text 20, 40, "first", "Stack1"
```
![stackview](../manual-images/11.3.png)

`stackview set id$, n` shows view `n`; `stackview get id$` returns the number of
the visible view, counting from 1.

```basic
stackview set "Stack", 2
print stackview get "Stack"
```
## Tab views

`tabview x1, y1 to x2, y2, id$, position$, parent$` creates a tabbed view; the
tabs may be at `"top"`, `"bottom"`, `"left"` or `"right"`. Add tabs with `
tabview add id`$, tabName$`````, which also creates a view````id$1`, `id$2`,
... for the contents of each tab.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
tabview 10, 10 to 390, 290, "Tabs", "top", "Main"
tabview add "Tabs", "First"
tabview add "Tabs", "Second"
draw text 20, 40, "content", "Tabs1"
```
![tabview](../manual-images/11.4.png)

`tabview set id$, n` selects a tab, `tabview get id$` returns the current one.

```basic
tabview set "Tabs", 2
print tabview get "Tabs"
```
## Drawing

All draw commands take a target at the end: a view, a canvas or a bitmap. The
coordinates are relative to the target.

### draw set

`draw set` changes colours, transparency, the fill style and the font.

Colours are `"bgcolor"`, `"lowcolor"` and `"highcolor"`, each followed by red,
green and blue values from 0 to 255:

```basic
window open 100, 100 to 300, 300, "Main", "Main"
draw set "bgcolor", 0, 0, 100, "Main"
draw set "highcolor", 255, 255, 0, "Main"
draw text 20, 80, "yellow on blue", "Main"
```
`draw set alpha, n` (0 transparent to 255 opaque) affects the drawing
primitives, not images; transparent drawing does not print correctly.

`draw set stroke, pattern$, target$` chooses outline (`true`) or fill (`false`)
and one of the patterns `"HighSolidFill"`, `"LowSolidFill"`, `"CheckeredFill"`,
or a custom 8×8 pattern of eight ASCII characters.

`draw set font$, target$` sets the drawing font, either `"Family, Style, Size,
Option, Rotation, Shear"` (option one of `bold`, `italic`, `outlined`, `
underscore`, `strikeout`, `regular`; rotation in degrees; shear 45 to 135) or a
system font shortcut:

- `"system-plain"`, `"system-bold"`, `"system-fixed"`
- `"system-italic"`, `"system-underline"`, `"system-strikeout"`
- `"system-plain-double"`, `"system-bold-double"`, `"system-fixed-double"`
- `"system-italic-double"`, `"system-underline-double"`,
  `"system-strikeout-double"`

The italic, underline and strikeout shortcuts use the plain system font with
that style. The `-double` shortcuts use twice the size of their base font. The
same shortcuts also work with `textedit set` for the font of a text edit.

```basic
draw set "bgcolor", 0, 0, 100, "Main"
draw set "lowcolor", 0, 0, 100, "Main"
draw set "highcolor", 255, 255, 0, "Main"
draw set "Zurich, Roman, 25", "Main"
draw text 20, 80, "RenkuBASIC", "Main"
```
### draw dot

`draw dot x, y, target$` draws one pixel.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
for i = 0 to 280
    draw dot i, 100 + 50 * sin(i / 20), "Main"
next i
```
![draw dot](../manual-images/11.5.png)

### draw line

`draw line x1, y1 to x2, y2, target$` draws a straight line.

```
window open 100, 100 to 400, 300, "Main", "Main"
draw line 10, 10 to 280, 180, "Main"
```
![draw line](../manual-images/11.6.png)

### draw rect and draw roundrect

`draw rect x1, y1 to x2, y2, target$` draws a rectangle. `draw roundrect x1, y1
to x2, y2, rx, ry, target$` rounds its corners.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw rect 10, 10 to 100, 60, "Main"
draw roundrect 120, 10 to 220, 60, 10, 10, "Main"
```
![draw rect](../manual-images/11.7.png)

### draw circle and draw ellipse

`draw circle x, y, radius, target$` draws a circle around `(x, y)`. `draw
ellipse x, y, radiusX, radiusY, target$` draws an ellipse.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw circle 80, 100, 50, "Main"
draw ellipse 200, 100, 60, 30, "Main"
```
![draw circle](../manual-images/11.8.png)

### **draw arc**

`draw arc x, y, rx, ry, startAngle, span, target$` draws part of an ellipse.
Angles are in degrees, counterclockwise, with 0 at the right.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw arc 140, 100, 80, 80, 270, 90, "Main"
```
![draw arc](../manual-images/11.9.png)

### draw curve

`draw curve x1, y1, x2, y2, x3, y3, x4, y4, target$` draws a Bézier curve
through four control points.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw curve 10, 150, 75, 60, 150, 20, 250, 140, "Main"
```
![draw curve](../manual-images/11.10.png)

### draw triangle and draw polygon

`draw triangle x1, y1, x2, y2, x3, y3, target$` draws a triangle. `draw polygon
x1, y1, x2, y2, x3, y3, x4, y4, target$` draws a polygon of up to four points
(unused points are given as 0, 0).

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw triangle 40, 60, 80, 20, 120, 60, "Main"
draw polygon 150, 60, 190, 20, 230, 60, 190, 100, "Main"
```
![draw triangle](../manual-images/11.11.png)

### draw text

`draw text x, y, text$, target$` draws text with its left baseline at `(x, y)`.
Text is anti-aliased with the lowcolor, so set the lowcolor to the background
colour for crisp text.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw set "bgcolor", 255, 200, 200, "Main"
draw set "lowcolor", 255, 200, 200, "Main"
draw set "highcolor", 0, 0, 0, "Main"
draw text 20, 50, "Drawn text", "Main"
```
![draw text](../manual-images/11.12.png)

### draw get and draw get$

`draw get "Text-Width", text$, target$` returns the width of a string in the
current font; `draw get "Max-Text-Height", target$` the maximum height of the
font, including the part below the baseline.

`draw get$ "FontFamily"` returns all font families, separated by `|`; `draw get$
family$` returns the styles available for a family.

```basic
w = draw get "Text-Width", "Hello", "Main"
h = draw get "Max-Text-Height", "Main"
print w, "x", h
```
### draw flush

`draw flush target$` clears everything drawn in a view. It does not work on
canvases or bitmaps, and does not affect widgets.

```basic
draw line 0, 0 to 100, 100, "Main"
draw flush "Main"
```
### draw image

`draw image x, y, file$, target$` loads an image file and draws it at its own
size; with `to x2, y2` it is scaled to fit that rectangle. A coordinate of -1
keeps the aspect ratio, and -1 for both coordinates means no scaling at all.

The function returns 0 on success, 1 if the file was not found, 2 if the system
has no translator for the format, 3 if translation failed, and 4 if the bitmap
could not be detached.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
err = draw image 10, 10 to 290,190, "engl_003.jpg", "Main"
if (err) print "could not load the picture: ", err
```
![draw image](../manual-images/11.13.png)

### draw bitmap

`draw bitmap x, y, bitmap$, mode$, target$` draws a bitmap. `mode$` is `"Copy"`,
which ignores transparency, or `"Alpha"`, which respects it. The form with `to
x2, y2` scales the bitmap, with the same -1 rules as `draw image`.

```basic
draw bitmap 10, 10, "Picture", "Alpha", "Main"
```
Bitmaps themselves are made and filled in 
[chapter 15](15-Media_handling.html#bitmaps).

---------------------------------------------------------------

[Return to Index](./index.html)

