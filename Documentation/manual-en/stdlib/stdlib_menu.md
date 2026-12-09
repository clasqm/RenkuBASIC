# Menu-related subroutines

**Routines that create onscreen menus for your program.**

These subroutines require various external utiities. Installation
 instructions are provided in each section.

To use this library put the following command early in your code:  
`import stdlib_menu`

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](../index.html)

---------------------------------------------------------------

## LotusMenu$()

Create a Lotus 1-2-3 style menu

For the young 'uns among us, Lotus 1-2-3 was a DOS-era spreadsheet that used 
a one-line horizontal menu at the bottom of the screen. This subroutine emulates
that ability, but you can also place it at the top of the screen. Or anywhere, really.

This subroutine requires the bundled utility `stdlib_smenu`, a program that creates menus.
You can find the source code and licensing conditions [here](https://github.com/p-gen/smenu).

**Usage**: `a$ = LotusMenu$(Itemlist$)`

- `Itemlist$`:	A list of ONE-WORD menu options, separated by spaces

Navigate the menu with the left and right arrow keys,
Press ENTER to select. Mouse awareness has been deactivated
(single-click worked, but double-click did not).

Alternatively press / and then type the name of the item until the correct
one is the only one highlighted, then Press Enter.

If the options exceed the available horizontal space, the menu
will scroll to compensate.

LotusMenu always works with reverse video, so color is not something you need to worry about.

![](imgs/menu_lotusmenu2.png)

**Example**:

```
#!  renkubasic
import stdlib_menu: import stdlib_cursor: clear screen
while(instr(a$,"Exit") = 0)
	CursorHome()
	a$ = LotusMenu$("This is just a demo. Select Exit")
wend
a$ = ""
while(instr(a$,"Exit") = 0)
	CursorBottom()
	a$ = LotusMenu$("This is the second demo. Select Exit")
wend: exit
```

![](imgs/menu_lotusmenu.png)

## Pmenu()

Create a simple drop-down menu

This subroutine requires the bundled utility `stdlib_pmenu`, a python program that creates simple drop-down menus.
You can get an the source code and licensing conditions [here](https://github.com/sgtpep/pmenu). Using this utility will add 
`python3` to your app's dependencies.

`Pmenu` will clear the screen as it displays its menu, so be prepared to recreate your screen.

Once created, the user can either navigate the menu with arrow keys or just type the options until only one is left.
ENTER selects.ESC exits and produces an empty string.

**Usage**: `a$ = Pmenu$ (Title$, Item$)`

- `Title$:` 	What will be printed above the menu. Can be multiple words.
- `Item$:` 		A list of ONE-WORD menu items, separated by spaces.

**Example**:

```
#!  renkubasic
import stdlib_core: import stdlib_menu: clear screen
print reverse "Press ESC to access the menu": print
for f = 1 to 2: LoremIpsum(): next f
while (m$ <> "esc"): m$ = inkey$ : wend
a$ = Pmenu$( "The Menu!", "File Edit Search View Window Help")
a$ = StripLF$(a$) //get rid of unwanted LF
clear screen: print: print: 
for f = 1 to 2: LoremIpsum(): next f   //recreate screen
Print reverse at (0,0) "   You selected " + a$ + "   "
inkey$: exit
```

![](imgs/menu_pmenu.png)

## PmenuDir()

Create a simple drop-down menu that chooses a directory

This subroutine requires the bundled utility `stdlib_pmenu`, a python program that creates simple drop-down menus.
You can get an the source code and licensing conditions [here](https://github.com/sgtpep/pmenu). Using this utility will add 
`python3` to your app's dependencies.

`Pmenu` will clear the screen as it displays its menu, so be prepared to recreate your screen.

Once created, the user can either navigate the menu with arrow keys or just type the options until only one is left.
ENTER selects.ESC exits and produces an empty string.

**Usage**: `a$ = PmenuDir$ (Title$, InitialDir$)`

- `Title$:` 		What will be printed above the menu. Can be multiple words.
- `InitialDir$:` 	The optional directory to start from.

**Returns**: The chosen directory as a string

Unfortunately, we can only use this to build up pathnames, since we don't have a CHDIR command.

**Example***

```
#!  renkubasic
import stdlib_core: import stdlib_menu: clear screen
print reverse "Press ESC to access the menu": print
while (m$ <> "esc"): m$ = inkey$ : wend
d$ = StripLF$(system$("pwd"))
a$ = PmenuDir$( "Directories in " + d$)
clear screen
Print reverse " You selected " + d$ + "/" + a$ : 
print reverse "Press ESC to access the menu again": inkey$
d$ = "/boot/home/Desktop"
a$ = PmenuDir$( "Directories in " + d$, d$)
clear screen
Print reverse " You selected " + d$ + "/" + a$ 
inkey$: exit
```


---------------------------------------------------------------

[Return to Index](../index.html)

