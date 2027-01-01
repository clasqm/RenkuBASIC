# 3\. Strings

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](./index.html)

---------------------------------------------------------------


A string is a piece of text. String variables end in `$`, string literals are
enclosed in double quotes, and string functions end in `$` when they return a
string.

A string is a sequence of bytes, with no length limit below the available
memory. There is no separate character type: a keyword like `len()` counts
bytes, and most functions here work on bytes, so a UTF-8 text is measured in
bytes rather than in characters. Use `ulen()` when you need the number of
Unicode characters in UTF-8 text. When we say text, we mean 7-bit ASCII - the
letters and numbers you can see on a US-English keyboard . For now, RenkuBASIC
does not play well with Unicode characters. This is something we intend to fix
in future versions.

## Joining strings

The `\+` operator joins strings:

```basic
name$ = "Renku"
print "Hello, " + name$ + "!"
```
`\+` never mixes a number and a string: converting is done with `str$()` and `
val()`.

## Comparing strings

Strings are compared letter by letter. `=`, `<>`, `<`, `>`, `<=` and `>=` all
work and return 1 or 0:

```basic
if ("apple" < "banana") print "apple comes first"
```
Comparison is case sensitive, because uppercase letters sort before lowercase
ones; `lower$()` and `upper$()` help when case should not matter.

## Length and conversion

### len()

`n = len(s$)` returns the number of bytes in `s$`.

```basic
print len("RenkuBASIC"), len("")
```
Prints `10 0`.

### ulen()

`n = ulen(s$)` returns the number of Unicode characters in `s$`. The string is
read as UTF-8 text, so characters outside ASCII count as one character each.

```basic
print len("café"), ulen("café")
```
Prints `5 4`.

### str$()

`s$ = str$(n)` converts a number to a string. An optional second argument is a
format, either in the style of C's `printf` or as a picture of the wanted output
with `\#` for digits.

```basic
print str$(42), str$(pi, "%2.3f"), str$(1000*pi, "##,###.##")
```
Prints `42 3.142 3,141.59`. In the C-style forms, `%f` and `%g` with a width and
precision behave as in C. In the picture forms, `\#` stands for a digit, the
decimal point is a literal `.`, and commas group digits. A third argument
replaces the comma and the point, e.g. `str$(x, "##,###.##", ".,")` for
languages that write `3.141,59`.

If the number does not fit the picture — too many digits before the point — the
format string itself is returned unchanged, so check your formats.

### val()

`n = val(s$)` returns the number at the start of `s$`. Leading spaces are
allowed; if the string does not start with a number, `val()` returns 0.

```basic
print val("12.5"), val(" 7 apples"), val("none")
```
Prints `12.5 7 0`.

### asc()

`n = asc(s$)` returns the character code of the first character of `s$`.

```basic
print asc("A"), asc("a")
```

### uasc() and utf8()

`n = uasc(s$)` returns the Unicode code point of the first character of `s$`.
The string is read as UTF-8 text. `utf8()` is a synonym for `uasc()`.

```basic
print uasc("A"), uasc("葉")
```
Prints `65 33865`.

### chr$()

