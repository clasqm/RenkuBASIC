# 4\. Loops, conditions and subroutines

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](./index.html)

---------------------------------------------------------------


This chapter covers the statements that decide what runs next: branches, loops,
jumps, and subroutines.

## Conditions

A condition is an ordinary expression. `true` is 1 and `false` is 0, and both
words can be used instead of the numbers:

```basic
ok = true
if (not ok) print "never"
```
`and`, `or` and `not` combine conditions. `!` may be written for `not`, and
parentheses make the grouping clear. Both `and` and `or` stop evaluating as soon
as the result is known (see 
[chapter 1](01-Introduction.html#expressions-and-conditions)).


|Keyword|Meaning|
|---|---|
|`true` |1      |
|`false`|0      |
|`not`, `!`|negate |

```basic
a = 5
if (a > 0 and a < 10) print "single digit"
if (not (a > 10)) print "smaller than eleven"
```
## if

There are two forms. The short form has no `then` and ends at the end of the
line, so only a single line can be conditional:

```basic
if (2 < 3) print "the short form"
```
The long form uses `then` and must be closed with `endif` (or `fi`, or `end if`):

```basic
a = 2
if (a = 1) then
    print "one"
elsif (a = 2)
    print "two"
else
    print "something else"
endif
```
`elsif` may also be written `elseif`, and each `elsif` may carry an optional `
then`. The `else` branch is optional. An `else` may not be followed by a
condition; use `elsif` for that.

### if ... then on one line

`then` may be followed by statements on the same line, in which case `endif` is
still required if the construct is meant to span lines. Keep the two forms
apart and the rule is simple: `then` plus newline needs `endif`; no `then` means
the line only.

## switch

`switch` compares one expression with a series of values. Each branch starts
with `case`, and the whole statement ends with `end switch`. Unlike some BASIC
dialects, a branch does **not** end by itself: use `break` or the next case will
also run.

```basic
n = 3
switch n
    case 1 : print "one" : break
    case 2 : print "two" : break
    default : print "many"
end switch
```
Several `case` labels may share one branch. A `default` branch is optional and
catches everything that did not match a `case`.

```basic
switch n
    case 2 : case 3 : print "two or three" : break
    case 4 : print "four" : break
end switch
```
`case` compares numbers with numbers and strings with strings; the expression of
the `switch` decides which.

## Loops

### for ... next

`for` counts a variable through a range. `step` sets the increment, which may be
negative; the default is 1. `next` may name the variable or not.

```basic
for a = 1 to 5
    print a
next a
```
The bounds and the step are evaluated again on every pass, so they may depend
on the loop variable.

```basic
for a = 10 to 1 step -3
    print a
next
```
### while ... wend

`while` tests its condition before every pass, so the body may run zero times. `
wend` may be written `end while`.

```basic
a = 1
while (a <= 3)
    print a
    a = a + 1
wend
```
### repeat ... until

`repeat` tests its condition after every pass, so the body runs at least once,
and keeps looping **until** the condition becomes true.

```basic
a = 1
repeat
    print a
    a = a + 1
until (a > 3)
```
### do ... loop

`do` and `loop` make an endless loop; leave it with `break` or `goto`.

```basic
a = 1
do
    print a
    a = a + 1
    if (a > 3) break
loop
```
### break and continue

`break` leaves the innermost loop or `switch`. `continue` starts the next pass
of a `for`, `while`, `repeat` or `do` loop immediately; the loop condition is
checked again for `for` and `while`, but not for `repeat` and `do`.

```basic
for a = 1 to 6
    if (mod(a, 2) = 0) continue
    print a
next a
```
Prints the odd numbers `1 3 5`.

## Jumps

`goto` continues at a label or line number; `gosub` also remembers where it came
from, and `return` goes back there.

```basic
goto skip
print "never"
label skip
print "here"
print "before"
gosub hello
print "after"
end
label hello
print "inside"
return
```
Labels are local to the program or library they appear in, so two libraries may
use the same label name. `goto` may leave a loop but must not be used to leave a
subroutine.

`on goto` and `on gosub` choose a target from a list by number. A number of 1 or
less selects the first target; a number beyond the end selects the last one, so
the first and last entries make convenient fallbacks.

```basic
choice = 2
on choice goto first, second, first
label first
print "first"
end
label second
print "second"
```
## Subroutines

`sub` defines a subroutine with a name, an optional parameter list, a body and `
end sub`. A name ending in `$` returns a string; every other name returns a
number.

```basic
print twice(21)

sub twice(n)
    return n * 2
end sub
```
A subroutine may be called before its definition appears, may use `return`
anywhere, and `return` without a value gives 0 or the empty string. Missing
arguments are 0 or `""`.

```basic
print greet$("Renku")

sub greet$(name$)
    return "Hello, " + name$ + "!"
end sub
```
Parameters are always local. Other variables are global unless declared
otherwise:

- `local` makes a variable local to this call, starting at 0 or `""` every time;
- `static` makes a variable local to the subroutine but keeps its value between
  calls;
- arrays may be declared local or static without `dim`.

```basic
count()
count()


sub count()
    static calls
    calls = calls + 1
    print calls
end sub
```
`numparams` (also written `numparam`) holds the number of arguments actually
passed, which lets one subroutine serve several call forms:

```basic
print part$("123456789", 4)
print part$("123456789", 3, 7)

sub part$(a$, startpos, endpos)
    if (numparams = 2) return mid$(a$, startpos)
    return mid$(a$, startpos, endpos - startpos + 1)
end sub
```
`from` and `to` are reserved words (see 
[chapter 16](16-Miscellaneous.html#reserved-words)), which is why the parameters
above are called `startpos` and `endpos`.

A subroutine and an array may not share a name, because `name(...)` is ambiguous
between a call and an element.

## Libraries and import

A library is a `.yab` file that defines subroutines and variables. `import`
loads it; the file name is given without `.yab`.

```basic
import mylib

print mylib.square(5)
```
Subroutines marked with `export` are also available without the library prefix,
unnamed ones only with it:

```basic
export sub square(n)
    return n * n
end sub
```
`import` looks in the current directory, then in `libs` and `subs` below it,
then in the RenkuBASIC settings directory (`/boot/home/config/settings/renkubasic`
) or in the directory given with `\-librarypath` (see 
[chapter 1](01-Introduction.html#command-line-options)).

## Ending the program

`end` stops the program. If a window was opened or the screen was cleared, the
interpreter prints `\---Program done, press RETURN---` and waits, so the output
can be read. `exit` stops immediately and may carry an exit code (see 
[chapter 8](08-System_interactions.html#exit)).

## Interrupts

Ctrl-C normally stops the program with an error. `on interrupt continue` ignores
Ctrl-C until the program ends or `on interrupt break` restores the default.
Using this around a file update is a sensible precaution.

```basic
on interrupt continue
print "critical work"
on interrupt break
```

---------------------------------------------------------------

[Return to Index](./index.html)

