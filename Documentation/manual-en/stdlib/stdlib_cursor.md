# Cursor-related subroutines

**Manipulate the cursor.**

These subroutines require the utility *tput*. This is part of the
package `ncurses`and should be already present in a default
RenkuOS Installation.

Sure, you can do it with PRINT AT. This is easier. Keep in mind
that `tput` starts counting at 0,0 in the top left corner.

To use this library put the following commands early in your code:

`import stdlib_core`  
`import stdlib_cursor`

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](../index.html)

---------------------------------------------------------------

## CursorBottom()

Move the cursor to bottom left

**Usage**: `CursorBottom()`

## CursorDown()

Move the cursor down x rows

**Usage**: `CursorDown(rows)`
## CursorDownOne()

Move the cursor down 1 row

**Usage**: `CursorDownOne()`

## CursorHide()

Hide the cursor

**Usage**: `CursorHide()`

## CursorHome()

Move the cursor to top left (0,0)

**Usage**: `CursorHome()`

## CursorLeft()

Move the cursor left x columns

**Usage**: `CursorLeft(columns)`

## CursorLeftOne()

Move the cursor left 1 column

**Usage**: `CursorLeftOne()`

## CursorRestore()

Restore the cursor position. Only useful after a `CursorSave()`

Note that this is saved in ONE spot, so if you have competing programs
using this, results are unpredictable

**Usage**: `CursorRestore()`

## CursorRight()

Move the cursor right x columns

**Usage**: `CursorRight(columns)`

## CursorRightOne()

Move the cursor right 1 column

**Usage**: `CursorRightOne()`

## CursorSave()

Save the cursor position. Afterwards, use `CursorRestore` to put it back.

Note that this is saved in ONE spot, so if you have competing programs
using this, results are unpredictable

**Usage**: `CursorSave()`

## CursorShow()

Show the cursor.

**Usage**: `CursorShow()`

## CursorToColZero()

Move the cursor to column zero (extreme left)

**Usage:** `CursorToColZero()`

## CursorToLineZero()

Move the cursor to line zero (extreme top)

**Usage:** `CursorToLineZero()`

## CursorToMiddle()

Moves the cursor to the centre of the Terminal

**Usage**: `CursorToMiddle()`

## CursorTop()

A sysnonym for `CursorHome()`
   
Move the cursor to top left (0,0)

**Usage**: `CursorTop()`

## CursorToXY()

Move the cursor to position x, y (col, row)

Note that this is the proper sequence, no matter how much other
BASICs, and even tput itself, insist on (row, col).

**Usage**: `CursorToXY(col, row)`

## CursorUp()

Move the cursor up x rows

**Usage**: `CursorUp(rows)`
## CursorUpOne()

Move the cursor up 1 row

**Usage**: `CursorUpOne()`


---------------------------------------------------------------

[Return to Index](../index.html)

