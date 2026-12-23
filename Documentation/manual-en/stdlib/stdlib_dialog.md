# Dialog-related subroutines

**Display a variety of text-based widgets and obtain information from the user.**

These subroutines require the utility *dialog*. This is not part of the
default RenkuOS installation and must be installed with the command
`pkgman install dialog`
or set as a dependency in your app's `.PackageInfo.`
The subroutines will NOT check for the availability of `dialog`.

Unfortunately the RenkuOS version of dialog has a bug that creates a black line
just after the widget is drawn, and sometimes an extra white line too. 
The only way around this is to make the entire
widget fullscreen, which doesn't work for all of them. If you can live with that,
`dialog` is the fastest set of widgets to use (except for the ones in 
`stdlib_native`, nudge budge wink wink).

If you want to change the colors of `dialog widgets`, you will have to
write your own `dialogrc` file.

Dialog widgets are mouse-aware!

Subroutines in `RenkuBASIC` are case-sensitive, but this library will accept
NAMEOFSUBROUTINE, nameofsubroutine, or NameOfSubroutine. The latter
form, know as CamelCase, is the original and will be the fastest,
the other two generally just point to it. This situation will only endure for this
introductory period - by the time we reach `RenkuBASIC` 1.0, library optimization
will be prioritized and only the CamelCase form will survive.

To use this library put the following commands early in your code:  
`import stdlib_core`  
`import stdlib_dialog`

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](../index.html)

---------------------------------------------------------------
## DialogClear()
Clears the screen to the `dialog` default colors.

Already included in many of these routines, but it won't hurt to do it twice.

## DialogEditBox$()
Open a full-Terminal text viewing/editing interface

Returns a string with the edited text (user pressed OK) or 
an empty string (user pressed cancel).

*Usage*: `a$ = DialogEditBox$(FileToEdit$, Title$, editable)`

- `FileToEdit$` must already exist or it will give an error.
- `Title$` can be an empty string 
- editable : 1 for yes, 0 for no

**Example**

```
#!  renkubasic
import stdlib_core: import stdlib_dialog: clear screen
a$ =  DialogEditBox$("testdialog.bas", "testing 1 2 3", 0)
```

![](imgs/dialog_editbox.png)

## DialogInfoBox()

Display a message and exit immediately.

**Usage**: `DialogInfoBox(text$)`

**Returns**: nothing

## DialogInputBox$()

Display a box with a message and a 1-line area in which to write a response.

**Usage**: `a$ = DialogInputBox$(text$, ok$, cancel$)`

- `text$`: text to be written in the widget
- `ok$`: text for the OK button (Default OK)
- `cancel$`: text for the Cancel button (Default Cancel

**Example**

```
import stdlib_core: import stdlib_dialog: clear screen
print DialogInputBox$("Write a line of text here.")
```

![](imgs/dialog_inputbox.png)

## DialogMsgBox()

Put up a messagebox

**Usage**: `DialogMsgBox(text$, ok$)`

- `text$`: The question
- `ok$`: Label for OK Button (default" "Yes")
 
**Example** 

```
import stdlib_core: import stdlib_dialog: clear screen
DialogMsgBox("Help, I am being kept prisoner in a dialog factory!", "So what?")
```

![](imgs/dialog_msgbox.png)

## DialogPasswordBox$()

Display a box with a message and a 1-line area in which to write an obfuscated  response.

**Usage**: `a$ = DialogPasswordBox$(text$, ok$, cancel$)`

- `text$`: text to be written in the widget
- `ok$`: text for the OK button (Default OK)
- `cancel$`: text for the Cancel button (Default Cancel

**Example**

```
import stdlib_core: import stdlib_dialog: clear screen
print DialogPasswordBox$("Type your password (will not be displayed):")
```

![](imgs/dialog_passwordbox.png)

## DialogTailBox()

Display the last ten lines of a file and reflect changes to that file

This routine displays the last ten lines of a text file in a box and
if lines get appended to the END of that file, it will display the 
changes. Essentially the `dialog` equivalent of the command `tail -s`.

Can be useful if your program maintains a log file or generates other
kinds of internal progress information.

RenkuBASIC does not have an equivalent routine for `dialog  --tailboxbg" but
constructing one from this code should not be too hard.

**Usage**: `DialogTailBox(filename$)

**Example**

```
import stdlib_core: import stdlib_dialog: clear screen
DialogTailBox("/boot/home/Desktop/readme.md")
```

![](imgs/dialog_tailbox.png)

## DialogTextBox()

Display a box with the contents of a text file

**Usage**: `DialogTextBox(filename$)`

**Example**

```
import stdlib_core: import stdlib_dialog: clear screen
DialogTextBox("/boot/home/Nextcloud/RenkuBASIC/data/RenkuBASIC/libs/stdlib_native.yab")
```

![](imgs/dialog_textbox.png)

## DialogYesNo()

Displays a dialog with text (normally a question) and the options
to reply yes or no.

**Usage**: `a = DialogYesNo(text$, yes$, no$)`

- `text$`: The question
- `yes$`: Label for Yes Button (default" "Yes")
- `no$`: Label for No Button (default" "No")

The first CAPITAL letter of the yes$ and no$ variables will become the
hotkeys or those buttons, so make sure they are different.

**Returns**: 1 for Yes, 0 for No

**Example**:

```
#!  renkubasic
import stdlib_core: import stdlib_dialog: clear screen
print DialogYesNo("Will you help me escape from captivity in the dialog factory?", "Don't think so", "Yeah, OK")

```

![](imgs/dialog_yesno.png)


---------------------------------------------------------------

[Return to Index](../index.html)


