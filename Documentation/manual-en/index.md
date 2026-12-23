# RenkuBASIC user manual

RenkuBASIC is a BASIC interpreter for RenkuOS. It is based on yab, which in
turn is based on yabasic; the language is largely compatible with both, and
this manual describes RenkuBASIC as it is today.

Each chapter explains a group of related keywords and functions. Every entry
gives the syntax, what the command does, and a short program you can save to a 
`.yab` file and run with `renkubasic`. Examples only use features explained
earlier in the manual wherever that is possible; where it is not, the text
links to the chapter that explains them.

## Chapters

1.  [Introduction](01-Introduction.html) \- running programs, the language at a
    glance, comments, variables, direct mode.
2.  [Numbers](02-Numbers.html) \- arithmetic, numeric functions, bit operations,
    random numbers and number conversion.
3.  [Strings](03-Strings.html) \- string variables, joining and comparing
    strings, extracting and searching text, conversion and formatting.
4.  [Loops, conditions and subroutines](04-Loops_and-conditions.html) \- `if`, `
    switch`, the loop statements, `goto`, `gosub`, `sub` and libraries.
5.  [Arrays and data](05-Arrays.html) \- `dim`, array references, `data`/`read`,
    array bounds and erasing arrays.
6.  [File handling](06-File_handling.html) \- opening, reading and writing files, `
    eof`, `seek`, `tell` and file attributes.
7.  [Console printing and input](07-Console_printing.html) \- `print`, `input`,
    formatting with `using`, screen colours and cursor placement, `inkey$`.
8.  [System interactions](08-System_interactions.html) \- running other programs,
    date and time, waiting, `peek`/`poke`, the clipboard, file functions,
    localization and embedded documentation.
9.  [Alerts and file panels](09-Alerts_and_filepanels.html) \- `alert` and `
    filepanel`.
10. [Windows](10-Windows.html) \- opening, closing and controlling application
    windows, and getting messages from them.
11. [Views and drawing](11-Views.html) \- views, boxviews, canvases, split and
    tab views, and the `draw` commands.
12. [Widgets](12-Widgets.html) \- buttons, checkboxes, sliders, text controls and
    the other single controls.
13. [List widgets](13-List-widgets.html) \- listboxes, dropboxes, columnboxes and
    treeboxes.
14. [Menus](14-Menus.html) \- menu bars, submenus and pop-up menus.
15. [Media handling](15-Media_handling.html) \- bitmaps, sound and printing.
16. [Miscellaneous](16-Miscellaneous.html) \- executing code, reserved words,
    escape sequences and other odds and ends.
17. The [Standard Library](17-Standard_library.html) \- a rather pompous name for
    a collection of routines

## Appendices

- [Appendix A](Appendix-A.html) \- every command and function, alphabetically,
  with links to the chapter that discusses it.
- [Appendix B](Appendix-B.html) \- commands and functions unique to RenkuBASIC.
- [Appendix C](Appendix-C.html) \- yab commands and functions removed from
  RenkuBASIC.
- [Appendix D](Appendix-D.html) \- the `rkb_launcher` stub.

