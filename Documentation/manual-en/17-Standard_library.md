# 17\. Standard Libraries

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](./index.html)

---------------------------------------------------------------

## Introduction

This is the documentation for the standard libraries of RenkuBASIC.
These libraries were converted from an earlier set called *Basenji*
for the CLI-only *yabasic* dialect. Before that, some parts were known as *Basku* and were written for the *bas* dialect. Traces of this origin may persist in the documentation.

## Libraries:

All of these libraries are works in progress! For example,
you may see that only some functions of the `dialog` utility
are available. Those routines will not disappear in later 
versions, but will be joined by new ones exploring other 
aspects of `dialog`.

Many functionalities that you see here will later be incorporated into RenkuBASIC itself. In fact, one of the main focus points of RenkuBASIC development is to take features out of the standard library, make them features of the language itself and deprecate the library equivalents. There will be 
documentation regarding any transitional measures. This process has already begun.

### stdlib_colors.yab: Color-related subroutines

Subroutines that manipulate text and background colors of a Terminal beyond what RenkuBASIC can easily do.

Click [here](./stdlib/stdlib_colors.html) for more details of the available routines.

### stdlib_compat.yab: Compatibility-related subroutines

**Experimental!!** - Created to make the importing of BASIC programs from other dialects a little easier  by creating aliases for existing `yabasic` commands.

Click [here](./stdlib/stdlib_compat.html) for more details of the available routines.

### stdlib_core.yab: Core subroutines

Subroutines that may be called from other routines.

Click [here](./stdlib/stdlib_core.html) for more details of the available routines.

### stdlib_cursor.yab: Cursor-related subroutines

Manipulate the cursor in a CLI program

These subroutines require the utility *tput*. This is part of the package `ncurses` and should be already present in a default RenkuOS Installation.

Click [here](./stdlib/stdlib_cursor.html) for more details of the available routines.

### stdlib_dialog.yab: Dialog-related subroutines

Display a variety of text-based widgets and obtain information from the user.

These subroutines require the utility `dialog`. This is not part of the default RenkuOS installation and must be installed with the command `pkgman install dialog` or set as a dependency in your app's `.PackageInfo.`

Click [here](./stdlib/stdlib_dialog.html) for more details of the available routines.

### stdlib_figlet.yab: Figlet-related subroutines

Display text messages in fancy fonts

These subroutines require the utility `figlet`. This is not part of the default RenkuOS installation and must be installed with the command `pkgman install figlet` or set as a dependency in your app's `.PackageInfo.`

Click [here](./stdlib/stdlib_figlet.html) for more details of the available routines.

### stdlib_files.yab: File-related subroutines

Subroutines that obtain information about, or manipulate files in some way.

Click [here](./stdlib/stdlib_files.html) for more details of the available routines.

### stdlib_foreign.yab: Foreign subroutines

Use foreign progams within yabmm code

These subroutiness utilise utiities that are not bundled with a default RenkuOS installation, and can not be installed from the 
RenkuOSDepot repository, but must be downloaded from a foreign website, or are bundled with `yabmm`.

You will have to ensure that your user has them. 

Click [here](./stdlib/stdlib_foreign.html) for more details of the available routines.

### stdlib_renkuos.yab: RenkuOS-related subroutines

These subroutines utilise utilities that are bundled with a default RenkuOS installation 

Click [here](./stdlib/stdlib_renkuos.html) for more details of the available routines.

### stdlib_hdialog.yab: Hdialog-related subroutines

Display a variety of graphical widgets and obtain information from the user.

These subroutines require the utility `hdialog`. This is not part of the default RenkuOS installation and must be installed with the command `pkgman install hdialog` or set as a dependency in your app's `.PackageInfo.`

Click [here](./stdlib/stdlib_hdialog.html) for more details of the available routines.

### stdlib_kdialog.yab: Dialog-related subroutines

Display a variety of graphical widgets and obtain information from the user.

These subroutines require the utility `kdialog`. This is not part of the default RenkuOS installation and must be installed with the command `pkgman install dialog`  or `pkgman install dialog_kf6`, depending on how your KDEU apps are set up,  or set as a dependency in your app's `.PackageInfo.`

Click [here](./stdlib/stdlib_kdialog.html) for more details of the available routines.

### stdlib_menu.yab: Menu-related subroutines

Routines that create onscreen menus for your program.

These subroutines require various external utilities. Installation instructions are provided in each section.

Click [here](./stdlib/stdlib_menu.html) for more details of the available routines.

### stdlib_native.yab: RenkuBASIC native subroutines

Use miscellaneous BASIC Routines

These subroutines are written in BASIC and require no external utilities except `tput`, part of `ncurses`, which is installed by default on RenkuOS.

Click [here](./stdlib/stdlib_native.html) for more details of the available routines.

### stdlib_repo.yab: RenkuOS-related subroutines

Use miscellaneous utilities from the Haiports repo

These subroutines utilise utilities that are not bundled with a default RenkuOS installation, but can be installed from the RenkuOSPorts repository. You will have to ensure that your user has them, e.g. by setting it as a dependency in your app's `.PackageInfo`

Click [here](./stdlib/stdlib_repo.html) for more details of the available routines.

### stdlib_shanty.yab: Shanty-related subroutines

Display a variety of graphical widgets and obtain information from the user.

These subroutines require the utility `shanty`. This is not part of the default RenkuOS installation and must be installed with the command `pkgman install shanty` or set as a dependency in your app's `.PackageInfo.`

Click [here](./stdlib/stdlib_shanty.html) for more details of the available routines.

### stdlib_toilet.yab: Toilet-related subroutines (no jokes, please)

Display text messages in fancy fonts

These subroutines require the utility `toilet`. This is not part of the default RenkuOS installation and must be installed with the command `pkgman install toilet`,or set as a dependency in your app's `.PackageInfo.`

Click [here](./stdlib/stdlib_toilet.html) for more details of the available routines.

---------------------------------------------------------------

[Return to Index](./index.html)



