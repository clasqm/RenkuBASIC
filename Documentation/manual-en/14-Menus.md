# 14\. Menus

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](./index.html)

---------------------------------------------------------------

A window can carry a menu bar. Menus are built item by item: the first `menu`
call creates the bar, further calls add items to the same or a new menu, and
each item sends a message when it is chosen.

## menu

`menu head$, item$, shortcut$, view$` adds `item$` to the menu `head$` on `view$`
. An item of `"--"` is a separator line. The shortcut is a letter, optionally
preceded by `S` (Shift), `C` (Control) or `O` (Option); the command key (usually
Alt) is always part of it. `"Q"` is Alt-Q and `"SQ"` is Shift-Alt-Q. The
combinations `"SO"`, `"SC"` and `"SCO"` are not supported.

A chosen item sends `view$:head$:item$`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
menu "File", "About...", "", "Main"
menu "File", "--", "", "Main"
menu "File", "Quit", "Q", "Main"
if (message$ = "Main:File:Quit|") print "quit chosen"
```
![menu](../manual-images/14.0.png)

This really, really is not the place to reinvent the wheel. Use the
conventional menu heads (`File`, `Edit`, `View`, `Help`) and the usual
shortcuts: Alt-N new, Alt-O open, Alt-S save, Alt-W close, Alt-Q quit, Alt-Z
undo, Alt-X cut, Alt-C copy, Alt-V paste, Alt-A select all, Alt-F find, Alt-G
find again, Alt-H help and Alt-P print. An item that opens a dialog ends in
three dots; an item that acts at once does not. The rest of your program can be
as ground-breaking and avant-garde as you like, but let the user have their
conventional menu system.

## menu set

`menu set head$, radio, view$` puts a whole menu into radio mode, in which only
one item stays marked. `menu set head$, item$, option$, view$` changes one item: `
"Disable"`, `"Enable"`, `"Mark"` or `"Plain"`.

```basic
menu "Tools", "Grid", "", "Main"
menu "Tools", "Rulers", "", "Main"
menu set "Tools", "Grid", "mark", "Main"
menu set "Tools", "Rulers", "disable", "Main"
```
In radio mode you must mark the first item yourself; the user's choices then
replace the mark.

```basic
menu set "Tools", true, "Main"
```
## submenu

`submenu head$, item$, subitem$, shortcut$, view$` adds `subitem$` under `item$`
in the menu `head$`, creating any missing level. `"--"` makes a separator. A
chosen subitem sends `view$:head$:item$:subitem$`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
submenu "File", "Alerts", "Info...", "", "Main"
submenu "File", "Alerts", "Warning...", "", "Main"
if (message$ = "Main:File:Alerts:Info...|") print "info chosen"
```
## ![submenu](../manual-images/14.1.png)

**submenu set**

`submenu set head$, item$, radio, view$` makes the submenu a radio group; ```
submenu set head``$, item$``, subitem``$, option$``, view$``` disables, enables,
marks or unmarks one entry.

```basic
submenu set "File", "Alerts", true, "Main"
submenu set "File", "Alerts", "Warning...", "disable", "Main"
```
## subsubmenu

`subsubmenu head$, item$, subitem$, subsubitem$, shortcut$, view$` adds a third
level. A chosen entry sends `view$:head$:item$:subitem$:subsubitem$`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
subsubmenu "File", "Alerts", "Types", "Info...", "", "Main"
if (message$ = "Main:File:Alerts:Types:Info...|") print "info chosen"
```
## ![subsubmenu](../manual-images/14.2.png)

Subsubmenu is a relatively recent member of the family. You may want to use it
sparingly.

**subsubmenu set**

`subsubmenu set head$, item$, subitem$, radio, view$` puts the third level in
radio mode; the six-argument form changes one entry:

```basic
subsubmenu set "File", "Alerts", "Types", true, "Main"
subsubmenu set "File", "Alerts", "Types", "Info...", "mark", "Main"
```
## Shortcuts and localization

Shortcuts shown in menus are the discoverable kind: the user sees them and does
not have to remember them. `shortcut` (see [chapter 10](10-Windows.html#shortcut)
) is for key combinations without a menu item.

When `localize` is active (see 
[chapter 8](08-System_interactions.html#localization)), menu messages arrive
translated. Compare them with `translate$()` so the program works in every
language:

```basic
localize
window open 100, 100 to 300, 200, "Main", "Main"
menu "File", "Quit", "Q", "Main"
if (message$ = translate$("Main:File:Quit") + "|") print "quit"
```
Undiscoverable shortcuts can be a UI nightmare. If you must use them, take
extra care to write good documentation.

**popupmenu**

`popupmenu x, y, items$, view$` opens a menu at a position and waits for a
choice. Items are separated by `|`, and `\--` makes a separator. The function
returns the chosen item or `""` if the user clicked elsewhere. Submenus, radio
mode and marks are not available in a popup menu.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
button 10, 10 to 100, 30, "Popup", "Popup", "Main"
do
    if (instr(message$, "Popup")) chosen$ = popupmenu 10, 31, "About...|--|Quit", "Main"
    print chosen$
loop
```
Give the user a hint that a popup menu exists, for example a small arrow on the
button that opens it or, as in this example, an actual button..

![popup](../manual-images/14.3.png)

---------------------------------------------------------------
[Return to Index](./index.html)


