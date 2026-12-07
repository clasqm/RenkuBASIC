# 3. Strings

A string is a piece of text. String variables end in `$`, string literals are
enclosed in double quotes, and string functions end in `$` when they return a
string.

## Joining strings

The `+` operator joins strings:

```basic
name$ = "Renku"
print "Hello, " + name$ + "!"
```

`+` never mixes a number and a string: converting is done with `str$()` and
`val()`.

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

`n = len(s$)` returns the number of characters in `s$`.

```basic
print len("RenkuBASIC"), len("")
```

Prints `10 0`.

### str$()

`s$ = str$(n)` converts a number to a string. An optional second argument is a
format, either in the style of C's `printf` or as a picture of the wanted
output with `#` for digits.

```basic
print str$(42), str$(pi, "%2.3f"), str$(1000*pi, "##,###.##")
```

Prints `42 3.142 3,141.59`. In the C-style forms, `%f` and `%g` with a width
and precision behave as in C. In the picture forms, `#` stands for a digit, the
decimal point is a literal `.`, and commas group digits. A third argument
replaces the comma and the point, e.g. `str$(x, "##,###.##", ".,")` for
languages that write `3.141,59`.

If the number does not fit the picture — too many digits before the point —
the format string itself is returned unchanged, so check your formats.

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

### chr$()

`s$ = chr$(n)` returns the character with code `n`. The control characters can
also be written with escape sequences inside a literal (see
[chapter 16](16-Miscellaneous.md#escape-sequences)).

```basic
print "a", chr$(10), "b"
```

Prints `a` and `b` on separate lines.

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

`s$ = right$(text$, n)` returns the last `n` characters, and can be assigned
to in the same way as `left$`.

```basic
print right$("RenkuBASIC", 5)
```

Prints `BASIC`.

### mid$()

`s$ = mid$(text$, start, n)` returns `n` characters beginning at position
`start`. Without the third argument it returns everything to the end of the
string. `mid$` can also be assigned to.

```basic
a$ = "Hello World!"
mid$(a$, 7, 5) = "there"
print a$
```

Prints `Hello there!`.

### instr()

`p = instr(text$, find$)` returns the position of the first occurrence of
`find$` in `text$`, or 0 if it is not there. A third argument sets the position
at which the search starts.

```basic
print instr("abcabc", "bc"), instr("abcabc", "bc", 3), instr("abc", "z")
```

Prints `2 5 0`.

### rinstr()

`p = rinstr(text$, find$)` returns the position of the last occurrence.
A third argument sets where the search starts.

```basic
print rinstr("foofoofoobar", "foo"), instr("foofoofoobar", "foo")
```

Prints `7 1`.

### token()

`n = token(text$, array$())` splits `text$` into words and stores them in a
string array, which is resized as needed (see
[chapter 5](05-Arrays.md) for arrays). Without a third argument, spaces and
tabs separate the words; a third argument is a set of delimiter characters.
`token()` never produces empty tokens and returns their number. Element 0 of
the array is unused.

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

`upper$(s$)` returns the string in upper case, `lower$(s$)` in lower case.
Only ASCII letters are changed.

```basic
print upper$("Renku"), lower$("BASIC")
```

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

`glob(text$, pattern$)` returns 1 if the whole of `text$` matches `pattern$`.
In a pattern, `*` matches any number of characters (including none) and `?`
matches exactly one. Matching is case sensitive.

```basic
print glob("abc", "a*"), glob("abc", "a?"), glob("abc", "A*")
```

Prints `1 0 0`.

## Replacing text

### str_replace$()

`str_replace$(text$, find$, replace$)` returns `text$` with every occurrence
of `find$` replaced by `replace$`.

```basic
print str_replace$("one fish, two fish", "fish", "cat")
```

Prints `one cat, two cat`. The function does not change its arguments; assign
the result to a variable if you want to keep it.

## Strings that change themselves

`left$()`, `right$()` and `mid$()` are the only functions that may appear on
the left of an assignment. They never change the length of the string: the
replacement is written over the existing characters, and any excess is
discarded (or the string is padded with spaces if the replacement is shorter,
in which case you may see trailing spaces).

```basic
s$ = "12345678"
mid$(s$, 3, 4) = "abcd"
print s$
```

Prints `12abcd78`.
