# 10\. Windows

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](./index.html)

---------------------------------------------------------------

A RenkuBASIC program with a graphical interface opens one or more windows, puts
widgets and drawings in them, and then reads messages in a loop.

## window open

`window open x1, y1 to x2, y2, id$, title$` opens a window at screen coordinates `
(x1, y1)` with its lower right corner at `(x2, y2)`. `id$` names the window for
every later command; the window is also a view and can be drawn on or filled
with widgets. `title$` is the text in the tab and may be empty.

```basic
window open 100, 100 to 400, 300, "Main", "My first window"
sleep 10
window close "Main"
```
![My first window](../manual-images/10.0.png)

Nothing is shown until the program gives the window a chance to draw. Calling 
`message$` does that (see below); a `sleep` command works too.

If a window has a lot to draw at startup, you can open it off screen with
negative coordinates, fill it in, and then move it into place with `window set
..., "MoveTo", x, y`.

## window close

`window close id$` closes a window and deletes everything in it: widgets, views
and drawings. Their ids are invalid afterwards and using them is an error, so
also remove them from your bookkeeping.

```basic
window open 300, 300 to 500, 420, "Small", "Small"
window close "Small"
```
## window count

`window count` returns the number of open windows of your application.

```basic
window open 100, 100 to 200, 200, "One", "One"
window open 300, 100 to 400, 200, "Two", "Two"
print window count
```
Prints `2`.

## window get

`window get id$, option$` returns one property of a window. The options are:


|Option                           |Returns                                 |
|---|---|
|`"Position-X"`, `"Position-Y"`   |upper left corner relative to the screen|
|`"Width"`, `"Height"`            |current size                            |
|`"Minimum-Width"`, `"Minimum-Height"`|smallest allowed size                   |
|`"Maximum-Width"`, `"Maximum-Height"`|largest allowed size                    |
|`"Exists"`                       |1 if the window exists, 0 if not        |
|`"Minimized-To-Deskbar"`         |1 if the window is minimised            |

```basic
window open 100, 100 to 300, 300, "Main", "Main"
print window get "Main", "Width"
print window get "Main", "Exists"
```
## window set

`window set id$, option$`, with optional numbers or a value, changes how a
window looks and behaves.

Options without arguments:


|Option                             |Effect                                       |
|---|---|
|`"Activate"`, `"Deactivate"`       |bring the window to the front or send it back|
|`"Minimize"`                       |minimise, or restore a minimised window      |
|`"Maximize"`                       |zoom the window                              |
|`"Enable-Updates"`, `"Disable-Updates"`|turn drawing updates on or off               |

Options with `x, y`: `"ResizeTo"`, `"MoveTo"`, `"MinimumTo"`, `"MaximumTo"`.

```basic
window set "Main", "MinimumTo", 200, 150
window set "Main", "MoveTo", 50, 50
```
Options with a string value:

- `"Look"`: `"Document"`, `"Titled"` (default), `"Floating"`, `"Modal"`, `
  "Bordered"`, `"No-Border"`;
- `"Feel"`: `"Normal"` (default), `"Modal-App"`, `"Modal-All"`, `"Floating-App"`
  , `"Floating-All"`;
- `"Flags"`: any combination of `"Not-Closable"`, `"Not-Zoomable"`, `
  "Not-Minimizable"`, `"Not-H-Resizable"`, `"Not-V-Resizable"`, `"Not-Resizable"`
  , `"Accept-First-Click"`, or `"Reset"`;
- `"Workspace"`: `"Current"` (default) or `"All"`;
- `"Title"`: the new title.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
window set "Main", "Look", "Document"
window set "Main", "Flags", "Not-Resizable"
window set "Main", "Title", "Renamed"
```
A `"Modal-All"` window blocks the whole system; avoid it unless that is really
what the program needs.

## pcworkspaces

`pcworkspaces` returns the number of workspaces the system is configured for.

```basic
print "You have ", pcworkspaces, " workspaces"
```
## Messages

### message$

`message$` returns the messages that have arrived since the last call, as one
string with the parts separated by `|`. It never blocks; when nothing has
happened it returns `""`. The queue is emptied by the call, so a message is seen
once — store it or split it immediately.

Messages you should handle:


|Message                         |Meaning                                          |
|---|---|
|`_QuitRequested`                |the application was asked to quit                |
|`id$:_QuitRequested`            |the window's close button was pressed            |
|`id$:_Activated`, `id$:_Deactivated`|the window gained or lost focus                  |
|widget id and value             |a widget was used (see chapters 12 and 13)       |
|`_Scripting:...`                |a message from another program (see `message send`)|

This is the recommended loop: split the whole string into tokens and deal with
each part.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
dim m$(8)
while (not quitting)
    for i = 1 to token(message$, m$(), "|")
        if (m$(i) = "Main:_QuitRequested" or m$(i) = "_QuitRequested") quitting = true
    next i
wend
window close "Main"
```
`message$` also gives windows and widgets the time they need to draw, so a
drawing program should call it regularly even when it does not care about the
messages.

