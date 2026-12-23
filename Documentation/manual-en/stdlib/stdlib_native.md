# RenkuBASIC native subroutines

**Use miscellaneous BASIC Routines**

These subroutines are written in BASIC and require 
no external utilities except, in a few cases, `tput`, part of `ncurses`,
which is installed by default on RenkuOS, and a few other common GNU utilities.

To use this library put the following commands early in your code:  
`import stdlib_core`  
`import stdlib_native`

--------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](../index.html)

---------------------------------------------------------------
## ArraySort()
Sorts a ONE-dimensional numeric array

**Usage**: `ArraySort(a())`

Do not try a() =  ArraySort(a()), it won't work.  
Your array should be global - I have had inconsistent results with local arrays.

## ArraySort$()
Sorts a ONE-dimensional string array (case-independent)

**Usage**: `ArraySort$(a$())`

Do not try a$() =  ArraySort$(a$()), it won't work.  
Your array should be global - I have had inconsistent results with local arrays.

## BoxHat (Kolumn, Row, Label$)

Draw a "hat" (normally) above a `box` that resembles a RenkuOS title tab - will always 
be black on yellow, to harmonize with RenkuOS's own tabs.

This routine is already incorporated in the native "box" commands in this library,
but it is available for your own constructions.

**Usage**: `BoxHat (Kolumn, Row, Label$)`  
- *Row*: Where to start the boxhat from the top, starting from 1  
- *Kolumn*: Where to start the boxhat from the left, starting from 1  
- *Label$*: Text to be printed  

## Capitalize$()

Capitalizes the first letter of each word in a string after first
converting the whole thing to lower case

Adapted/adopted from a QBASIC routine by Matthew R. Usner

**Usage:** Capitalize$(Orig$)

**Example**

```
import stdlib_native
print Capitalize$("this is a CLEAR case of capitalization")
```

Will also accept `Capitalise$()` but only in CamelCase.

## ColorSelector()

Put up a native color selection box.

Unlike the color selectors in Kdialog, Shanty etc. this native color
selector only deals with colors that `RenkuBASIC` can handle. Nonsensical
combinations like black text on a black background are NOT accepted.

The routine outputs a code which you can then feed into `PrintInColor()`
or `PrintAtInColor()`.

**Usage:** `a = ColorSelector()`

**Returns:** a numeric variable that can be parsed by other routines

**Example**

```
import stdlib_core: import stdlib_native
clear screen
a = ColorSelector()
b$ = LoremIpsum$()
clear screen
PrintInColor(a, b$) 
PrintAtInColor(0,10, 32, b$) 
inkey$
```

![](imgs/native_color_selector.png)

If you already know the code, or your user has selected it,
you can pass it to the routine and skip the selector:

`a = ColorSelector(32)`

In that case, passing 0 will trigger the selector again

You can also use `ColourSelector()`, but only in CamelCase.

## CountIn()

Return the number of times that a substring `LookFor$` is found within the string `String$`.

**Usage:** CountIn(Search$, LookFor$, ignorecase)

`ignorecase`: 1 for case-insensitive search, 0 (or omitted) for case-sensitive.

**Example**

```
import stdlib_native
print CountIn("AbracadabraABRACADABRA", "ra") // case-sensitive
print CountIn("AbracadabraABRACADABRA", "ra",1) // case-insensitive
```

Adapted/adopted from a QuickBASIC routine by Matthew R. Usner

## Dissolve()

An alternative screen cleaner

**Usage:** Dissolve(waitfor)

* `waitfor`: a slowdown factor, in ten-thousandths of a second. Minimum value 1, default 5. 

**Example:**

```
import stdlib_core: import stdlib_native: clear screen
for f = 1 to 5: LoremIpsum(): next f: wait 2
Dissolve(4): inkey$: exit
```
Inspired by a QuickBASIC routine by Matthew R. Usner, not that there's much of his code left in here.

## HollowBox ()

