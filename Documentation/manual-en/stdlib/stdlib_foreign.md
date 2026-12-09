# Foreign subroutines

**Use foreign progams within RenkuBASIC code.**

These subroutines utilise utiities that are not bundled with a
default RenkuOS installation, and can not be installed from the 
RenkuOSPorts repository, but must be downloaded and possibly compiled
from a foreign website,
**or** that are bundled with RenkuBASIC. Instructions follow for every routine.

You will have to ensure that your user has the underlying utilities. 

To use this library put the following commands early in your code:

`import stdlib_core`  
`import stdlib_foreign`

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](../index.html)

---------------------------------------------------------------
## Banner()

Displays large text

This is a simpler alternative to `figlet` and `toilet`and
uses the bundled utility `stdlib_banner`. You can find the 
original source code [here](https://github.com/UffeJakobsen/sysvbanner).
The original license still applies.

If you distribute your program you will need to distribute this
executable with it.

**Usage**: Banner (text$)

## ButtonBox()

Create a window with a column of buttons

Dynamically creates and displays a series of buttons in 
a GTK3 window, which each run a command when pressed.

**Usage**: `ButtonBox(label$, buttons$)`

+ `label$`: The text in the yellow tab. Spaces allowed.
+ `buttons$`: A string containing alternating button titles and commands, separated by spaces.

**Example**

```
import stdlib_core: import stdlib_foreign
ButtonBox("This is a test", "Editor StyledEdit Browser WebPositive Updater SoftwareUpdater")
```

![](imgs/foreign_buttonbox.png)

`ButtonBox()` uses the utility `sgt`. You can download it 
[here](https://sourceforge.net/projects/misc-RenkuOS-utilities-and-ports/files/sgt/)
and the source code is [here](https://github.com/ngpaladi/simple-gtk-tools). The
original license still applies.

`ButtonBox()` *will* print some error messages in your Terminal. That is not the 
program's fault but that of RenkuOS's GTK implementation. Redraw your screen after 
calling this utility!

## Rain()

A terminal screensaver

**Usage**: `Rain()`

Press q to quit the screensaver
 
Rain uses the bundled utility `stdlib_rain`. You can find the 
original source code [here](https://github.com/nkleemann/ascii-rain).
If you distribute your program you will need to distribute this
executable with it.

## Suck()

Suck clears the Terminal's screen in a fun way by 'sucking' 
everything into the middle of the screen. An alternative 
to the CLS command.

Suck uses the bundled utility `stdlib_suck`. You can find the 
original source code [here](http://mama.indstate.edu/users/ice/progs.html).
If you distribute your program you will need to distribute this
executable with it.

**Usage**: `Suck()`


---------------------------------------------------------------

[Return to Index](../index.html)

