# 6\. File handling

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](./index.html)

---------------------------------------------------------------


RenkuBASIC reads and writes text through numbered files. `open` gives you a
number, `print #` and `input #` use it, and `close` gives it back.

Compared to some other dialects, RenkuBASIC's file handling facilities are easy
to learn. Trust us, BaCon is much harder! 

You can have a theoretical maximum of 124  files open simultaneously. Please
don't do that. 

## open

The simplest form opens a file for reading:

```basic
open 1, "notes.txt"
line input #1 a$
print a$
close 1
```
The file number may be written with a hash sign, and the mode may be given as a
string or as a `for ... as` clause:

```basic
open "log.txt" for writing as #2
print #2 "a line"
close #2

|```
                    |Mode                |Meaning                                                                 |
|--------------------|------------------------------------------------------------------------|
|`"r"` or `for reading`|read only; the file must exist (the default)                            |
|`"r+"`              |read and write; created if missing, but `print #` does not work, only `poke`|
|`"w"` or `for writing`|write only; created, and an existing file is emptied                    |
|`"a"` or `for appending`|append; created if missing                                              |
|with `b`, e.g. `"rb"`|binary mode instead of text mode                                        |

`open` can also be used as a function. It then returns the file number, or 0 if
the file could not be opened, so it works in a condition. `peek$("error")` tells
you what went wrong, and the codes are listed in 
[chapter 8](08-System_interactions.html#open-and-seek-errors):

```basic
f = open("missing.txt", "r")
if (f = 0) print "could not open: ", peek$("error")
```
If you leave the number out, `open()` picks one and returns it:

```basic
f = open("notes.txt")
print eof(f)
close f
```
However, if you let open() choose the number, it scans only 1–123, so the
automatic picker tops out at 123 channels; #124 is reachable only by naming it
explicitly.

**close**

`close n` closes one file; `close -2` closes every open file. Closing frees the
number for reuse and flushes pending output.

```basic
open "data.txt" for writing as 1
print #1 "one"
close -2
```
Closing unneeded channels as soon as possible is one of the most important
RenkuBASIC skills to learn.

**Writing: print**

`print #n` writes to a file in exactly the way `print` writes to the screen: a
comma separates items with a tab, a trailing semicolon suppresses the newline,
and `using` formats numbers. See [chapter 7](07-Console_printing.html#print).

```basic
open "table.txt" for writing as 1
for i = 1 to 3
    print #1 i, i * i
next i
close 1
```
## freefile

`freefile` returns the lowest file number that is not in use. Use it when you
take over a file number yourself. The result is a number, so `handle = freefile`
works without parentheses too.

```basic
handle = freefile : open "file.txt" for writing as #handle
print #handle "written through the first free channel"
close #handle
```
If every channel is in use, `freefile` returns 0.

## kill, rm and del

`kill filename$` deletes one file completely. `rm` and `del` are synonyms for
`kill`. The name must be a single file: if it contains `*` or `?`, `kill`
deletes nothing and returns 2. `kill` returns:

|Code|Meaning|
|---|---|
|0|the file was deleted|
|1|the file does not exist|
|2|the name contains `*` or `?`, or is not a single file name|
|4|some other failure, for example a directory or no permission|

Both `kill "old.txt"` and `x = kill "old.txt"` are valid.

```basic
x = kill "old.txt"
if (x = 1) print "no such file"
```

## trash

`trash filename$` moves one file to the system trash. Like `kill`, it accepts
only one file name. The return codes are the same as for `kill`: 0 on success,
1 if the file does not exist, 2 if the name contains `*` or `?`, and 4 for any
other failure. `x = trash "old.txt"` is valid.

```basic
x = trash "old.txt"
if (x <> 0) print "could not move the file to the trash: ", x
```

## Reading: input # and line input

`line input #n` reads one complete line, including spaces, without the final
newline. `input #n` reads one item at a time and stops at whitespace, so three
variables take three words from the line.

```basic
open "table.txt"
line input #1 a$
print a$
close 1
open "words.txt" for writing as 1
print #1 "alpha beta"
close 1
open 1, "words.txt"
input #1 first$, second$
print second$, first$
close 1
```
## eof()

`eof(n)` returns 1 when there is nothing left to read, 0 otherwise. Loop with `
while (not eof(n))` to read a whole file:

```basic
open 1, "notes.txt"
while (not eof(1))
    line input #1 a$
    print a$
wend
close 1
```
## seek and tell

`seek #n, position` moves the read/write position. The optional third argument
says what the position counts from: `"begin"` (the default), `"end"` or `"here"`.

`tell(#n)` returns the current position in bytes.

```basic
open 1, "notes.txt"
seek #1, 0, "end"
print "size: ", tell(#1)
close 1
```
Writing at a position overwrites the bytes there; it does not insert them. To
find the size of a file the seek-to-end and tell combination above is the
traditional way, and `BFile_Size$()` (see 
[chapter 8](08-System_interactions.html#bfile_size)) is the direct one.

## Reading and writing single bytes

`peek(n)` returns the next byte of an open file as a number and moves the
position on; at the end of the file it produces an error, so test with `eof()`. `
poke #n, byte` writes one byte. This is how binary files are handled; open them
with a `b` mode.

```basic
open 1, "notes.txt", "rb"
while (not eof(1))
    print peek(1), " "
wend
close 1
```
## Files and the rest of the manual

`peek` and `poke` are described in [chapter 8](08-System_interactions.html#peek),together with the `BFile_*` functions for copying, deleting, linking andmeasuring files, and the `attribute` commands for RenkuOS file attributes. `filepanel` in [chapter 9](09-Alerts_and_filepanels.html#filepanel) asks the user for a file name.


---------------------------------------------------------------

[Return to Index](./index.html)


