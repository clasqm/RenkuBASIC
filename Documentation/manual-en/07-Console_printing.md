# 7\. Console printing and input

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](./index.html)

---------------------------------------------------------------


Everything in this chapter happens in the Terminal window in which the program
was started. The screen commands at the end of the chapter need a build with
ncurses support, which the RenkuBASIC package has.

## print

`print` writes its arguments to the screen and then starts a new line. Items
separated by commas are written with a tab between them; items may be numbers
or strings.

```basic
name$ = "Renku"
print "Hello, ", name$, " version ", 1.8
```
A trailing semicolon suppresses the newline, so the next `print` continues on
the same line:

```basic
print "Hello ";
print "world!"
```
A trailing comma leaves the output at a tab stop instead:

```basic
print 1, 2,
print 3
```
`print` with no arguments writes an empty line. The same statement writes to a
file when a `\#` file number follows it, as shown in 
[chapter 6](06-File_handling.html), which covers `print #`.

## print using

`print value using format$` prints a number in a format described in 
[chapter 3](03-Strings.html#str). `using` is exactly equivalent to formatting the
number with `str$()`:

```basic
for i = 1 to 3
    print sqrt(i) using "##.###"
next i
```
A second argument replaces the decimal point and the thousands separator, for
languages that write `3,141.59` as `3.141,59`:

```basic
print 3141.59 using("##,###.##", ".,")
```
## input

`input` asks the user for a value. Its first argument may be a prompt string;
the value is stored in the variable that follows. Without a prompt, a `?` is
printed.

```basic
input "Your name: ", name$
print "Hello, ", name$
```
`input` splits what is typed at whitespace, so reading two variables takes two
words from one line:

```basic
input "Two numbers: ", a, b
print a + b
```
Reading from a file works the same way with a file number after `\#`; see 
[chapter 6](06-File_handling.html), which covers `input #`.

## line input

`line input` reads one whole line, spaces included, and strips the final
newline. This is the right command for names, sentences and file lines.

```basic
line input "Say something: ", text$
print len(text$), " characters"
```
## The screen: clear screen

The advanced screen commands need a cleared screen first. `clear screen` erases
the terminal and switches RenkuBASIC into full-screen mode, in which the cursor
can be placed anywhere. `cls` is a synonym for `clear screen`. Think of it as
the equivalent of `tput init` in a bash script: both serve to activate
`ncurses`.

```basic
clear screen
print "The screen is now ours."
```
After a program that has cleared the screen, the interpreter prints 
`\---Program done, press RETURN---` and waits, so the output can be read (see `
end` in [chapter 4](04-Loops_and-conditions.html#ending-the-program)).

## print at

`print at(x, y)` prints at a position in the cleared screen, counting from 0, 0
in the top left corner. `@` may be written for `at`. Positions beyond the screen
are truncated to its edge. `peek("screenwidth")` and `peek("screenheight")` give
the size of the terminal.

```basic
clear screen
w = peek("screenwidth") - 1
h = peek("screenheight") - 1
print at(w/2, h/2) "middle"
```
The position may be combined with colours; the order is `color` first, then `at`.

## print color

`print color(fore$)` or `print color(fore$, back$)` changes the text colours for
that print. The names are `black`, `white`, `red`, `blue`, `green`, `yellow`, `
cyan` and `magenta`, and may be abbreviated to three letters. `colour` is an
accepted spelling. Colours need `clear screen`.

```basic
clear screen
print color("red") "red text"
print color("black", "yellow") "black on yellow"
```
## print reverse

`print reverse` swaps foreground and background for that print, which makes text
stand out. It needs `clear screen`.

```basic
clear screen
print "normal, "
print reverse "reversed"
```
## inkey$

`inkey$` waits for a key press and returns the key as a string. With an argument
it waits at most that many seconds and returns `""` if nothing was pressed. `
inkey$` needs `clear screen`.

Ordinary keys return themselves; function keys return `f1` to `f24`, and the
special keys return `enter`, `backspace`, `del`, `esc`, `tab`, `up`, `down`, `
left`, `right`, `home`, `end`, `ins`, `scrnup` and `scrndown`. Mouse input in a
graphical window is described in [chapter 10](10-Windows.html#mouse).

```basic
clear screen
print "Press a key, or wait three seconds."
k$ = inkey$(3)
print "You pressed: ", k$
```
## getscreen$() and putscreen

`getscreen$(x1, y1, x2, y2)` copies a rectangle of the screen into a string, and `
putscreen s$, x, y` draws such a string back at a position. Both need `clear
screen`.

```basic
clear screen
print "Hello"
s$ = getscreen$(0, 0, 5, 1)
putscreen s$, 10, 5
```
## peek and the terminal

`peek("screenwidth")` and `peek("screenheight")` return the size of the terminal
in characters. Their counterpart `peek$()` and the other `peek` targets are
described in [chapter 8](08-System_interactions.html#peek).

---------------------------------------------------------------

[Return to Index](./index.html)


