# Shanty-related subroutines

**Display a variety of graphical widgets and obtain information from the user.**

These subroutines require the utility *shanty*. This is not part of the
default RenkuOS installation and must be installed with the command
``pkgman install shanty``
or set as a dependency in your app's ``.PackageInfo.``
These routines will NOT check for the availability of *shanty*.

To use this library put the following commands early in your code:

`import stdlib_core`  
`import stdlib_shanty`

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](../index.html)

---------------------------------------------------------------

## ShantyCalendar$()
Pick a date from a calendar widget

**Usage**: `a$ = ShantyCalendar$(Title$,Text$, year$, month$, day$)`

- `Title$`: Text to appear in titlebar
- `Text$`: Text to appear in widget
- `year$`: Default year e.g "1960"
- `month$`: default month e.g "2" or "02"
- `day$`: default day e.g "11"

All of these can be given as empty strings, in which case built-in default 
values are used. Starting date defaults to today

Returns the chosen date in American format MM/DD/YY  
`--date-format` seems to be broken

**Example**

```
#!  renkubasic
import stdlib_shanty: clear screen
print ShantyCalendar$ ("Date selector", "Pick a date", "1960", "2", "11")
```

![](imgs/shanty_date.png)

## ShantyColor$()

Display a colour selector

**Usage**: `a$ = ShantyColor$(Title$)`

- `Title$`: Text to appear in titlebar (can be an empty string)

Returns a hexadecimal string with the chosen colour code

**Example**: `Print ShantyColor$("Pick a colour")`

## ShantyError()

Create a dialog  box with an "Error" icon and a single button

**Usage**: `ShantyError (Text$)`

- Text$:	Text to appear in the dialog

**Example**: `ShantyError ("This is an example of a Shanty error box\nNote how we can break it up with a LF")`

![](imgs/shanty_error.png)

## ShantyInfo()

Create a dialog  box with an "info" icon and a single button

**Usage**: `ShantyInfo (Text$)`

- Text$:	Text to appear in the dialog

**Example**: `ShantyInfo ("This is an example of a Shanty info box\nNote how we can break it up with a LF")`

![](imgs/shanty_info.png)

## ShantyNotify()

Display a notification in the bottom left corner

**DO NOT USE THIS UNTIL SHANTY HAS BEEN FIXED**

FWIW, it works flawlessly in Boxer

**Usage**: `ShantyNotify(Title$, Text$)`

DOCU - `Title$`: Text to appear in titlebar
DOCU - `Text$`: Text to appear in widget

## ShantyOpenFile$()

Open the Shanty filepanel using file-open mode. Only one item can be selected. 

**Usage**: `a$ = ShantyOpenFile$(Title$)`

- `Title$` - The text to be printed in the title tab.

**Returns**: The name of the selected file as a string

**Example**:

```
#!  renkubasic
import stdlib_core: import stdlib_shanty:clear screen
FTitle$ = "Pick a file"
print ShantyOpenFile$(FTitle$)
```

![](imgs/shanty_openfile.png)

## ShantyOpenFolder$()

Open the Shanty filepanel using directory-open mode. Only one item can be selected. 

**Usage**: `a$ = ShantyOpenFolder$(Title$)`

- `Title$` - The text to be printed in the title tab.

**Returns**: The name of the selected directory as a string

**Example**:

```
#!  renkubasic
import stdlib_core: import stdlib_shanty:clear screen
DTitle$ = "Pick a folder"
print ShantyOpenFolder$(DTitle$)
```

![](imgs/shanty_openfolder.png)

## ShantyQuestion()

Display a message dialog with two buttons

**Usage**: `a= ShantyQuestion(text$, yes$, no$)`

- `text$`: The tet to be displayed
- `yes$`: The text on the Yes/OK button (default: Yes)
- `no$`: The text on the No/Cancel button (default: No)

**Returns**: 1 for Yes, 0 for No

