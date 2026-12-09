# 1\. Introduction

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](./index.html)

---------------------------------------------------------------


## What RenkuBASIC is

RenkuBASIC is a traditional BASIC interpreter with a modern graphical
interface. It understands the classicall BASIC constructs - line numbers, `goto`
, `gosub`, `read`/`data`, string variables ending in `$` \- and adds proper
subroutines and functions, libraries, arrays, structured loops, and direct
access to the RenkuOS user interface.

It is based on [yab](https://github.com/lorglas/yab), which in turn is based on 
[yabasic](https://github.com/marcIhm/yabasic). Programs written for yab usually
run unchanged. yabasic programs will run as long as they don't invoke the
"graphic-window". RenkuBASIC is the RenkuOS edition of this programming
tradition: the graphical commands speak the RenkuOS API, the interpreter
registers itself as a RenkuOS application, and a small launcher stub gives each
program its own Deskbar and "Recent applications" entry (see 
[Appendix D](Appendix-D.html)).

RenkuBASIC consists of the `renkubasic` executable and the `librenkubasic.so`
library. That's all you really need. There is one interpreter for console and
GUI programs. A program that opens no window behaves like any terminal BASIC;
one that opens a window gets a RenkuOS application, whichever tradition it
uses.  RenkuBASIC can execute this 50-year old CLi code:

![Hammurabi](../manual-images/1.2.png)

and it can create a modern GUI program loaded to the gills with fully
functional widgets:

![AllInOne](../manual-images/1.3.png)

and anything in between.

### Running a program

Write your program in a text editor and save it with the extension `.yab`, for
example `Hello.yab`. Then run it from a Terminal:

```sh
renkubasic Hello.yab
```
A program can also be started from Tracker by making `renkubasic` the program
that opens `.yab` files, or by building a launcher stub for it (see 
[Appendix D](Appendix-D.html)).

The interpreter reads the file, compiles it, and runs it. Errors are reported
with the line number and the offending text; nothing runs until the whole
program has been parsed and compiled, so a syntax error anywhere prevents the
program from starting.

An Integrated Development Environment is a more sophisticated text editor, in
which you can run your program at the touch of a button. RenkuBASIC does not
ship with an IDE. That does not mean that there will never be one, just that
any IDE's we develop for the language will be shipped in separate packages.

## A first program

Save this as `Hello.yab` (or `test.bas`, or whatever you like, really), and run
it:

```basic
print "Hello, world!"
name$ = "RenkuBASIC"
print "This is " + name$
```
![Our first program!](../manual-images/1.0.png)

`print` writes to the Terminal window (see [chapter 7](07-Console_printing.html)
). The second line assigns a string to the variable `name$`; the `$` marks a
string variable, and a variable without it holds a number.

Every RenkuBASIC program is a RenkuOS application, so it has a MIME signature: 
`application/x-vnd.renkubasic-app`, unless the program names its own in a
comment near the top of the file.

```basic
#mimetype "application/x-vnd.Pong.yab"
print "Hello, world!"
name$ = "RenkuBASIC"
print "This is " + name$
```
Other programs use the signature to send this one a message (see `message send`
in [chapter 10](10-Windows.html#message-send)). Two applications cannot share a
signature, so a program that has to run beside another one needs a signature of
its own. The interpreter carries no signature resource, so it never warns about
a mismatch.

## Direct mode

Started without a file name, RenkuBASIC reads a program from the keyboard and
runs it as soon as you type Return twice:

```sh
renkubasic
```
![direct mode](../manual-images/1.1.png)

This is meant for quick experiments: the program cannot be saved, so use an
editor for anything you want to keep.

## Command-line options


|Option            |Meaning                                                                           |
|---|---|
|`\-help`         |short help; `\-help-usage` and `\-help-license` print the usage and the licence |
|`\-version`      |print the version and exit                                                        |
|`\-execute COMMANDS`|run the commands given as one string, e.g. `renkubasic -execute "print 2+2"`      |
|`\-check`        |compile only and report possible compatibility problems                           |
|`\-docu NAME`    |print the embedded documentation of a program or library (see `doc`)              |
|`\-librarypath DIR`|look for libraries in DIR before the default library directory                    |
|`\-infolevel LEVEL`|how much diagnostic output to show: `debug`, `note`, `warning` (default), `error` or `fatal`|
|`\-enter`        |wait for Return after the program has finished                                    |
|`\--`            |everything after this belongs to the program, not to the interpreter              |

Options may be shortened. A short form selects the first option in the
interpreter's own list that it fits, so `\-e` means `\-enter`, not `\-execute`
; write `\-ex` or `\-execute` for the latter.

## Program structure

A program is a sequence of lines. There are no mandatory line numbers, but you
may use them, and `goto` and `gosub` accept either a line number or a label. One
line may hold several statements, separated by a colon:

```basic
a = 1
b = 2
print a + b
```
and

```basic
a = 1 : b = 2 : print a + b
```
are exactly the same piece of code. A colon at the end of a line is allowed. So
is a line containing nothing but a colon.

RenkuBASIC has no line continuation: keep each statement on one line, or
separate several statements with colons.

### Labels

A label is a name on its own line; `goto` and `gosub` jump to it:

```basic
goto skip
print "never printed"
label skip
print "jumped here"
```
**We mention this only for the sake of historical completeness. RenkuBASIC is
capable of modern, structured programming that makes line numbers and GOTO
programming unnecessary. We would have removed labels completely if we could
figure out how else to use the restore command.**

### Comments

Four forms of comment exist:

- `rem` (followed by a space) comments out the rest of the line, wherever it
  appears;
- `//` does the same;
- `\#` does too, but only as the very first character of a line - anywhere else
  a `\#` is a file number;
- `'` works like `\#` and is also only a comment at the very first character of
  a line.

`doc` (also `docu` or `documentation`) marks a line as embedded documentation
instead of a comment (see `doc` in [chapter 8](08-System_interactions.html)).

```basic
rem This whole line is a comment
// This one too
' and this
# and this
print "comments do not run" // trailing comment
print "they are for your eyes only" rem trailing comment
```
## ![comments](../manual-images/1.5.png)

**Variables**

A variable name may contain letters, digits, dots and underscores, and is case
sensitive. `myvariable`, `MyVariable` and `MYVARIABLE` are three different
variables. Here, let me prove it to you.

```basic
myvariable = 1: MyVariable = 2 : MYVARIABLE = 3
print myvariable, MyVariable , MYVARIABLE
```
![case sensitivity](../manual-images/1.4.png)

Keywords like `print`, on the other hand, are case-insensitive. You can use `
PRINT` or `Print` if you prefer. We may address this anomaly in later versions
of RenkuBASIC

Two kinds of variables exist in RenkuBASIC:

- numeric variables, for example `count` or `total.price`, which hold a
  double-precision floating-point number and start as 0 until a different value
  is assigned to them; There is no separate integer variable. Integers are just
  numbers with nothing after the point, and large integers lose precision the
  way any double does.
- string variables, whose name ends in `$`, for example `name$` or `line$`,
  which hold text and start empty.
- for most of this manual we will be using 1-character variable names like a
  and a$. But you can use much longer names, as you can see below. But beware,
  if they get too long you start to make spelling errors when writing them!

```basic
count = 3
count = count + 1
name$ = "Renku"
print name$, " ", count
```
There is no declaration for ordinary variables: assigning to one creates it.
Arrays are the exception and must be dimensioned with `dim` (see 
[chapter 5](05-Arrays.html)). Strings and numbers are never mixed implicitly: use`
str$()` and `val()` to convert between them (see [chapter 3](03-Strings.html)).

Having said that, explicitly declaring variables when you start using them is
good programming practice.

## Expressions and conditions

There is no difference between an expression and a condition: a comparison
simply produces 1 for true and 0 for false. That means you can store a
condition in a variable and use any number in an `if`:

```basic
a = 5
ok = a > 3 and a < 10
if (ok) print "in range"
```
`and` and `or` stop evaluating as soon as the result is known, so `if (a <> 0
and 10/a > 2)` is safe even when `a` is zero. `not` inverts a condition. See 
[chapter 4](04-Loops_and-conditions.html) for the full set of control structures.

## Numeric and string literals

Numbers are written in decimal (`42`, `\-1.5`), in hexadecimal with `0x` (`0xFF`
) or in binary with `0b` (`0b1010`). Strings are enclosed in double quotes. The
backslash introduces escape sequences inside strings:

```basic
print "a tab:\there"
print "a quote: \" and a backslash: \\"
print 0xFF, 0b1010
```
The full list of escape sequences is in 
[chapter 16](16-Miscellaneous.html#escape-sequences).

## Errors

A run-time error prints a message and stops the program. You can raise one
yourself with `error` (see [chapter 8](08-System_interactions.html)); `exit` ends
the program normally, optionally with an exit code:

```basic
print "before"
error "something went wrong"
print "never reached"
```
## Ending a program

`exit n` exits with n. Use `exit 0` for a normal ending.

An uncaught error — a syntax error, a missing file, a runtime error such as
dividing by zero — prints the message and exits nonzero; the interpreter's own
errors name the statement or the missing thing rather than a generic failure.

**Where to go next**

Chapter [2](02-Numbers.html) covers numbers and arithmetic, chapter 
[3](03-Strings.html) strings, chapter [4](04-Loops_and-conditions.html) the control
structures and subroutines. The graphical chapters start at 
[chapter 9](09-Alerts_and_filepanels.html).
---------------------------------------------------------------
[Return to Index](./index.html)