Draw a hollow RenkuOS-style box on the screen.

**Usage**: `HollowBox (Kolumn, Row, Width, Height, BoxColor$, Bordercolor$, Label$)`
- *Row*: 			Where to start the box from the top, starting from 1 - leave space for the yellow tab!
- *Kolumn*:		Where to start the box from the left, starting from 1
- *Width*:		Width of the box - use TerminalWidth to ensure you 
					are not writing past the right edge of the terminal
- *Height*:		Height of the box - use TerminalHeigh to ensure you 
					are not writing past the bottom edge of the terminal
- *BoxColor$*:		The color of the box
- *BorderColor$*:	The color of the border - The following colours are available: "black", "blue", "green", "cyan", "red", "magenta", "white" and "reverse". 
- *Label$*:  		The label of the yellow tab. Set to an empty string if you don't want a tab.

Example:

```
#!  renkubasic
clear screen:import stdlib_native
SolidBox (5,5,50,8,"whi", "An example"): inkey$
HollowBox (25, 12, 40,10,"blue", "red", "Another example") : inkey$
```
![](imgs/native_hollowbox.png)

## InfoBox()

Put up a box with informational text

Text will always be wordwrapped to 45 colums and centred on the Terminal. 
The widget will resize vertically according to the content but your user's Terminal might only be at 80x25.
You have about 900 characters to play with - don't put War and Peace in there!

**Usage**: `InfoBox(text$, label$)`

- `texts$`: The text to be formatted 
- `label$`: The label in the widget's title tab. Set to an empty string if you don't want a tab.

**Example:**

```
import stdlib_native: clear screen
a$ = "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum."
InfoBox(a$, "Lorem Ipsummmmm...")
inkey$ : exit
```

![](imgs/native_infobox.png)

## InvertString$()

"12345" returns "54321"

Adapted/adopted from a QuickBASIC routine by Matthew R. Usner

**Usage**: `a$ = InvertString$(StringToInvert$)`

**Example**: `clear screen: print InvertString$ ("abcdefghijklmnopqrstuvwxyz")`

## PrintAtInColor()

Print a string in specified colors at a apecific location

This routine uses the color code obtained from `ColorSelector()` 
or you can feed the code in manually at this point

**Usage:** PrintAtInColor(x,y, code, text$)

**Example: ** see `ColorSelector()`

You can also use `PrintAtInColour()`, but only in CamelCase.

## PrintCentered()

Print a string horizontally centered on the screen at the cursor's current vertical position.

This assumes that your cursor is currently on the left margin.

Note that the entire line will be overwritten.

**Usage:** `PrintCentered(astring$, revprint)`

* `revprint`: 0 (or omitted) for regular printing, 1 for reverse print

Any other code for `revprint` will be interpreted as a color code obtained from `ColorSelector()`.

Will also accept `PrintCentred()` but only in CamelCase.

**Example**

```
clear screen: import stdlib_native
PrintCentered("Abracadabra ABRACADABRA",0)
PrintCentered("Abracadabra ABRACADABRA",1)
PrintCentred("Abracadabra ABRACADABRA",32)

```

![](imgs/native_printcentered.png)

## PrintInColor()

Print a string in specified colors at the current cursor location

This routine uses the color code obtained from `ColorSelector()` 
or you can feed the code in manually at this point

**Usage:** PrintInColor(code, text$)

**Example: ** see `ColorSelector()`

You can also use `PrintInColour()`, but only in CamelCase.

## PrintRight()

Print a string right-justified on the screen at the cursor's current vertical position.

This assumes that your cursor is currently on the left margin.

Note that the entire line will be overwritten.

**Usage:** `PrintRight(thestring$, revprint)`

* `revprint`: 0 (or omitted) for regular printing, 1 for reverse print

Any other code for `revprint` will be interpreted as a color code obtained from `ColorSelector()`.

**Example**