**Example:** 

```
import stdlib_shanty: clear screen
print ShantyQuestion("Is this a question?", "Yes", "No")
```
![](imgs/shanty_question.png)

## ShantySaveFile$()

Open the Shanty filepanel using file-save mode. Only one item can be selected. 

**Usage**: `a$ = ShantySaveFile$(Title$, DefName$)`

- `Title$` - The text to be printed in the title tab.
- `DefName$` - Default filename to be filled in.

**Returns**: The name of the selected file as a string

**Example**:

```
#!  renkubasic
import stdlib_core: import stdlib_shanty:clear screen
FTitle$ = "Save a file"
print ShantySaveFile$(FTitle$, "test.txt")
```

![](imgs/shanty_savefile.png)

## ShantySaveFolder$()

Open the Shanty filepanel using directory-save mode. Only one item can be selected. 

**Usage**: `a$ = ShantySaveFolder$(Title$, DefName$)`

- `Title$` - The text to be printed in the title tab.
- `DefName$` - Default filename to be filled in.

**Returns**: The name of the selected directory as a string

**Example**:

```
#!  renkubasic
import stdlib_core: import stdlib_shanty:clear screen
DTitle$ = "Create a folder"
print ShantySaveFolder$(DTitle$, "testing")
```

![](imgs/shanty_savefolder.png)

## ShantyScale10()

Put up a widget with a sliding scale from 0 to 10

**Usage**: a= ShantyScale10(text$)

- `text$`: The text to be printed in the widget (Default: Adjust the scale value)

**Returns**: The chosen vale as a numeric variable

Note: Pressing Cancel will return 0

## ShantyScale100()

Put up a widget with a sliding scale from 0 to 100

**Usage**: a= ShantyScale100(text$)

**Returns**: The chosen vale as a numeric variable

- `text$`: The text to be printed in the widget (Default: Adjust the scale value)

Note: Pressing Cancel will return 0

## ShantyTextInfo()

Display a text file. Not editable, meant for displaying help files and such

**Usage**: `ShantyTextInfo(FileName$, Title$)`

- `FileName$`: The file to display
- `Title$`: The text in the titlebar

**Example**

```
#!  renkubasic
import stdlib_shanty
ShantyTextInfo ("stdlib_shanty.yab", "An Example")
```

![](imgs/shanty_textinfo.png)

## ShantyTextInfo$()

Display a text file. Like ShantyTextInfo(), but editable.

**Returns**: the edited text as a string.

**Usage**: `a$ = ShantyTextInfo(FileName$, Title$)`

- `FileName$`: The file to edit
- `Title$`: The text in the titlebar

## ShantyTextInput$()

Put up a widget that allows user to supply a line of text

**Usage**: `a$ = ShantyTextInput$(Title$, Text$, DefaultText$, hide)`

- `Title$`: Text to appear in titlebar
- `Text$`: Text to appear in widget
- `DefaultText$`: Text to appear initially in input field
- `Hide`: 1 to hide entered text, otherwise 0

All of these can be given as empty strings, in which case built-in default values are used.

**Example 1**:

```
#!  renkubasic
import stdlib_shanty: clear screen
print ShantyTextInput$("Text Input Widget", "This is a test of the shanty text input box", "some text")
```

![](imgs/shanty_textinput1.png)

**Example2**:

```
#!  renkubasic
import stdlib_shanty: clear screen
print ShantyTextInput$("Text Input Widget", "Enter a password", "", 1)
```

![](imgs/shanty_textinput2.png)

## ShantyWarning()

Create a dialog  box with an "Warning" icon and a single button

**Usage**: `ShantyWarning (Text$)`

- Text$:	Text to appear in the dialog

**Example**: `ShantyWarning ("This is an example of a Shanty warning box\nNote how we can break it up with a LF")`

![](imgs/shanty_warning.png)


---------------------------------------------------------------

[Return to Index](../index.html)

