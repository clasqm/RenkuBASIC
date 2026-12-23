# Hdialog-related subroutines

**Display a variety of graphical widgets and obtain information from the user.**

These subroutines require the utility *hdialog*. This is not part of the
default RenkuOS installation and must be installed with the command
`pkgman install hdialog`
or set as a dependency in your app's `.PackageInfo.`
The subroutines will NOT check for the availability of *hdialog*.

In this library, we let `hdialog` decide the most appropriate width and height automatically,
but if you want to be more hands-on, you can adapt these subroutines.

To use this library put the following commands early in your code:  
`import stdlib_core`  
`import stdlib_hdialog`

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](../index.html)

---------------------------------------------------------------

## HD_Checkbox$()

Puts up a checkbox with options

**Usage**:	a$ = `HD_CheckBox$(tab, Msg$, Options$, Title$)`

- *tab:*         1 to display a tab, 0 for no tab (modal look, but not modal behaviour)
- *Msg$:*     The message you want the dialog to display
- *Options$:*     A string of options that will be given from which you must select ONE.
                  These should be single words (no spaces), but you can use an
                  underscore or non-breaking space (Unicode U+00A0). Note that the
                  non-breaking spaces will also be returned, so be prepared to parse it out! On
                  second thought, just stick to one-word options.
- *Title$:*       What is printed in the tab, if there is one. Can be an empty string. Will be ignored
                  in a tabless dialog.

**Returns**:      The chosen option as a string. If more than one is selected, they are returned with a LF separating them.

**Example**:
```
import stdlib_core: import stdlib_hdialog
print HD_Checkbox$(1, "How good is RenkuBASIC?\nSelect one or more options", "Great! Good Okay Meh Terrible", "RenkuBASIC opinion poll")
```

![](imgs/hdialog_checkbox.png)

Note how we can split Msg$ into 2 lines by inserting a LF (\\n).

## HD_Color$()

Puts up a RenkuOS colour selector.
 
**Usage**: `a$ = HD_Color$ (tab, Msg$, Title$)`

- *tab:* 1 to display a tab, 0 for no tab (modal look, but not modal behaviour)
- *Msg$:* The message you want the dialog to display
- *Title$:* What is printed in the tab, if there is one. Can be empty. Will be ignored
in a tabless dialog. 

**Returns**: The chosen colour code as an RGB string, in hexadecimal format.

**Example**:
```
import stdlib_core: import stdlib_hdialog
print HD_Color$(0, "Pick a colour","")
```

![](imgs/hdialog_color.png)

## HD_Info()

Display a message (much like RenkuOS's one-button `alert`

**Usage**: HD_Info(tab, Msg$, Title$)
- 			*tab:* 		1 to display a tab, 0 for no tab (modal look, but not modal behaviour)
- 			*Msg$:* 	The message you want the dialog to display
- 			*Title$:* 		What is printed in the tab, if there is one. Can be empty. Will be ignored
							in a tabless dialog.

**Returns**: Nothing

**Example**:
```
import stdlib_core: import stdlib_hdialog
HD_Info(1, "This is a hdialog Info widget\nNote how we can split the\ntext with a linefeed","Info!")
```

![](imgs/hdialog_info.png)

## HD_Input$()

Display a one line text input widget.

**Usage**:	a$ = HD_Input(tab, Msg$, Title$)

- 			*tab:* 			1 to display a tab, 0 for no tab (modal look, but not modal behaviour)
- 			*Msg$:* 	The message you want the dialog to display
- 			*Title$:* 		What is printed in the tab, if there is one. Can be empty. Will be ignored
							in a tabless dialog.

**Returns**: The inputted text as a string.

**Example**:
```
import stdlib_core: import stdlib_hdialog
print HD_Input$(1, "Send us your honest opinion of RenkuBASIC","RenkuBASIC customer feedback")
```

![](imgs/hdialog_input.png)

## HD_Radiobox$()

Puts up a radiobox with options. Much like HD_Checkbox, but allows only ONE option to be selected.

**Usage**:	a$ = `HD_RadioBox$(tab, Msg$, Options$, Title$)`

- *tab:*         1 to display a tab, 0 for no tab (modal look, but not modal behaviour)
- *Msg$:*     The message you want the dialog to display
- *Options$:*     A string of options that will be given from which you must select ONE.
                  These should be single words  (no spaces), but you can use an
                  underscore or non-breaking space (Unicode U+00A0). Note that the
                  non-breaking spaces will also be returned, so be prepared to parse it out! On
                  second thought, just stick to one-word options.
- *Title$:*       What is printed in the tab, if there is one. Can be empty. Will be ignored
                  in a tabless dialog.

**Returns**:      The chosen option as a string.

**Example**:
```
import stdlib_core: import stdlib_hdialog
print HD_Radiobox$(1, "How good is RenkuBASIC? Select one option", "Great! Good Okay Meh Terrible", "RenkuBASIC opinion poll")
```

![](imgs/hdialog_radiobox.png)

## HD_YesNo()

Display a query box with the options being yes or no.

**Usage**: 				a = HD_YesNo(tab, Msg$, Title$)
- 			*tab:* 			1 to display a tab, 0 for no tab (modal look, but not modal behaviour)
- 			*Msg$:* 	The message you want the dialog to display
- 			*Title$:* 		What is printed in the tab, if there is one. Can be an empty string. Will be ignored
							in a tabless dialog.

**Returns**: 1 for Yes, 0 for No

**Example**:
```
import stdlib_core: import stdlib_hdialog
print HD_YesNo(1, "Do you really, really like  RenkuBASIC?","RenkuBASIC customer feedback")
```

![](imgs/hdialog_yesno.png)


---------------------------------------------------------------

[Return to Index](../index.html)


