# 16\. Miscellaneous

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](./index.html)

---------------------------------------------------------------

## Escape sequences

Inside a string literal, a backslash introduces a special character. These
sequences are replaced when the program is read, so `len("\n")` is 1.


|Sequence|Character                              |
|---|---|
|`\n`   |newline                                |
|`\t`   |tab                                    |
|`\v`   |vertical tab                           |
|`\b`   |backspace                              |
|`\r`   |carriage return                        |
|`\f`   |form feed                              |
|`\a`   |bell                                   |
|`\\`  |backslash                              |
|`\'`   |single quote                           |
|`\"`   |double quote                           |
|`\xHEX`|the character with hexadecimal code HEX|

```basic
print "two\nlines"
print "a\ttab"
print "\x41 is A"
```
Because `\` is an escape character, a backslash in a path must be doubled.
RenkuOS paths use `/`, so this matters mainly for text that is not a path.

Input read with `input` or `line input` is not affected by escape sequences:
only literal strings are.

![escapes](../manual-images/16.0.png)

## Separators and comments

`:` separates statements on one line:

```basic
a = 1 : b = 2 : print a + b
```
Four comment styles exist: `rem` and `//` anywhere on a line, and `\#` and `'`
only as the very first character of a line. A `\#` elsewhere is a file number or
a syntax error, and a `'` elsewhere makes the line a syntax error.

