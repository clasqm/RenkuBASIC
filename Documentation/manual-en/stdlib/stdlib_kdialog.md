# KDialog-related subroutines

**Display a variety of graphical widgets and obtain information from the user.**

These subroutines require the utility *kdialog*. This is not part of the
default RenkuOS installation and must be installed with the command
`pkgman install kdialog` or `pkgman install kdialog_kf6`, depending on how your KDE
apps are set up, 
or set as a dependency in your app's `.PackageInfo.`
These subroutines will NOT check for the availability of *kdialog*.

KDE dialogs appear on ALL workspaces. If you don't like this behaviour,
explore some of the other libraries instead.


To use this library put the following command early in your code:  
`import stdlib_kdialog`

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](../index.html)

---------------------------------------------------------------

## KdlgErrorBox()

The basic kdialog  message box with an STOP icon

**Usage**: `KdlgErrorBox(Title$, Text$)`
- Title$ Will be printed in the widget's tab. Can be an empty string.
Text$ Will be printed in the body of the widget

Returns nothing

**Example**: `KdlgErrorBox("Test1", "This is a test of the kdialog\nerror function in RenkuBASIC.")`

![](imgs/kdialog_errorbox.png)

## KdlgImgBox()

Display an image file in a widget

**Usage**: `KdlgImgBox (Title$, Picture$)`

- Title$  Will be printed in the widget's tab. Can be an empty string.
- Picture$  Will be printed in the body of the widget. ' You will have to
give the full pathname. Extensions are also required. Tested on PNG and
JPG. Keep in mind that this is KDE image translation,
not native RenkuOS. Don't go wild with weird image formats.

Resize your images before displaying them! This is a brain-dead routine that will simply
show your image pixel-for-pixel. 

Returns nothing

**Example**: KdlgImgBox ("This is a test", "/boot/home/Desktop/Documents/Images/CAM_1528.png")

![](imgs/kdialog_imgbox.png)

## KdlgMsgBox()

The basic kdialog  message box with an INFO icon

Usage: `KdlgMsgBox(Title$, Text$)`
- Title$ Will be printed in the widget's tab. Can be an empty string.
Text$ Will be printed in the body of the widget

Returns nothing

**Example**: `KdlgMsgBox("Test1", "This is a test of the kdialog\nmsgbox function in RenkuBASIC.")`

## KdlgNotify()

Creates a transient message box in the UPPER LEFT of the screen
for a limited period or until clicked.

**Usage**: `KdlgNotify (Text$, duration)`

- `Text$` -  Will be printed in the body of the widget
- `duration` - seconds for the widget to persist, 0 to keep onscreen until clicked.

**Example 1**: `KdlgNotify("This is a test", 5)`  
**Example 2**: `KdlgNotify("This is a test", 0)`

## KdlgSorrryBox()

The basic kdialog  message box with an WARNING icon

Usage: `KdlgSorrryBox(Title$, Text$)`
- Title$ Will be printed in the widget's tab. Can be an empty string.
Text$ Will be printed in the body of the widget

Returns nothing

**Example**: `KdlgSorrryBox("Test1", "This is a test of the kdialog\nsorrry function in RenkuBASIC.")`

## KdlgTextBox()

Display a text file in a widget

**Usage**: `KdlgTextBox (Title$, Textfile$)`

- **Title$** - Will be printed in the widget's tab. Can be an empty string.
- **Textfile$** - file that Will be printed in the widget

**Example**: `KdlgTextBox ("Programming Inception", "stdlib_kdialog.yab"))`

![](imgs/kdialog_textbox.png)

## KdlgWarningYesNo()

Display a widget with a question and Yes and No buttons. The same as KdlgYesNo(), but with a different icon

**Usage:** `KdlgWarningYesNo(text$, title$, yes$, no$)`

- `text$`: The actual question printed on the widget. Mandatory
- `title$`: The text that will be printed in the title tab (default: Kdialog)
- `yes$`: The text on the Yes Button (default: Yes)
- `no$`: The text on the No Button (default: No)

**Returns:** 1 for yes, 0 for no

## KdlgYesNo()

Display a widget with a question and Yes and No buttons

**Usage:** `KdlgYesNo(text$, title$, yes$, no$)`

- `text$`: The actual question printed on the widget. Mandatory
- `title$`: The text that will be printed in the title tab (default: Kdialog)
- `yes$`: The text on the Yes Button (default: Yes)
- `no$`: The text on the No Button (default: No)

**Returns:** 1 for yes, 0 for no

**Example**

```
import stdlib_core: import stdlib_kdialog: clear screen
if KdlgYesNo("Do you speak English?", "", "", "") then
    Print "All right!"
else
    Print "Oh well, let's try the next one on the list."
endif
```

![](imgs/kdialog_yesno.png)

But how would someone who doesn't speak English repond to that? Let's make
it a bit more user-friendly (and fun!): 

```
import stdlib_core: import stdlib_kdialog: clear screen
if KdlgYesNo("Do you speak English?", "Language check", "Of Course!!", "?????") then
    Print "All right!"
else
    Print "Oh well, let's try the next one on the list."
endif
```

![](imgs/kdialog_yesno1.png)


---------------------------------------------------------------

[Return to Index](../index.html)


