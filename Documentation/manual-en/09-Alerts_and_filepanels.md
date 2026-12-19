# 9\. Alerts and file panels

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](./index.html)

---------------------------------------------------------------


Two commands put a standard RenkuOS window on the screen without any window
management of your own: `alert` and `filepanel`.

## alert

`alert text$, button$, type$` shows a message with one button and waits until it
is dismissed. The type chooses the icon on the left: `"none"`, `"info"`, `"idea"`
, `"warning"` or `"stop"`.

```basic
alert "All your base are belong to us.", "Ok", "warning"
```
The second form shows up to three buttons and returns the number of the button
that was pressed, counting from the left. Pass `""` for a button that should not
appear; the rightmost button always has the focus.

```basic
choice = alert "Save before quitting?", "Save", "Discard", "Cancel", "info"
print "You chose button ", choice
```
![alert](../manual-images/9.0.png)

Use `warning` and `stop` for things that may go wrong and already went wrong,
put the harmless choice (Cancel) in the focused rightmost button, and write
whole sentences with short, capitalised button labels.

## filepanel

`filepanel mode$, title$, directory$` opens the standard RenkuOS file chooser
and returns the chosen path, or `""` if the user cancelled. It does not open,
read or save anything itself.

The mode decides what can be chosen:


|Mode                     |Allows                                                                   |
|---|---|
|`"load-file"`            |selecting a file                                                         |
|`"load-directory"`       |selecting a directory                                                    |
|`"load-file-and-directory"`|selecting either                                                         |
|`"save-file"`            |selecting an existing file or typing a new name (asks before overwriting)|

The third argument is the directory the panel starts in; an invalid directory
falls back to `/boot/home`. For `"save-file"` a fourth argument may give a
suggested file name, and an empty fourth argument is required for the load
modes so that localization works.

```basic
file$ = filepanel "load-file", "Open File", "/boot/home", ""
if (file$ <> "") print "You chose ", file$
file$ = filepanel "save-file", "Save File", "/boot/home", "untitled.txt"
```
![filepanel](../manual-images/9.1.png)

The calls block until the user is done. Put them in the message loop of a
window, where a button press asks for the file:

```basic
window open 100,100 to 300,200, "Panel", "Panel"
button 10,10 to 190,30, "Open", "Open a file...", "Panel"
while (not quitting)
    if (instr(message$, "Open")) file$ = filepanel "load-file", "Open", "", ""
    if (instr(message$, "_QuitRequested")) quitting = true
wend
```

## notify

`notify text$` sends a notification through the RenkuOS notification server.
Notifications disappear after ten seconds or when clicked. Without text, or if
the notification could not be sent, `notify` returns 1; on success it returns
0. Both `notify "..."` and `x = notify "..."` are valid.

```basic
x = notify "The download has finished."
```
---------------------------------------------------------------

[Return to Index](./index.html)