`s$ = chr$(n)` returns the character with code `n`. The control characters can
also be written with escape sequences inside a literal (see 
[chapter 16](16-Miscellaneous.md#escape-sequences)).

**Table of character codes:**

```
    0 NUL    16 DLE    32      48 0    64 @    80 P    96 `   112 p 
    1 SOH    17 DC1    33 !    49 1    65 A    81 Q    97 a   113 q 
    2 STX    18 DC2    34 "    50 2    66 B    82 R    98 b   114 r 
    3 ETX    19 DC3    35 #    51 3    67 C    83 S    99 c   115 s 
    4 EOT    20 DC4    36 $    52 4    68 D    84 T   100 d   116 t 
    5 ENQ    21 NAK    37 %    53 5    69 E    85 U   101 e   117 u 
    6 ACK    22 SYN    38 &    54 6    70 F    86 V   102 f   118 v 
    7 BEL    23 ETB    39 '    55 7    71 G    87 W   103 g   119 w 
    8 BS     24 CAN    40 (    56 8    72 H    88 X   104 h   120 x 
    9 HT     25 EM     41 )    57 9    73 I    89 Y   105 i   121 y 
   10 LF     26 SUB    42 *    58 :    74 J    90 Z   106 j   122 z 
   11 VT     27 ESC    43 +    59 ;    75 K    91 [   107 k   123 { 
   12 FF     28 FS     44 ,    60 <    76 L    92 \   108 l   124 | 
   13 CR     29 GS     45 -    61 =    77 M    93 ]   109 m   125 } 
   14 SO     30 RS     46 .    62 >    78 N    94 ^   110 n   126 ~ 
   15 SI     31 US     47 /    63 ?    79 O    95 _   111 o   127 DEL 

print "a", chr$(10), "b"
```
Prints `a` and `b` on separate lines because character 10 is LF, which stands
for Line Feed. Of the first 32 characters 10 and 27 are the only ones likely to
be of interest to RenkuBASIC programmers.

### uchr$()

`s$ = uchr$(n)` returns the UTF-8 character with Unicode code point `n` in
decimal. For example, `uchr$(33865)` returns `葉`. For the code point table, see
the [UTF-8 character table](https://www.w3schools.com/charsets/ref_html_utf8.asp).

```basic
print uchr$(33865)
```
Prints `葉`.

## Taking strings apart

String positions count from 1, not from 0.

### left$()

`s$ = left$(text$, n)` returns the first `n` characters of `text$`. It can also
be assigned to, which overwrites those characters in place:

```basic
a$ = "Heiho World!"
left$(a$, 5) = "Hello"
print a$
```
Prints `Hello World!`. Assigning never changes the length of the string.

### right$()

`s$ = right$(text$, n)` returns the last `n` characters, and can be assigned to
in the same way as `left$`.

```basic
print right$("RenkuBASIC", 5)
```
Prints `BASIC`.

### mid$()

`s$ = mid$(text$, start, n)` returns `n` characters beginning at position `start`
. Without the third argument it returns everything to the end of the string. `
mid$` can also be assigned to.

```basic
a$ = "Hello World!"
mid$(a$, 7, 5) = "there"
print a$
```
Prints `Hello there!`.

### uleft$(), uright$() and umid$()

These are the Unicode-aware versions of `left$()`, `right$()` and `mid$()`.
They count positions and lengths in Unicode characters, not bytes. Without the
third argument, `umid$()` returns everything from `start` to the end of the
string.

```basic
print uleft$("café", 3), uright$("café", 2), umid$("café", 2, 2)
```
Prints `caf fé af`.

### instr()

`p = instr(text$, find$)` returns the position of the first occurrence of `find$`
in `text$`, or 0 if it is not there. A third argument sets the position at which
the search starts.

```basic
print instr("abcabc", "bc"), instr("abcabc", "bc", 3), instr("abc", "z")
```
Prints `2 5 0`.

### rinstr()

`p = rinstr(text$, find$)` returns the position of the last occurrence. A third
argument sets where the search starts.

```basic
print rinstr("foofoofoobar", "foo"), instr("foofoofoobar", "foo")
```
Prints `7 1`.

### token()

`n = token(text$, array$())` splits `text$` into words and stores them in a
string array, which is resized as needed (see [chapter 5](05-Arrays.md) for
arrays). Without a third argument, spaces and tabs separate the words; a third
argument is a set of delimiter characters. `token()` never produces empty tokens
and returns their number. Element 0 of the array is unused.

```basic
dim w$(8)
n = token("one,two;three", w$(), ",;")
for i = 1 to n : print w$(i) : next i
```
### split()

`n = split(text$, array$())` is like `token()`, but keeps empty tokens: every
delimiter produces a new token. It returns the number of tokens.

```basic
dim w$(8)
n = split("a,,b", w$(), ",")
print n, " tokens"
```
Prints `3 tokens`.

## Changing the case and the edges

### upper$() and lower$()

### `upper$(s$)` returns the string in upper case, `lower$(s$)` in lower case. Only

ASCII letters are changed. `ucase$()` and `lcase$()` are synonyms for `upper$()`
and `lower$()`.

```basic
print upper$("Renku"), lower$("BASIC")
print ucase$("Renku"), lcase$("BASIC")
```

### uupper$(), uucase$(), ulower$() and ulcase$()

These are the Unicode-aware versions of `upper$()`, `lower$()` and their
synonyms. They change the case of Unicode letters outside ASCII as well.
`uucase$()` is a synonym for `uupper$()`, and `ulcase$()` is a synonym for
`ulower$()`.

```basic
print uupper$("café"), ulower$("CAFÉ")
print uucase$("café"), ulcase$("CAFÉ")
```
Prints `CAFÉ café` on both lines.

### ltrim$(), rtrim$() and trim$()

These remove whitespace (spaces and tabs) from the left end, the right end, or
both ends of a string.

```basic
a$ = "  Hello  "
print "[" + trim$(a$) + "]", "[" + ltrim$(a$) + "]", "[" + rtrim$(a$) + "]"
```
### chomp$()

`chomp$(s$)` removes one trailing newline, if there is one. This is useful for
the output of `system$()`, which ends in a newline (see 
[chapter 8](08-System_interactions.md)).

```basic
print "Hello " + chomp$("world\n") + "!"
```
## Searching with patterns

### glob()

`glob(text$, pattern$)` returns 1 if the whole of `text$` matches `pattern$`. In
a pattern, `*` matches any number of characters (including none) and `?`
matches exactly one. Matching is case sensitive.

```basic
print glob("abc", "a*"), glob("abc", "a?"), glob("abc", "A*")
```
Prints `1 0 0`.

## Replacing text

### htm2utf$()

`s$ = htm2utf$(text$)` converts every HTML numeric character token in `text$`
to the UTF-8 character it stands for. Tokens can be decimal (`&#233;`) or
hexadecimal (`&#xE9;`). Other text stays as it is. `htm2utf()` is accepted as
another name for the same function.

```basic
print htm2utf$("Caf&#233;")
```
Prints `Café`.

### utf2htm$()

`s$ = utf2htm$(text$)` converts every non-ASCII character in `text$` to a
decimal HTML character token, using the Unicode code point. ASCII characters
stay as they are. `utf2htm()` is accepted as another name for the same
function.

```basic
print utf2htm$("Café")
```
Prints `Caf&#233;`.

### str_replace$()

`str_replace$(text$, find$, replace$)` returns `text$` with every occurrence of ```````
find``````$``````` replaced by `replace$```````.

```basic
print str_replace$("one fish, two fish", "fish", "cat")
```
Prints `one cat, two cat`. The function does not change its arguments; assign
the result to a variable if you want to keep it.

## Strings that change themselves

`left$()`, `right$()` and `mid$()` are the only functions that may appear on the
left of an assignment. They never change the length of the string: the
replacement is written over the existing characters, and any excess is
discarded (or the string is padded with spaces if the replacement is shorter,
in which case you may see trailing spaces).

```basic
s$ = "12345678"
mid$(s$, 3, 4) = "abcd"
print s$
```
Prints `12abcd78`.

Another way to do that would be

```basic
s$ = "12345678"
print left$(s$, 2) + "abcd" + mid$(s$, 7)
```
Use whichever form you find more comfortable.

## Unicode-aware string functions

The classical string-handling commands are likely to be faster than the new
Unicode ones, but the Unicode-aware commands work just as well on strings that
are pure ASCII, and the programmer does not need to worry if a Unicode string
has somehow crept into the data. While we are maintaining both sets for now,
it seems likely that in a future version of RenkuBASIC the classical commands
will live on only as synonyms for the Unicode-aware commands.

---------------------------------------------------------------

[Return to Index](./index.html)