### message send

`message send signature$, text$` sends a message to another RenkuBASIC program,
which receives it as `_Scripting:text$`. It returns 0 on success, or 1 if the
program was not found, 2 if its queue is full, 3 on a timeout and 4 for other
errors.

```basic
r = message send "application/x-vnd.myapp", "hello"
print "result: ", r
```
A program's signature is `application/x-vnd.renkubasic-app` unless a comment
near the top of the file (the first kilobyte) sets one. The comment must start
with `#` as the first character of the line, or with `//`, and the word `
mimetype` is found whatever its case:

```basic
#mimetype "application/x-vnd.Pong.yab"
// mimetype "application/x-vnd.myapp"
```
Two applications cannot share a signature, so only one program at a time can
run with the default. Give every program a signature of its own as soon as it
has to run next to another one: the classic Ping and Pong pair of demo programs
does this by giving `Pong.yab` the signature `application/x-vnd.Pong.yab` and
sending to it from `Ping.yab`.

```basic
#mimetype "application/x-vnd.Pong.yab"
window open 400, 100 to 600, 300, "Pong", "Pong"
while (not quitting)
    m$ = message$
    if (instr(m$, "_Scripting")) print "got ", m$
    if (instr(m$, "Quit")) quitting = true
wend
window close "Pong"
```
## Mouse

### ismousein()

`ismousein(view$)` returns 1 while the mouse pointer is over the named view,
even if its window is not active.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
print ismousein("Main")
```
### mouse message$()

`mouse message$(view$)` returns `"x:y:left:middle:right"` with coordinates
relative to the view and 1 or 0 for each button.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
dim p$(5)
token(mouse message$("Main"), p$(), ":")
print "mouse at ", p$(1), ",", p$(2)
```
### mouse message$

`mouse message$` without a view returns the same information preceded by the
name of the view the pointer is over: `"view:x:y:left:middle:right"`.

```basic
print mouse message$
```
### mouse set

`mouse set option$` changes the pointer. `"Hide"` hides it, `"Show"` brings it
back, `"Obscure"` hides it until it is moved, and the options `"CROSSHAIR"`, `
"CROSSHAIR2"`, `"FACE"`, `"CLOCK1"` to `"CLOCK6"` and `"WAIT"` change its shape.

```basic
mouse set "Hide"
sleep 2
mouse set "Show"
```
## Keyboard

### keyboard message$()

`keyboard message$(view$)` returns the key that was pressed while the view had
the focus, or `""`. Ordinary keys return themselves, function keys return `f1`
to `f24`, and the special keys return `enter`, `backspace`, `del`, `esc`, `pageup`
, `pagedown` and `tab`. Give the view the focus first, so that text widgets are
not disturbed.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
option set "Main", "Focus", true
print keyboard message$("Main")
```
### shortcut

`shortcut view$, keys$, message$` sends a message whenever a key combination is
pressed while the view has the focus. The last letter is the key; `S`, `C` and `O`
before it add Shift, Control and Option. The command key (Alt, or Control if
the user swapped them) is always included. `"B"` is Alt-B, `"SQ"` is Shift-Alt-Q.

```basic
window open 100, 100 to 300, 200, "Main", "Main"
shortcut "Main", "B", "About"
option set "Main", "Focus", true
if (instr(message$, "About")) alert "About this program", "Ok", "info"
```
Alt-X, Alt-C, Alt-V and Alt-A are the system's own cut, copy, paste and select
all shortcuts, and Alt-W and Alt-Q close the window and quit the program. Do not
give these combinations another meaning: `shortcut` is for keys the system does
not already use. For the standard operations, use menu items with the
conventional shortcuts (see
[chapter 14](14-Menus.html#shortcuts-and-localization)), because the user can see
them.

---------------------------------------------------------------

[Return to Index](./index.html)