```
clear screen: import stdlib_native
PrintRight("Abracadabra ABRACADABRA",0)
PrintRight("Abracadabra ABRACADABRA",1)
PrintRight("Abracadabra ABRACADABRA",32)

```

![](imgs/native_printright.png)

## Reverse$()

Reverse a string

ABCDE returns EDCBA

**Usage:** a$ = Reverse$(Text$)

**Example**

```
import stdlib_native
print Reverse$("this is a CLEAR case of reversion")
```

Adapted/adopted from a QuickBASIC routine by Matthew R. Usner

## RotateLeft$()

"1234567890" returns "2345678901"

Adapted/adopted from a QuickBASIC routine by Matthew R. Usner

**Usage**: a$ = RotateLeft$(text$)

## RotateRight()

"1234567890" returns "0123456789"

Adapted/adopted from a QuickBASIC routine by Matthew R. Usner

**Usage**: a$ = RotateRight$(text$)

## SolidBox()

Draw a RenkuOS-style solid box on the screen

**Usage**: `SolidBox (Kolumn, Row, Width, Height, BoxColor$, Label$)`

- *Row*: 			Where to start the box from the top, starting from 1 - leave space for the yellow tab!
- *Kolumn*:	Where to start the box from the left, starting from 1
- *Width*:	Width of the box - use TerminalWidth to ensure you 
				are not writing past the right edge of the terminal
- *Height*:	Height of the box - use TerminalHeight to ensure you 
- *BorderColor$*:	The color of the border - The following colours are available: "black", "blue", "green", "cyan", "red", "magenta", "white" and "reverse". 
- *Label$*:  		The label of the yellow tab. Set to an empty string if you don't want a tab.

Will FAIL if terminal is smaller than 80x25. Sorry, but I have to assume sane dimensions here.
You may want to throw up an alert telling user to resize their terminal.

Example:

```
#!  renkubasic
clear screen:import stdlib_native
SolidBox (5,5,50,8,"whi", "An example"): inkey$
```
![](imgs/native_solidbox.png)

## ShadowBox()

A box without a hat in REVERSE colour, used to create a "shadow".

I like mine one cell down and two to the right from the regular box that
will be drawn over it, but experiment, see what works for you.

Looks best on light backgounds

**Usage**: `ShadowBox(Kolumn, Row, Width, Height)`

**Example**

```
#!  renkubasic
import stdlib_native: clear screen
ShadowBox (7,6,50,8)
SolidBox (5,5,50,8,"cyan", "An example"): inkey$
```

![](imgs/native_shadowbox.png)

## SlideL2RBottom()

Slide text from left to right starting from bottom left

**Usage:** `SlideL2RBottom(text$, inverse, delay)`

`text$`: test to slide
`inverse`: 0 for regular text, 1 for reversed colors
`delay`: delay between letters. defult: 0.1 seconds

**NOTE**: This routine will not slide to the very bottom right cell,
to avoid the line of text scrolling up

## SlideL2RTop()
Slide text from left to right starting from top left
## TeleType()

Type text slowly

