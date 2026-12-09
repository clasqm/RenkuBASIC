# RenkuOS-related subroutines

**Utilise utiities that are bundled with a
default RenkuOS installation.**

Please note that this varies between RenkuOS releases and routines may be moved between
`stdlib_renkuos` and `stdlib_repo` to match this movement. In addition, 
there is some overlap between this library and `stdlib_core`. 
These routines are more GUI-related and RenkuOS-specific, while `stdlib_core`
is more system-related. Still, it is a fluid 
situation and routines may move between these libraries in the
early stages of RenkuBASIC's development.

To use this library put the following commands early in your code:  
`import stdlib_core`  
`import stdlib_renkuos`

------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](../index.html)

---------------------------------------------------------------
DOCU ## Attributes

### AddAttr()

Add an extended attribute to a file.

Works for string attributes only: If you want to add another kind of
attribute you will have to adapt your own subroutine from this One

**Usage**: `AddAttr (attr$,value$, file$)`

### ListAttr$()

Get all a file's attributes in a single LF-demarcated string

**Usage**: `ListAttr$(File$)`

### RmAttr()

Remove an extended attribute from a file

Works for string attributes only: If you want to rm another kind of
attribute you will have to adapt your own subroutine from this One

**Usage**: `RmAttr (attr$, file$)`

## BePDF

### OpenBePDF(), OPENBEPDF(), openbepdf()

Open the BePDF Document viewer.

### OpenBePDFWithFile(a$)

Open the BePDF document viewer with a file loaded.

## Depot

Access the RenkuOS packaging system, both the graphical app and the command-line utility

### InstallPackage()

Install a specific package with all its dependencies

**Usage**: `InstallPackage(pkgname$)`

### OpenRenkuOSDepot()

Open the RenkuOSDepot graphical application

**Usage**: `OpenRenkuOSDepot()`


### OpenSoftwareUpdater()

Open the SoftwareUpdater graphical application

**Usage**: `OpenSoftwareUpdater()`

### UpdatePackages()

Update entire system non-graphically.

**Usage**: UpdatePackages()

## Desklink

### DesklinkAdd()

Temporarily add a link to a program or file to the Deskbar tray.

The link will remain in the deskbar tray until you reboot the computer
or remove it with `DesklinkRemove().

**Usage**: `DesklinkAdd(filename$")`

- `filename$`: The full path to the file or program you want to place in the Deskbar

**Example**: `DesklinkAdd ("/boot/home/Nextcloud/RenkuBASIC/documentation/packages/RenkuBASIC/TODO")`

### DesklinkRemove()

Remove Deskbar tray item.

**Usage**: DesklinkRemove(text$)

This will remove the Deskbar tray item whose item name corresponds to `text$`. Do not supply the
full pathname here.

If you use the example given above,  
`DesklinkAdd ("/boot/home/Nextcloud/RenkuBASIC/documentation/packages/RenkuBASIC/TODO")`  
then you can remove that entry with  
`DesklinkRemove("TODO")`

Run `desklink --list` in Terminal to see the current list of entries.

## Expander

### OpenExpander()

Open the Expander decompression utility.

### OpenExpanderWithFile(a$)

Open the Expander decompression utility with a file loaded.

## Icon-O-Matic

### OpenIconOMatic()

Open the Icon-O-matic vector drawing program.

### OpenIconOMaticWithFile(a$)

Open the Icon-O-matic vector drawing program with a file loaded.

## Nano

### OpenNano()

Open the nano text editor in this terminal.

### OpenNanoNewTerm()
Open the nano text editor in a New terminal.
### OpenNanoWithFile(a$)

Open the nano text editor in this Terminal with a file loaded.

### OpenNanoNewTermWithFile(a$)

Open the nano text editor in a new Terminal with a file loaded.

## Notify()

Send a notification through the RenkuOS notification server.

**Usage:** `Notify(text$)`

- `text$`: The notification content.

Notifications will disappear after ten seconds or when clicked.

## Pe

### OpenPe()

Open the Pe text editor.

### OpenPeWithFile(a$)

Open the Pe text editor with a file loaded.

## PlayAudio

### PlayAudio()

Play any audio file that MediaPlayer can handle

Freezes your program until done.

**Usage**: PlayAudio (File$)

### PlayAudioAnd()

Play any audio file that MediaPlayer can handle,
but in a separate process so the rest of your program continues.

Best suited for a program's little beeps and bongs.

**Usage**: PlayAudioAnd (File$)

## ScreenBlanker()

Activate the currently selected RenkuOS screen saver immediately.
This is for the whole screen, not just for Terminal.
May take a second to restore control

## Screenshot

Routines to work with screenshots

### ScreenshotToClipboard()

Take a screenshot of the current window (including borders, but not the mouse pointer) and save it to the clipboard in PNG format.

Warning: if you want to paste the results into a graphics program,
be aware that native solutions like ArtPaint handle this better than
foreign ones like GIMP.

**Usage**: `ScreenshotToClipboard()`

**Example**

```
import stdlib_core: import stdlib_renkuos: clear screen
ScreenshotToClipboard()
```

### ScreenshotToDisk()

Take a screenshot of the current window (including borders, but not the mouse pointer) and save it to disk in PPM format.

**Usage**: ScreenshotToDisk(path_to_ppm_file$)

If no filepath is given, the file will be saved as `/boot/home/Desktop/RenkuBASIC_screenshot.ppm`

**Why PPM?**

PPM is a bit of an obscure format these days, but it has the 
advantage of being a pure ASCII representation of the graphic.
(you may have to tweak the settings in the DataTranslations Preference).
I like to hide PPM graphics in DATA statements, which you can't do with
any other format.

**Example**

```
import stdlib_core: import stdlib_renkuos: clear screen
ScreenshotToDisk("")
```

## SetVolume()

Adjust or mute the system sound level

**Usage**: `SetVolume(vol$)

vol$ can be one of

- `m`: mute
- `u`: unmute
- `t`: toggles muting
- `i`: increase by 3 dB
- `d`: decrease by 3 dB

**Example:** `SetVolume ("m")`

## StyledEdit

### OpenStyledEdit()

Open the StyledEdit text editor.

### OpenStyledEditWithFile(f$)

Open the StyledEdit text editor with a file loaded.


---------------------------------------------------------------

[Return to Index](../index.html)

