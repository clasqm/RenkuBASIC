# 1. Introduction

## What RenkuBASIC is

RenkuBASIC is a traditional BASIC interpreter with a modern graphical
interface. It understands the usual BASIC constructs - line numbers, `goto`,
`gosub`, `read`/`data`, string variables ending in `$` - and adds proper
subroutines and functions, libraries, arrays, structured loops, and direct
access to the RenkuOS user interface.

It is based on yab, which in turn is based on yabasic. Programs written for
yab usually run unchanged. RenkuBASIC is the RenkuOS edition: the graphical
commands speak the RenkuOS API, the interpreter registers itself as a RenkuOS
application, and a small launcher stub gives each program its own Deskbar and
"Recent applications" entry (see [Appendix D](Appendix-D.md)).

## Running a program

Write your program in a text editor and save it with the extension `.yab`, for
example `Hello.yab`. Then run it from a Terminal:

```sh
renkubasic Hello.yab
```

A program can also be started from Tracker by making `renkubasic` the program
that opens `.yab` files, or by building a launcher stub for it
(see [Appendix D](Appendix-D.md)).

The interpreter reads the file, compiles it, and runs it. Errors are reported
with the line number and the offending text; nothing runs until the whole
program has been parsed and compiled, so a syntax error anywhere prevents the
program from starting.

## A first program

Save this as `Hello.yab` and run it:

```basic
print "Hello, world!"
name$ = "RenkuBASIC"
print "This is "; name$
```

`print` writes to the Terminal window (see
[chapter 7](07-Console_printing.md)). The second line assigns a string to the
variable `name$`; the `$` marks a string variable, and a variable without it
holds a number.

## Direct mode

Started without a file name, RenkuBASIC reads a program from the keyboard and
runs it as soon as you type Return twice:

```sh
renkubasic
```

This is meant for quick experiments: the program cannot be saved, so use an
editor for anything you want to keep.

## Command-line options

| Option | Meaning |
| --- | --- |
| `-help` | short help, including the two help options below (`-help-usage`, `-help-license`) |
| `-version` | print the version and exit |
| `-execute COMMANDS` | run the commands given as one string, e.g. `renkubasic -execute "print 2+2"` |
| `-check` | compile only and report possible compatibility problems |
| `-docu NAME` | print the embedded documentation of a program or library (see `doc`) |
| `-librarypath DIR` | look for libraries in DIR before the default library directory |
| `-infolevel LEVEL` | how much diagnostic output to show: `debug`, `note`, `warning` (default), `error` or `fatal` |
| `-enter` | wait for Return after the program has finished |
| `--` | everything after this belongs to the program, not to the interpreter |

Options may be abbreviated as long as the abbreviation is unambiguous, so
`-e` means `-execute`.

## Program structure

A program is a sequence of lines. There are no mandatory line numbers, but you
may use them, and `goto` and `gosub` accept either a line number or a label.
One line may hold several statements, separated by a colon:

```basic
a = 1 : b = 2 : print a + b
```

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

### Comments

Three forms of comment exist:

- `rem` at the start of a statement comments out the rest of the line.
- `//` does the same.
- `doc` marks a line as embedded documentation instead of a comment (see
  `doc` in [chapter 8](08-System_interactions.md)).

```basic
rem This whole line is a comment
// This one too
print "comments do not run" // trailing comment
```

## Variables

A variable name may contain letters, digits, dots and underscores, and is not
case sensitive. Two kinds exist:

- numeric variables, for example `count` or `total.price`, which hold a
  floating-point number and start at 0;
- string variables, whose name ends in `$`, for example `name$` or `line$`,
  which hold text and start empty.

```basic
count = 3
count = count + 1
name$ = "Renku"
print name$, " ", count
```

There is no declaration for ordinary variables: assigning to one creates it.
Arrays are the exception and must be dimensioned with `dim`
(see [chapter 5](05-Arrays.md)). Strings and numbers are never mixed
implicitly: use `str$()` and `val()` to convert between them
(see [chapter 3](03-Strings.md)).

## Expressions and conditions

There is no difference between an expression and a condition: a comparison
simply produces 1 for true and 0 for false. That means you can store a
condition in a variable and use any number in an `if`:

```basic
a = 5
ok = a > 3 and a < 10
if (ok) print "in range"
```

`and` and `or` stop evaluating as soon as the result is known, so
`if (a <> 0 and 10/a > 2)` is safe even when `a` is zero. `not` inverts a
condition. See [chapter 4](04-Loops_and-conditions.md) for the full set of
control structures.

## Numeric and string literals

Numbers are written in decimal (`42`, `-1.5`), in hexadecimal with `0x`
(`0xFF`) or in binary with `0b` (`0b1010`). Strings are enclosed in double
quotes. The backslash introduces escape sequences inside strings:

```basic
print "a tab:\there"
print "a quote: \" and a backslash: \\"
print 0xFF, 0b1010
```

The full list of escape sequences is in
[chapter 16](16-Miscellaneous.md#escape-sequences).

## Errors

A run-time error prints a message and stops the program. You can raise one
yourself with `error` (see [chapter 8](08-System_interactions.md)); `exit`
ends the program normally, optionally with an exit code:

```basic
print "before"
error "something went wrong"
print "never reached"
```

## Where to go next

Chapter [2](02-Numbers.md) covers numbers and arithmetic, chapter
[3](03-Strings.md) strings, chapter [4](04-Loops_and-conditions.md) the control
structures and subroutines. The graphical chapters start at
[chapter 9](09-Alerts_and_filepanels.md).
