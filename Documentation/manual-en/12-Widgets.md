# 12\. Widgets

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](./index.html)

---------------------------------------------------------------


Widgets are the controls inside a window: buttons, checkboxes, sliders and so
on. Each widget is created with its coordinates, an id and the id of the view
it lives on, and each sends messages that carry its id.

## How widgets talk to your program

A widget reports use by sending a message containing its id, and the message
loop (see [chapter 10](10-Windows.html#messages)) picks it up:

```basic
window open 100, 100 to 300, 200, "Main", "Main"
button 20, 40 to 180, 60, "MyButton", "Hello", "Main"
while (not quitting)
    m$ = message$
    if (m$ = "MyButton|") alert "You pressed the button", "Ok", "info"
    if (instr(m$, "_QuitRequested")) quitting = true
wend
window close "Main"
```
Messages end with `|` and several may arrive together, so the recommended loop
splits the string with `token()` (see [chapter 10](10-Windows.html#messages)).
The exact message of each widget is given with the widget below.

Widgets cannot be placed on a canvas, only on windows and views.

## Buttons

### button

`button x1, y1 to x2, y2, id$, label$, view$` creates a push button that sends
its id when pressed.

```basic
window open 100, 100 to 300, 200, "Main", "Main"
button 20, 40 to 180, 60, "Ok", "OK", "Main"
```
### ![button](../manual-images/12.0.png)

**button image**

Despite the name, this widget does not actually display a button. It displays
an image and makes it clickable. If you want it to look like a button, you need
to design the image that way.

`button image x, y, id$, pressed$, normal$, disabled$, view$` creates a button
whose faces are image files. The size of the first image is used for the
button. `disabled$` may be `""`. Relative paths may fail when the program is
started from Tracker, so prefer absolute paths.

```basic
button image 10, 10, "IconButton", "/boot/home/pressed.png", "/boot/home/normal.png", "", "Main"
```
## Checkboxes

### checkbox

`checkbox x, y, id$, label$, selected, view$` creates a checkbox that sends ```
id``$:ON``` and ```id$``:OFF```.

```basic
window open 100, 100 to 400, 200, "Main", "Main"
checkbox 10, 10, "Check", "Select me", false, "Main"
if (message$ = "Check:ON|") print "selected"
```
### ![checkbox](../manual-images/12.1.png)

**checkbox image**

```checkbox image x, y, id``$, on$``, off``$, disabledOn$``, disabledOff$,
selected, view$``` uses images instead of a box and a label. The last two may be `
""`.

```basic
checkbox image 10, 10, "Check", "on.png", "off.png", "", "", false, "Main"
```
### checkbox set

`checkbox set id$, selected` selects or deselects a checkbox from code.

```basic
checkbox set "Check", true
```
## Radio buttons

### radiobutton

`radiobutton x, y, id$, label$, activated, view$` creates a radio button. All
radio buttons on one view form a group, of which the user can select only one.
Each sends its own id.

```basic
window open 100, 100 to 200, 200, "Main", "Main"
radiobutton 10, 10, "Radio1", "Classic", true, "Main"
radiobutton 10, 30, "Radio2", "Jazz", false, "Main"
```
### ![radiobutton](../manual-images/12.3.png)

**radiobutton set**

`radiobutton set id$, activated` selects or deselects a radio button from code.
Code can select several at once, which is rarely useful.

```basic
radiobutton set "Radio2", true
```
## Sliders

### slider

`slider x1, y1 to x2, y2, id$, label$, min, max, view$` creates a horizontal
slider; an option string `"block, vertical"` or `"triangle, horizontal"` (and so
on) changes its shape and direction.

```basic
window open 100, 100 to 300, 160, "Main", "Main"
slider 10, 10 to 190, 60, "Level", "Volume", 0, 10, "Main"
```
![slider](../manual-images/12.4.png)

Keep the label short: a long label makes the slider widen to fit it.

### slider get

`slider get id$` returns the current value.

```basic
print slider get "Level"
```
### slider set

`slider set id$, value` moves the slider. `slider set id$, location$, count`
adds hash marks, where location is `"none"`, `"bottom"`, `"top"` or `"both"` (`
"left"`, `"right"` for vertical sliders).

```basic
slider set "Level", 5
slider set "Level", "both", 5
```
### slider label

`slider label id$, start$, end$` labels the two ends of the slider.

```basic
slider label "Level", "quiet", "loud"
```
### slider color

`slider color id$, part$, r, g, b` colours the `"barcolor"` (the filled part) or
the `"fillcolor"` (the rest).

```basic
slider color "Level", "barcolor", 0, 128, 255
```
## Spin controls

### spincontrol

`spincontrol x, y, id$, label$, min, max, step, view$` creates a number field
with up and down arrows.

```basic
window open 100, 100 to 300, 160, "Main", "Main"
spincontrol 10, 10, "Spin", "Count", 0, 100, 5, "Main"
```
### ![spin control](../manual-images/12.5.png)

**spincontrol get and spincontrol set**

`spincontrol get id$` returns the current value; `spincontrol set id$, value`
sets it.

```basic
spincontrol set "Spin", 25
print spincontrol get "Spin"
```
## Status bars

### statusbar

`statusbar x1, y1 to x2, y2, id$, left$, right$, view$` creates a progress bar
with a label at each end.

```basic
window open 100, 100 to 300, 150, "Main", "Main"
statusbar 10, 10 to 190, 40, "Bar", "Start", "End", "Main"
statusbar set "Bar", "Start", "End", 40
```
### ![status bar](../manual-images/12.6.png)

**statusbar set**

`statusbar set id$, left$, right$, value` fills the bar to `value`, which runs
from 0 to 100. `statusbar set id$, r, g, b` colours it.

```basic
statusbar set "Bar", "half way", "done", 50
statusbar set "Bar", 0, 160, 0
```
## Static text

### text

`text x, y, id$, text$, view$` places a text label. With a second pair of
coordinates the label can be aligned within that area. Unlike `draw text`, `text`
never flickers, can change its contents, and its y coordinate is the top of the
text, not the baseline.

```basic
window open 100, 100 to 300, 160, "Main", "Main"
text 10, 10, "Label", "Hello World", "Main"
```
### ![text](../manual-images/12.7.png)

**text set**

`text set id$, alignment$` aligns a label inside the area given when it was
created: `"Align-Left"`, `"Align-Center"` or `"Align-Right"`.

```basic
text 10, 20 to 190, 40, "Label", "Centred", "Main"
text set "Label", "Align-Center"
```
## Text controls

### textcontrol

`textcontrol x1, y1 to x2, y2, id$, label$, text$, view$` creates a one-line
text entry field. It sends `id$:text` when the user presses Return.

```basic
window open 100, 100 to 400, 160, "Main", "Main"
textcontrol 10, 10 to 190, 35, "Name", "Name:", "", "Main"
if (instr(message$, "Name")) print textcontrol get$ "Name"
```
### ![textcontrol](../manual-images/12.8.png)

**textcontrol get$**

`textcontrol get$ id$` returns the text, even if Return was not pressed.

```basic
print textcontrol get$ "Name"
```
### textcontrol clear

`textcontrol clear id$` empties the field.

```basic
textcontrol clear "Name"
```
### textcontrol set

`textcontrol set id$, block$` hides typing with `*` (`true`) or shows it (`false`
). `textcontrol set id$, text$` replaces the text. `textcontrol set id$,
option$, value$` sets `"align"` (`left`, `center`, `right`), `"exclude"` or `
"include"` (allowed characters), `"length"` (maximum number of characters), `
"type"` (`"number"` allows digits and a full stop, `"alphanumeric"` everything), `
"focus"` (`true`/`false`) and `"cursor"` (a position, which also gives the field
the focus).

```basic
textcontrol set "Name", true
textcontrol set "Name", "length", "20"
textcontrol set "Name", "type", "number"
```
## Text editors

### textedit

`textedit x1, y1 to x2, y2, id$, scrollbarType, view$` creates a multi-line
editor. Scrollbar type 0 is none, 1 vertical, 2 horizontal, 3 both. It follows
all sides in the standard layout.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
textedit 10, 10 to 290, 190, "Edit", 3, "Main"
textedit add "Edit", "first line"
```
### ![textedit](../manual-images/12.9.png)

**textedit add**

`textedit add id$, text$` appends text. `textedit clear id$` removes all text.
Both work when the editor is not editable.

```basic
textedit add "Edit", "another line"
```
### textedit get$ and textedit get

`textedit get$ id$` returns the whole text; `textedit get$ id$, line` returns
one line. `textedit get id$, option$` returns numbers: `"countlines"`, `
"countphysicallines"`, `"currentline"`, `"textlength"`, `"cursor-position"`, `
"vertical-scrollbar"`, `"horizontal-scrollbar"` and `"hasChanged"`. The `
"Line-Width"` and `"Line-Height"` options take a line number.

`textedit get id$, "Find", text$` (or `"Case-Sensitive-Find"`) returns the
number of the line containing the text, or 0.

```basic
print textedit get$ "Edit"
print textedit get "Edit", "countlines"
```
### textedit set

With two arguments, `textedit set` performs editing commands: `"cut"`, `"copy"`, `
"paste"`, `"clear"`, `"select-all"` and `"undo"`.

With a true/false value it sets `"editable"`, `"wordwrap"`, `"autoindent"`, `
"changed"` (reset this after saving), `"has-autocompletion"`, `
"color-case-sensitive"` and `"focus"`.

With a number it sets `"autocomplete-start"` (characters before completion
starts), `"Cursor"` (offset), `"gotoline"`, `"select"` (line), `"tabwidth"` and `
"textwidth"` (both in pixels).

With a string it sets `"font"` (as in `draw set`), `"autocomplete"` (add a
word), `"align"` (`left`, `center`, `right`), or `"plain"`, `"fixed"` and `"bold"`
with a point size as the string.

```basic
textedit set "Edit", "editable", false
textedit set "Edit", "font", "system-fixed"
textedit set "Edit", "gotoline", 1
```
### textedit color

`textedit color id$, part$, r, g, b` sets `"bgcolor"`, `"textcolor"`, `"color1"`
to `"color4"` or `"char-color"`. ```textedit color id``$, part$``, command$```
adds a word to syntax highlighting; `"char-color"` highlights only its first
character.

```basic
textedit color "Edit", "color1", 0, 0, 200
textedit color "Edit", "color1", "print"
```
## Hyperlinks

### texturl

`texturl x, y, id$, label$, address$, view$` places a clickable link that
launches the system's handler for the address (web, e-mail or FTP) and offers a
context menu and dragging.

```basic
window open 100, 100 to 400, 160, "Main", "Main"
texturl 10, 10, "Link", "RenkuOS wiki", "https://wayofrenkuos.miraheze.org", "Main"
```
![hyperlink](../manual-images/12.10.png)

**texturl color**

`texturl color id$, part$, r, g, b` sets the `"Label"`, `"Click"` or `
"Mouse-over"` colour.

```basic
texturl color "Link", "Label", 0, 0, 200
```
## Colour picker

### colorcontrol

`colorcontrol x, y, id$, view$` creates the standard colour picker, 276 by 54
pixels. It sends no message; read it with `colorcontrol get` and set it with `
colorcontrol set`.

```basic
window open 100, 100 to 426, 176, "Main", "Main"
colorcontrol 10, 10, "Picker", "Main"
colorcontrol set "Picker", 255, 255, 255
print colorcontrol get "Picker", "red"
```
![colorcontrol](../manual-images/12.11.png)

`colorcontrol get id$, part$` returns `"red"`, `"green"` or `"blue"`, each 0 to
255.

## Calendar

### calendar

`calendar x, y, id$, format$, date$, view$` creates a date field with a
drop-down calendar. The format is `"DDMMYYYY"` or `"MMDDYYYY"` followed by `.`, `
/` or `\\\\-`, for example `"DDMMYYYY."`. An empty date means today. The
calendar sends no messages.

```basic
window open 100, 100 to 300, 200, "Main", "Main"
calendar 10, 10, "Cal", "DDMMYYYY.", "", "Main"
```
### ![calendar](../manual-images/12.12.png)

**calendar get$ and calendar set**

`calendar get$ id$` returns the selected date in the calendar's own format; `
calendar set id$, date$` sets it using the same format.

```basic
calendar set "Cal", "07.12.2026"
print calendar get$ "Cal"
```
## Options and tooltips

### option set

`option set id$, option$` and `option set id$, option$, value` adjust a control:


|Option       |Value      |Effect                                                |
|---|---|---|
|`"Auto-Resize"`|\-         |resize the view to its preferred size                 |
|`"Focus"`    |true/false |give or remove the keyboard focus                     |
|`"Enabled"`  |true/false |enable or disable a control                           |
|`"Label"`    |text       |change a control's label                              |
|`"Visible"`  |true/false |show or hide a control                                |
|`"Bgcolor"`  |colour name|change the background, e.g. `"B_PANEL_BACKGROUND_COLOR"`|

Controls here are checkboxes, radio buttons, sliders, text controls, buttons,
colour pickers, spin controls and calendars.

```basic
option set "Ok", "Enabled", false
option set "Ok", "Label", "Not now"
option set "Name", "Focus", true
```
### option color

`option color view$, "BGColor", r, g, b` sets the background of any view. Unlike `
draw set`, it changes the view itself and survives drawing.

```basic
option color "Main", "BGColor", 240, 240, 240
```
### tooltip

`tooltip id$, text$` shows a one-line hint when the mouse rests over a view or
widget; an empty text removes the tooltip.

```basic
tooltip "Ok", "Save the file and close the window"
```
### tooltip color

`tooltip color "bgcolor"|"textcolor", r, g, b` changes the colours of all
tooltips in the program.

```basic
tooltip color "bgcolor", 0, 0, 0
tooltip color "textcolor", 255, 255, 255
```
---------------------------------------------------------------
[Return to Index](./index.html)


