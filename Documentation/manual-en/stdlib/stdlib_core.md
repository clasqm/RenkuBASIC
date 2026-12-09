# Core subroutines

**System-related subroutines**

To use this library put the following command early in your code:
`import stdlib_core`

There is some overlap between this library and `stdlib_renkuos`. 
These routines are more system-related while `stdlib_renkuos`
is more GUI-related and RenkuOS-specific. Still, it is a fluid 
situation and routines may move between these libraries in the
early stages of RenkuBASIC's development.

To use this library put the following command early in your code:  
`import stdlib_core`  

----------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](../index.html)

---------------------------------------------------------------
## BrightnessDown()

Reduce screen brightness by 10%

**Usage**: `BrightnessDown()`

## BrightnessMid()

Set screen brightness to 50%

**Usage**: `BrightnessMid()`

## BrightnessUp()

Increase screen brightness by 10%

**Usage**: `BrightnessUp()`

## CatTextfile$()

Grab a text file's content and assign it to a variable

An alternative to OPENing a file, reading it line by line and then CLOSE-ing it.

**Usage**: a$ = `CatTextfile$(filename$)`

## ClearKeyboard()
Clears the keyboard buffer to help prevent accidental keystrokes.
Adapted/adopted from a QuickBASIC routine by Matthew R. Usner

**Usage**: `ClearKeyboard()`

CLEAR SCREEN required

## DateISO$()

Return the output of the RenkuOS `date` command in ISO8601 
format, which is a different from RenkuBASIC's native format.

Please note that this will return your **harware clock's** time.
If yours is set to GMT/UTC rather than local time, that is what you will get.

**Usage:** a$ = DateISO$()

**Example**

```
import stdlib_core: clear screen
print date$
print DatePosix$()
print DateISO$()
inkey$
```

![](imgs/core_date.png)

## GetKey$()

INKEY$ replacement
INKEY$ is not working in the current version of RenkuBASIC
There is some incompatibility between the current version of 
ncurses and yab code. Investigation continues, but until
it is resolved, you can use this instead. Detectable keys are:
ABCDEFGHIJKLMNOPQRSTUVWXYZDOCU abcdefghijklmnopqrstuvwxyz
1234567890 ~`!@#$%^&*()_+{}[]|\\:";'<>,.?/
f1 .. f12 (may require the Fn key on some keyboards)
esc tab scrndown (aka PgDown) scrnup (aka PgUp) enter

**Usage**: `a$ = GetKey$(timeout)`

## GetLanguage$()

Retrieve the current system language, e.g. en, de, fr ... .

**Usage**: `a$ = GetLanguage()`

## DatePosix$(), DATEPOSIX$(), dateposix$()

Return the default output of the RenkuOS `date` command, which
is in a different format than RenkuBASIC's native format.

**Usage:** a$ = DatePosix$()

**Example:** see `DateISO$()` above

## FindTempDir$()

Find RenkuOS's TMP directory (it has been moved around, historically)

**Usage**: `a$ = FindTempDir$()`

Other standard directories that can be found by adapting this 
routine can be viewed at:  
[file:///boot/system/documentation/BeBook/BDirectory.html#Constants_directory_which](file:///boot/system/documentation/BeBook/BDirectory.html#Constants_directory_which)  
or  
[https://www.RenkuOS-os.org/legacy-docs/bebook/BDirectory.html#Constants_directory_which](https://www.RenkuOS-os.org/legacy-docs/bebook/BDirectory.html#Constants_directory_which)

## FreeFile()

Returns the lowest available file handle

**Usage**: `handle = FreeFile() : open file.txt for writing as #handle`

## InCount()

Returns the number of times that a substring is found within a string.

While `INSTR()` tells you if (and where) a  substring can be found,
`InCount` tels you how often it can be found.

**Usage**: `a = InCount(Searchthis$, LookForThis$)`

**Example**: `print InCount("abracadabra", "bra")`

Adapted/adopted from a QuickBASIC routine by Matthew R. Usner

## InTerminal()

Determines if your program is running in a Terminal or not

**Usage**: `a = InTerminal()`

Returns 1 if running in a Terminal, 0 if not

Use this **BEFORE** `CLEAR SCREEN` to determine if your program is running in a terminal.  
`CLEAR SCREEN` will crash your program if it is running headless.

## KillProgram()

For our purposes, this will kill an entire program, for 
example, MediaPlayer or WebPositive, and ALL its windows
although the underlying kill command can drill down more precisely.

**Usage**: `KillProgram(Program$)`

## LaunchMe()

Open any program on your system, or any file in its default program.