Prints text one character at a time beginning at the current cursor
location.  Delay between each character being printed is measured in
milliseconds (1/1000ths second (delay of 1000 = 1 second).  If a value of zero or less*
is specified, the delay defaults to 50/1000ths of a second.  If a key is
pressed during the SUB, the remainder of string is printed with no delay.

**Usage:** TeleType(Text$, Delay)

+ `Text$`: text to type
+ `Delay`: delay in milliseconds (default 50)


**Example** 

```
import stdlib_core: import stdlib_native: clear screen
a$ = LoremIpsum$()
TeleType(a$, 200)
TeleTypePlus(a$, 200)
inkey$
```
Adapted/adopted from a QuickBASIC routine by Matthew R. Usner

## TeleTypePlus()

Type text slowly

Same as TeleType, above, but increases the illusion that a human is typing on the other
end by adding extra wait states for spaces and punctuation. it's a subtle thing.

## TextBox()

Display a text file

This command displays a text file using
`less`, with `more` as a fallback.

Requires the library `stdlib_files` to be loaded

**Usage:** `TextBox(filename$)`

**Example**

```
import stdlib_core: import stdlib_native: import stdlib_files: clear screen
TextBox("/boot/home/Nextcloud/RenkuBASIC/data/RenkuBASIC/libs/stdlib_native.yab")
```

## TextInputBottom$()

Create a widget at the bottom of the terminal into which the user can type a response

**Usage:** a$ = TextInputBottom$(text$, label$)

- `text$`: The text or question to be printed in the widget
- `label$`: The label of the yellow tab. Set to an empty string if you don't want a tab.

**Example**

```
import stdlib_native: clear screen
b$ = "The routines in this library try to provide homegrown equivalents to the shanty or hdialog ones. "
b$ = b$ + "You just suply the prompt and the dialog is created for you. "
b$ = b$ + "How does this way of getting a line of text stack up to Shanty or hdialog?"
a$ = TextInputBottom$(b$, "The question is ...")
print at (0,0) a$
inkey$:exit
```

![](imgs/native_textinputbottom.png)

## TextInputTop$()

Create a widget at the top of the terminal into which the user can type a response.

**Usage:** a$ = TextInputTop$(text$)

- `text$`: The text or question to be printed in the widget

This widget never gets a yellow label.I tried it, but it looked silly.

**Example**

```
import stdlib_native: clear screen
b$ = "The routines in this library try to provide homegrown equivalents to the shanty or hdialog ones. "
b$ = b$ + "You just suply the prompt and the dialog is created for you. "
b$ = b$ + "How does this way of getting a line of text stack up to Shanty or hdialog?"
a$ = TextInputTop$(b$)
print at (0,20) a$;
inkey$:exit

```

![](imgs/native_textinputtop.png)

## TodaysDate$()

Present the current date in a more human friendly format.

Sorry, this works in Eglish only, but if you want to send me
translations, please do.

**Usage**: `TodaysDate$(form)`

If `form` is set to zero (or is omitted) then the result will
be given in a mixed alphanumeric format. There is probably
a name for it.

```
print TodaysDate$(0)

Sunday, the 3rd of August, 2025
```

If any other value is given for `form` the date is fully
translated into words. This might be a bit slower.

```
Print TodaysDate$(1)

Sunday, the third of August, 2025
```

## TriggerStrip()

Put a one-line strip at the bottom of the Terminal,with up to four 'buttons'

It can also have an optional second strip above it with instructions.

**Usage:** `TriggerStrip(instructions$, trigger1$, trigger2$, trigger3$, trigger4$)`

- `instructions$`: If present, will be used to create a second script above the buttons with succinct instructions.
- `trigger1$` to `trigger4$`: The text of the `buttons`if you don't need all four, for example if you have just a single OK button, you can leave the others as empty strings, starting from the back!

**Examples**

`TriggerStrip()` can be used on its own

```
import stdlib_native: clear screen
TriggerStrip("How likely are you to use this widget?", "Certain", "Probably", "Possibly", "")
inkey$
```

![](imgs/native_triggerstrip.png)

or it can be used in conjunction with `InfoBox'

```
import stdlib_native: clear screen
abouttstrip$ = "The TriggerStrip routine puts a one-line strip at the bottom of the Terminal, "
abouttstrip$ = abouttstrip$ + "with up to four 'buttons'. It can also have "
abouttstrip$ = abouttstrip$ + "an optional second strip above it with instructions. "
abouttstrip$ = abouttstrip$ + "How likely are you to use this widget?"
InfoBox(abouttstrip$, "About TriggerStrip$")
TriggerStrip("", "Certain", "Probably", "Possibly", "Unlikely")
inkey$
```

![](imgs/native_triggerstripinfobox.png)



---------------------------------------------------------------

[Return to Index](../index.html)