```basic
# a whole-line comment
' and a second one
rem another one
print "code" // and a trailing comment
```
`doc` (also written `docu` or `documentation`) is a comment that the compiler
collects separately, so that documentation can live inside the program; see 
[chapter 8](08-System_interactions.html#embedded-documentation).

## Generating code while the program runs

RenkuBASIC can compile and run code that was not in the file, which is useful
when the code comes from the user.

### compile

`compile(code$)` compiles a piece of code and makes it part of the running
program. Compiled subroutines stay for the rest of the program's life; there is
no way to remove them.

```basic
compile("sub double(n):return n*2:end sub")
print double(21)
```
### execute and execute$

`execute(name$, args...)` calls a numeric subroutine whose name is in a string; `
execute$()` does the same for a string subroutine. This is the only way to call
a subroutine whose name is not known when the program was written, for instance
one just created with `compile()`.

```basic
compile("sub addit(a,b):return a+b:end sub")
print execute("addit", 2, 3)
print execute$("greet$", "Renku")
sub greet$(name$)
    return "Hello, " + name$ + "!"
end sub
```
Almost always you should just write the subroutine's name directly; use `execute`
when the name is data.

## nano

`nano file$` opens `file$` in the nano text editor in the current Terminal
window. Without an argument, `nano` starts the editor with no file loaded. If
the program has no Terminal window (a GUI program), a new Terminal window opens.
`nano` returns 0 on success and 1 on failure; `x = nano` is valid.

```basic
x = nano "notes.txt"
if (x <> 0) print "nano did not start"
```

## expander

`expander file$` opens `file$` in Expander, the RenkuOS archive tool
(`/boot/system/apps/Expander`). Without an argument it opens Expander with no
file loaded. `expander` returns 0 on success and 1 on failure; `x = expander`
is valid.

```basic
x = expander "archive.zip"
```

## screenblanker

`screenblanker` activates the current RenkuOS screen saver immediately. It
works on the whole screen, not only on a Terminal, and the screen saver may
take a moment to give control back. `screenblanker` returns 0 on success and 1
on failure; `x = screenblanker` is valid.

```basic
x = screenblanker
if (x <> 0) print "could not start the screen saver"
```

## screenshot destination$

`screenshot destination$` takes a screenshot of the entire screen and saves it
as a PNG file. The keyword returns 0 on success and 1 on failure; both
`screenshot destination$` and `x = screenshot destination$` are valid.

- If `destination$` is `"clipboard"`, the screenshot goes to the system
  clipboard in PNG format.
- If `destination$` is a file path, the screenshot is saved to that file. The
  format is always PNG: another extension is removed and `.png` is added when
  needed.
- If `destination$` is empty, a file panel opens. It starts in the desktop
  directory and suggests the name `screenshot.png`.

```basic
x = screenshot tempdir$ + "/desktop.png"
if (x <> 0) print "screenshot failed"
screenshot "clipboard"
```

The `screenshot x1, y1 to x2, y2, bitmap$` command in
[chapter 15](15-Media_handling.html#screenshot) copies part of the desktop into
a bitmap variable instead.

## stylededit

`stylededit file$` opens `file$` in StyledEdit
(`/boot/system/apps/StyledEdit`). Without an argument, `stylededit` opens
StyledEdit with no file loaded. No file type check is done on `file$`.
StyledEdit starts as an external program, and control and focus return to the
RenkuBASIC program. `stylededit` returns 0 on success and 1 on failure;
`x = stylededit` is valid.

```basic
x = stylededit "notes.txt"
```

## lpe

`lpe file$` opens `file$` in the Pe text editor
(`/boot/system/apps/Pe/Pe`). Without an argument, `lpe` opens Pe with no file
loaded. No file type check is done on `file$`. Pe starts as an external program,
and control and focus return to the RenkuBASIC program. `lpe` returns 0 on
success and 1 on failure; `x = lpe` is valid.

```basic
x = lpe "notes.txt"
```

## pdf

`pdf file$` opens `file$` in the system default PDF viewer. Without an
argument, `pdf` opens the viewer with no file loaded. No file type check is
done on `file$`. The viewer starts as an external program, and control and
focus return to the RenkuBASIC program. `pdf` returns 0 on success and 1 on
failure. It also returns 1 if no default application is defined for PDF files;
`x = pdf` is valid.

```basic
x = pdf "manual.pdf"
```

## html

`html file$` opens `file$` in the system default `text/html` viewer. This is
the application set to open HTML files, not the application set to open URLs.
Without an argument, `html` opens the viewer with no file loaded. No file type
check is done on `file$`. The viewer starts as an external program, and control
and focus return to the RenkuBASIC program. `html` returns 0 on success and 1 on
failure. It also returns 1 if no default application is defined for HTML files;
`x = html` is valid.

```basic
x = html "page.html"
```

The document commands below look for a program in a fixed list. They use the
preferred program if it exists. If it does not exist, they try fallback1, then
fallback2, and so on. Run `renkubasic --fallbacks` to print the list of all
document commands and their preferred and fallback programs.

## docx

`docx file$` opens `file$` in the first program in its list that exists:

1. preferred: `/boot/system/apps/LibreOffice/LibreOffice Writer`
2. fallback1: `/boot/system/apps/Calligra/Words`
3. fallback2: `/boot/system/apps/PureWriter/PureWriter`
4. fallback3: `/boot/system/apps/Ixel`

Without an argument, `docx` opens the program with no file loaded. No file
type check is done on `file$`. The program starts as an external program, and
control and focus return to the RenkuBASIC program. `docx` returns 0 on
success and 1 on failure. It also returns 1 if no program in the list exists;
`x = docx` is valid.

```basic
x = docx "report.docx"
```

## xlsx

`xlsx file$` opens `file$` in the first program in its list that exists:

1. preferred: `/boot/system/apps/LibreOffice/LibreOffice Calc`
2. fallback1: `/boot/system/apps/Calligra/Sheets`
3. fallback2: `/boot/system/apps/Atomo123/Atomo123`

Without an argument, `xlsx` opens the program with no file loaded. No file
type check is done on `file$`. The program starts as an external program, and
control and focus return to the RenkuBASIC program. `xlsx` returns 0 on
success and 1 on failure. It also returns 1 if no program in the list exists;
`x = xlsx` is valid.

```basic
x = xlsx "sheet.xlsx"
```

## pptx

`pptx file$` opens `file$` in the first program in its list that exists:

1. preferred: `/boot/system/apps/LibreOffice/LibreOffice Impress`
2. fallback1: `/boot/system/apps/Calligra/Stage`

Without an argument, `pptx` opens the program with no file loaded. No file
type check is done on `file$`. The program starts as an external program, and
control and focus return to the RenkuBASIC program. `pptx` returns 0 on
success and 1 on failure. It also returns 1 if no program in the list exists;
`x = pptx` is valid.

```basic
x = pptx "slides.pptx"
```

## odt

`odt file$` opens `file$` in the first program in its list that exists:

1. preferred: `/boot/system/apps/LibreOffice/LibreOffice Writer`
2. fallback1: `/boot/system/apps/Calligra/Words`
3. fallback2: `/boot/system/apps/PureWriter/PureWriter`
4. fallback3: `/boot/system/apps/Zwriter`

Without an argument, `odt` opens the program with no file loaded. No file
type check is done on `file$`. The program starts as an external program, and
control and focus return to the RenkuBASIC program. `odt` returns 0 on
success and 1 on failure. It also returns 1 if no program in the list exists;
`x = odt` is valid.

```basic
x = odt "document.odt"
```

## ods

`ods file$` opens `file$` in the first program in its list that exists:

1. preferred: `/boot/system/apps/LibreOffice/LibreOffice Calc`
2. fallback1: `/boot/system/apps/Calligra/Sheets`
3. fallback2: `/boot/system/apps/Atomo123/Atomo123`

Without an argument, `ods` opens the program with no file loaded. No file
type check is done on `file$`. The program starts as an external program, and
control and focus return to the RenkuBASIC program. `ods` returns 0 on
success and 1 on failure. It also returns 1 if no program in the list exists;
`x = ods` is valid.

```basic
x = ods "sheet.ods"
```

## odp

`odp file$` opens `file$` in the first program in its list that exists:

1. preferred: `/boot/system/apps/LibreOffice/LibreOffice Impress`
2. fallback1: `/boot/system/apps/Calligra/Stage`

Without an argument, `odp` opens the program with no file loaded. No file
type check is done on `file$`. The program starts as an external program, and
control and focus return to the RenkuBASIC program. `odp` returns 0 on
success and 1 on failure. It also returns 1 if no program in the list exists;
`x = odp` is valid.

```basic
x = odp "slides.odp"
```

## odg

`odg file$` opens `file$` in the first program in its list that exists:

1. preferred: `/boot/system/apps/LibreOffice/LibreOffice Draw`
2. fallback1: `/boot/system/apps/Calligra/Karbon`

Without an argument, `odg` opens the program with no file loaded. No file
type check is done on `file$`. The program starts as an external program, and
control and focus return to the RenkuBASIC program. `odg` returns 0 on
success and 1 on failure. It also returns 1 if no program in the list exists;
`x = odg` is valid.

```basic
x = odg "drawing.odg"
```

## xcf

`xcf file$` opens `file$` in GIMP. Without an argument, `xcf` opens GIMP with
no file loaded. No file type check is done on `file$`. GIMP starts as an
external program, and control and focus return to the RenkuBASIC program. `xcf`
returns 0 on success and 1 on failure. It also returns 1 if `gimp` cannot be
started; `x = xcf` is valid.

This is a temporary workaround. There is no MIME type for `.xcf` files, so the
command calls `gimp` directly with a system call. This will be replaced with a
MIME-based call later.

```basic
x = xcf "image.xcf"
```

## psd

`psd file$` opens `file$` in GIMP. Without an argument, `psd` opens GIMP with
no file loaded. No file type check is done on `file$`. GIMP starts as an
external program, and control and focus return to the RenkuBASIC program. `psd`
returns 0 on success and 1 on failure. It also returns 1 if `gimp` cannot be
started; `x = psd` is valid.

This is a temporary workaround. The command calls `gimp` directly with a system
call. This will be replaced with a MIME-based call later.

```basic
x = psd "image.psd"
```

## view replicant

`view replicant id$` makes the view `id$` a replicant container. A replicant can
then be dragged onto the view. The replicant stays inside the bounds of the
view. The view must already exist.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
view 10, 10 to 190, 190, "Shelf", "Main"
view replicant "Shelf"
```

## window replicant

`window replicant id$` makes the whole window `id$` a replicant. A small drag
handle appears in the lower left corner of the window. Drag the handle to the
Desktop or to another replicant container to make a copy of the window contents.
The window must already exist. Drawn shapes and text, and child views, are
copied to the replicant. Bitmap drawings are not copied.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
window replicant "Main"
```

## Reserved words

Every command and function name is a keyword and cannot be used as a variable
name. The complete list is in [Appendix A](Appendix-A.html); the names that are
easiest to trip over are `to`, `at`, `color`, `count`, `text`, `line`, `set`, `
get`, `send`, `save`, `new`, `add`, `remove`, `sort`, `select`, `expand`, `
collapse` and `scale`, which look like ordinary words until the compiler refuses
them as variables.

Function names ending in `$` are distinct from the numeric ones: `get` and `get$`
are two different functions, and a variable may be named `getter$` because that
is not a keyword.

Some identifiers that look like variables are also reserved: `argument`, `debug`
, `fatal`, `infolevel`, `library`, `main`, `note`, `os`, `screen`, `screenheight`
, `screenwidth`, `version`, `warning`, plus the key names returned by `inkey$`
and `keyboard message$()` such as `up`, `down`, `left`, `right`, `home`, `end`, `
ins`, `del`, `esc`, `enter`, `backspace`, `tab`, `scrnup`, `scrndown` and `f1`
to `f24`.

## Odds and ends

- `to` is both the upper bound in `for` loops and the separator between two
  points in drawing commands: `draw line 10,10 to 100,100, "Main"`.
- `;` at the end of `print` suppresses the newline; `,` moves to the next tab
  stop.
- `\--` as the only argument of a menu or popup menu item is a separator line.
- A program may start with a shebang line, `\#!/boot/system/bin/renkubasic`, to
  be run directly from a Terminal; the `\#` must be the first character.
  
---------------------------------------------------------------
  
[Return to Index](./index.html)


