# 8\. System interactions

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](./index.html)

---------------------------------------------------------------


## Running other programs

### system()

`system(command$)` hands a command to the shell and returns its exit code. The
command's output is not shown; use `system$()` if you want it. `sys()` is a
synonym for `system()`.

```basic
if (system("mkdir " + dir$) <> 0) error "could not create the directory"
```
### system$()

`system$()` runs a command and returns its entire output as one string,
including the final newline. `shell()`, `sys$()` and `shell$()` are synonyms
for `system$()`. `chomp$()` removes the newline (see 
[chapter 3](03-Strings.html#chomp)).

```basic
print "Today is ", chomp$(system$("date"))
```
some Posix commands have switches of their own that inhibit the newline.

**launch**

`launch file$` opens a file with the application RenkuOS associates with its
type. A URL or an e-mail address works too.

```basic
launch "https://wayofrenkuos.miraheze.org"
```
## Date and time

### date$

`date$` (without parentheses) returns a fixed-width string of six fields
separated by hyphens: weekday number (0 = Sunday), month number, day of the
month, four-digit year, abbreviated weekday name and abbreviated month name.

```basic
dim f$(6)
n = split(date$, f$(), "-")
print f$(4), "-", f$(2), "-", f$(3)
```
### time$

`time$` (or `time$()`) returns four hyphen-separated fields: hours, minutes,
seconds and the number of seconds since the program started. The first three
are zero-padded to two digits.

```basic
print "The time is ", left$(time$, 8)
```
### sleep, pause and wait

`sleep n`, `pause n` and `wait n` are three names for the same command: wait `n`
seconds, where `n` may be fractional. A sleep cannot be interrupted, but `
inkey$(n)` waits for a key for at most `n` seconds (see 
[chapter 7](07-Console_printing.html#inkey)).

```basic
print "Please wait ..."
sleep 1.5
print "done"
```
## Ending and failing

### exit

`exit` stops the program immediately. `exit n` also returns the exit code `n` to
the shell.

```basic
print "leaving now"
exit 1
```
### error

`error message$` prints a RenkuBASIC error with the current line number and
stops the program. Use it to reject input or impossible states.

```basic
a = 12
if (a > 10) error "value out of range: " + str$(a)
```
### iscomputeron

`iscomputeron` is 1 while the computer is on. It exists for endless loops that
should look odd; in practice, use `while (1)` instead.

```basic
while (iscomputeron)
    sleep 1
wend
```
## peek, peek$ and poke

### peek

`peek` reads numbers from the interpreter and the system. Its argument selects
what to read:


|Argument                       |Returns                                            |
|---|---|
|`peek(n)`                      |the next byte of open file `n`                     |
|`"screenwidth"`, `"screenheight"`|terminal size in characters, after `clear screen`  |
|`"desktopwidth"`, `"desktopheight"`|desktop size in pixels                             |
|`"menuheight"`                 |menu bar height in pixels                          |
|`"scrollbarwidth"`             |width of a vertical scrollbar in pixels            |
|`"tabheight"`                  |height of a tab in a tab view in pixels            |
|`"argument"`                   |number of arguments left for the program           |
|`"isbound"`                    |always 0 in RenkuBASIC, which has no bound programs|
|`"version"`                    |the major version number                           |
|`"loudness"`                   |the current system volume                          |
|`"error"`                      |the number of the last `open`/`seek` error (see below)|

```basic
print "Desktop: ", peek("desktopwidth"), "x", peek("desktopheight")
```
### peek$()

`peek$` reads strings:


|Argument             |Returns                                  |
|---|---|
|`peek$("os")`        |the name of the operating system, `RenkuOS`|
|`peek$("version")`   |the full version string                  |
|`peek$("infolevel")` |`debug`, `note`, `warning`, `error` or `fatal`|
|`peek$("error")`     |a description of the last `open`/`seek` error|
|`peek$("library")`   |the library this statement is in         |
|`peek$("env", name$)`|the value of an environment variable     |
|`peek$("argument")`  |the next argument given to the program   |
|`peek$("refsreceived")`|the file a data file was opened with     |
|`peek$("loudness")`  |the volume as a string                   |

```basic
while (peek("argument"))
    print peek("argument"), ": ", peek$("argument")
wend
```
Arguments are those given after the program file: in `renkubasic app.yab one two`
, `peek$("argument")` returns `one` and then `two`, and `peek("argument")`
counts down from 2. Use this for command-line options:

```basic
print "Hello, ", peek$("argument")
```
### poke

`poke` changes things `peek` can read:

- `poke "infolevel", "debug"` changes how much the interpreter reports;
- `poke #n, byte` writes one byte to open file `n`.

```basic
poke "infolevel", "note"
print "notes are now shown"
poke "infolevel", "warning"
```
### peek and poke with files

`peek(n)` returns the next byte of file `n` and moves the position on; `eof(n)`
tells you when there is nothing left. `poke #n, value` writes one byte. This is
how to copy a file byte by byte, and how to handle binary files opened with a `b`
mode (see [chapter 6](06-File_handling.html)).

```basic
open "a.txt" for reading as 1
open "b.txt" for writing as 2
while (not eof(1))
    poke #2, peek(1)
wend
close -2
```
### Open and seek errors

When `open` or `seek` is used as a condition, a failure does not stop the
program, and `peek("error")` (a number) or `peek$("error")` (a message) explain
it.


|Code|Meaning                            |
|---|---|
|2   |that file number is already in use |
|3   |not a valid file mode              |
|4   |could not open the file            |
|5   |too many open files                |
|9   |invalid stream number              |
|10  |seek could not position the file   |
|11  |seek on a file that is not open    |
|12  |seek mode is not `begin`, `end` or `here`|

```basic
if (open(1, "missing.txt") = 0) print peek$("error")
```
## The clipboard

### clipboard copy and clipboard paste$

`clipboard copy text$` puts a string on the system clipboard, replacing what was
there. `clipboard paste$` returns the clipboard's contents as a string.

```basic
clipboard copy "written by RenkuBASIC"
print clipboard paste$
```
## Files and directories

These functions work on files by name instead of through numbered streams, and
they complement the commands in [chapter 6](06-File_handling.html). All of them
return strings.

### Directory constants and currentdir$

RenkuBASIC sets these read-only string constants when it starts. The program
cannot change them. Every path comes without a trailing slash and without a
trailing newline.

|Constant|Value|
|---|---|
|`programdir$`|the directory that contains the current program, for example `/boot/home/Desktop`; empty in direct mode|
|`startdir$`|the directory from which the program was started; empty in direct mode|
|`bindir$`|the directory that contains the `renkubasic` executable|
|`syslibdir$`|the directory that contains the `librenkubasic.so` library|
|`userlibdir$`|the directory that contains the RenkuBASIC libraries, such as the standard libraries|
|`desktopdir$`|the desktop directory (`B_DESKTOP_DIRECTORY`)|
|`trashdir$`|the system trash directory (`B_TRASH_DIRECTORY`)|
|`tempdir$`|the system temporary directory (`B_SYSTEM_TEMP_DIRECTORY`)|

Direct mode is running RenkuBASIC without a program file. `currentdir$` is a
string variable, not a constant. It holds the active directory, like
`chomp$(system$("pwd"))`, and it is read again every time you use it. If a
program assigns to it, the next use still returns the active directory. All
these names are case-insensitive.

```basic
print "program: ", programdir$
print "started in: ", startdir$
print "now in: ", currentdir$
print "temp: ", tempdir$
```


|Function                          |Returns                                                      |
|---|---|
|`BFILE_SIZE$(file$)`              |the size of a file, e.g. `12.5 KB`                           |
|`BDIR_SIZE$(path$)`               |the total size of a directory                                |
|`BFILE_COPY$(source$, destination$)`|`3:File copied` on success, otherwise an error code and message|
|`BFILE_LINK$(target$, link$)`     |`3:Symlink created: ...`, otherwise an error code and message|
|`BFILE_DIR_EXISTS$(path$)`        |`1` if the file or directory exists, `0` if not              |
|`BFILE_DELETE$(path$)`            |`1` if the file or empty directory was deleted, `0` if not   |

### BFILE\_SIZE$()

```basic
print "size: ", BFILE_SIZE$("/boot/system/bin/renkubasic")
```
### BDIR\_SIZE$()

```basic
print "home directory: ", BDIR_SIZE$("/boot/home")
```
### BFILE\_COPY$()

```basic
print BFILE_COPY$("a.txt", "b.txt")
```
### BFILE\_LINK$()

```basic
print BFILE_LINK$("/boot/home/a.txt", "/boot/home/b.txt")
```
### BFILE\_DIR\_EXISTS$()

```basic
if (BFILE_DIR_EXISTS$("/boot/home") = "1") print "home exists"
```
### BFILE\_DELETE$()

```basic
print BFILE_DELETE$("/boot/home/old.txt")
```
## File attributes

RenkuOS stores attributes next to a file's contents. The `attribute` commands
read and write them; the attribute name may contain a namespace such as `
Media:Width`.

### attribute set

`attribute set type$, name$, value$, file$` sets an attribute, replacing it if
it exists. The type is one of `String`, `Int`, `i8`, `u8`, `i16`, `u16`, `i32`, `
u32`, `i64`, `u64`, `Double`, `Float`, `Mime`, `Bool` or `Time`.

```basic
attribute set "String", "MyApp:Comment", "written by RenkuBASIC", "notes.txt"
```
### attribute get$

`value$ = attribute get$ name$, file$` returns an attribute as a string. An
empty name returns a list of all attributes and their types; empty name and
empty file name return the program's directory.

```basic
print attribute get$ "", "notes.txt"
```
### attribute get

`value = attribute get name$, file$` returns the numeric value of an attribute,
which is 1 or 0 for `Bool` attributes.

```basic
if (attribute get "BEOS:PREF_APP", "notes.txt") print "has a preferred app"
```
### attribute clear

`attribute clear name$, file$` deletes an attribute.

```basic
attribute clear "MyApp:Comment", "notes.txt"
```
## Threads

### thread get

`id = thread get option$, program$` finds a running program. With `"teamid"` the
program is a full command line; with `"threadid"` it is a program name. The
function returns -1 if nothing matches.

```basic
print thread get "teamid", "/boot/system/bin/renkubasic"
```
### thread remove

`thread remove option$, id` kills a team or a thread and returns 1 on success.
This can crash your system: use it only when you know what you are doing.

```basic
id = thread get "teamid", "/boot/home/kamikaze.yab"
print thread remove "teamid", id
```
## Localization

These commands translate the strings of your program into the user's language
using catalog files.

### localize

`localize` turns automatic translation on for the strings of windows, widgets
and menus; `localize catalog$` names the catalog to use, for example `
x-vnd.myprogram`.

```basic
localize "x-vnd.myprogram"
window open 100,100 to 300,200, "Win", "Win"
window close "Win"
```
Catalogs live in `/boot/system/data/locale/catalogs` (installed) or `
/boot/home/config/non-packaged/data/locale/catalogs` (during development), in a
directory named after the catalog, with one file per language such as `en.catalog`
and `de.catalog`. Each line of a catalog has the original string and its
translation, both in quotes:

```
# English        German
"File"           "Datei"
"Quit"           "Beenden"
```
### localize stop

`localize stop` turns automatic translation off again. Widgets may not work
correctly until localization is turned back on, so use this only for a good
reason.

```basic
localize stop
print "untranslated from here on"
```
### translate$()

`translate$(text$)` translates one string using the active catalog. Use it for
messages that come back to you already translated, such as menu messages.

```basic
print translate$("File")
```
### language$

`language$` returns the current system language as a two-letter code, for
example `en`, `de` or `fr`. Use it to choose translated messages or files.

```basic
a$ = language$
if (a$ = "de") print "Hallo"
```
### LANGUAGE_AVAILABLE$()

`LANGUAGE_AVAILABLE$(option$)` lists the installed languages. `"code"` gives
codes such as `en-EN`, `"realname"` gives names such as `English (Europe)`, and `
"CD_with_index"` or `"RN_with_index"` prefix each entry with a number.

```basic
print LANGUAGE_AVAILABLE$("code")
```
### TIMEZONES_AVAILABLE$ and DEFAULTTIMEZONE

`TIMEZONES_AVAILABLE$` lists the time zones known to the system. `DEFAULTTIMEZONE`
returns the current time zone as a number.

```basic
print DEFAULTTIMEZONE
```
## Embedded documentation

### doc

`doc` starts a comment that is collected instead of ignored: the text ends up in
the `docu$()` array, and `renkubasic -doc program.yab` prints it. `docu` and `
documentation` are accepted as well.

```basic
doc  This program adds two numbers.
doc  It is an example of embedded documentation.
input "First: ", a
input "Second: ", b
print a + b
```
### docu$()

`docu$()` holds the collected documentation, one line per entry, starting at
index 1. `arraysize(docu$(), 1)` gives the number of lines.

```basic
for i = 1 to arraysize(docu$(), 1)
    print docu$(i)
next i

docu  A line of documentation.
```

---------------------------------------------------------------

[Return to Index](./index.html)