(Can't call it OPEN: RenkuBASIC is already using that)

**Usage**: `LaunchMe(pathname$)`

**Example**: `LaunchMe("/boot/system/apps/Otter-Browser/Otter-Browser")`

## LoremIpsum()

Print placeholder text. Note: no LF at the end

**Usage**: `LoremIpsum()`

## LoremIpsum$()

Save placeholder text to a string variable

**Usage**: `a$ = LoremIpsum$()`

## MkTempDir$()
Create a temporary directory using the standard RenkuOS `mktemp` utility,  and return its name.

Temporary directory will have the pattern /tmp/tmp.XXXXXXXXXX,
where XXXXXXXXXX is a random alhanumeric sequence.

**Usage**: `a$ = MkTempDir$()`

## MkTempFile$()
Create a temporary file using the standard RenkuOS `mktemp` utility,  and return its name.

Temporary file will have the pattern /tmp/tmp.XXXXXXXXXX,
where XXXXXXXXXX is a random alhanumeric sequence.

**Usage**: `a$ = MkTempFile$()`

## MountAllVolumes()

Mount all mountable volumes R/W

**Usage**: `MountAllVolumes()`

## MountVolume()

Mount a specified volume R/W

**Usage**: `MountVolume(vol$)`

## MountVolumeRO()

Mount a specified volume read-only

**Usage**: `MountVolumeRO(vol$)`

## NetworkIsUp()

Pings Google's DNS server to see if your network is working.

It will fail if Google is down, but in that case civilization has collapsed
and you have bigger problems! Enjoy the apocalypse.

If your network is actually down, this might freeze your program for a few seconds.

**Usage**: `if NetworkIsUp() do something ...`

Returns 1 if network is working, 0 if not.
## ReadLink$()

Gives the real path of a symbolic link

**Usage**: `a$ = ReadLink$(link$)`

**Example**

```
import stdlib_core: clear screen
print ReadLink$("/boot/system/lib/libamd.so.2")

Output is: /boot/system/lib/libamd.so.2.4.6
```
## ScreenMode$()

Get the screen properties of the current RenkuOS workspace

**Usage**: `a$ = ScreenMode$()`

**Returns**: a string with the following information, separated by spaces:

x-dimension y-dimension colourdepth frequency

Use TOKEN or SPLIT to get the bit you need, then VAL to transform it into a numeric value.

## SetType()
Set the MIME type of a file

**Usage**: SetType (type$, file$)

## ShutDown()

Shutdown or reboot the computer

Shows a shutdown/restart/cancel dialog

**Usage:* `ShutDown()`

## StripLF$()

If a function or subroutine returns a string with an unwanted LF at the end
(it shouldn't, but ...) this willl get rid of it.
It also checks for CR endings if you are reading data from DOS/Windows files.
The built-in STRIP (or RSTRIP) will also do this, but perhaps you want to
keep the spaces and tabs?

**Usage**:	`a$ = StripLF$(Other_Function)`  
or  
`a$ = Other_Function(parameters)`  
`a$ = StripLF$(a$)`

This routine is used extensively in other libraries.

## SwitchToWorkspace()

Switch to specified worksspace (0 to 31, NOT 1 to 32)

**Usage**: `SwitchToWorkspace(space)`

if you try to switch to a Workspace that doesn't exist, this will have no effect

## SysInfo$()

Get system information.

Get system information from the `sysinfo` utility, in one seriously big LF-demarcated string.

**Usage**: a$ = SysInfo$()

## TermHeight()

An alternative to `peek("screenheight")`

I find this a touch more reliable, especially with Konsole

**Usage**: `a = TermHeight()`

## TermSizeWarning()

Warn user if Terminal size is too small.

A Terminal or Konsole window can be resized to quite ridiculously small sizes.
Some of the commands in RenkuBASIC (particularly the "box" commands in `stdlib_native`)
presuppose a Terminal of at least 80x25. It's all about sane defaults.

This routine, if you call it early in your program (but after `clear screen`),
asks the user to resize their Terminal to at least that size.

**Usage:** `TermSizeWarning()`

**Example:**

```
import stdlib_core: clear screen
TermSizeWarning()
```

## TermWidth()

An alternative to `peek("screenwidth")`

I find this a touch more reliable, especially with Konsole

**Usage**: `a = TermWidth()`

## UnmountVolume()

Unmount a specified volume

**Usage**: `UnmountVolume(vol$)`

## Vmstat$()

Get system information.

Get system information from the `vmstat` utility, in one big LF-demarcated string, in the following order:

- max memory
- free memory
- needed memory
- block cache memory
- max swap space
- free swap space
- page faults

**Usage**: a$ = Vmstat$()

## Uname$()

Get system information.

Get system information from the `uname` utility, in one big string, in the following order:

- kernel name
- Network node name
= kernel release
= kernel version
- machine
- processor
- operating system

On my machine that gives us:  
`RenkuOS shredder 1 hrev57937+129 Dec 10 2024 21:49 x86_64 x86_64 RenkuOS`

A bit repetitive, but you can use SPLIT or TOKEN to get at the bits you actually need.


---------------------------------------------------------------

[Return to Index](../index.html)

