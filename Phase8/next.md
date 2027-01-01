# Enhancements

This is a disorganized list of future enhancements. Actual scheduled upgrades will have a date embedded in the filename

## Adjustments to previous changes

- for the following commands `pdf html docx xlsx pptx odt ods odp odg xcf psd` add an optional second parameter that overrides the usual program
- for example `html "index.html", "netsurf"` will attempt to load index.html in the program "netsurf" instead of the default html viewer.
- Adjust the documentation in /Documentation/manual-en/16-Miscellaneous.md accordingly
- At this stage, do not translate into the French, Italian and German documentation sets.

### changedir directory$, synonym cd 

- changes the current working directory
- write manual entry for this keyword in /Documentation/manual-en/06-File_handling.md and update /Documentation/manual-en/Appendix-A.md and /Documentation/manual-en/Appendix-B.md
- At this stage, do not translate into the French, Italian and German documentation sets.

### makedir directory$, synonyms md, mkdir 

- creates a directory
- equivalent to system command `mkdir -p`
- write manual entry for this keyword in /Documentation/manual-en/06-File_handling.md and update /Documentation/manual-en/Appendix-A.md and /Documentation/manual-en/Appendix-B.md
- At this stage, do not translate into the French, Italian and German documentation sets.


### a$ = load$(filename$)

- returns a string with the content of text file filename$ in one step
- write manual entry for this keyword in /Documentation/manual-en/06-File_handling.md and update /Documentation/manual-en/Appendix-A.md and /Documentation/manual-en/Appendix-B.md
- At this stage, do not translate into the French, Italian and German documentation sets.

### a = linenumber

- set a to the current line number in the program. This variable is mainly used for debugging.
- write manual entry for this keyword in /Documentation/manual-en/16-Miscellaneou.md and update /Documentation/manual-en/Appendix-A.md and /Documentation/manual-en/Appendix-B.md
- At this stage, do not translate into the French, Italian and German documentation sets.

### decr(x) and incr(x)

- decrease or increase the value of x by 1
- write manual entry for this keyword in /Documentation/manual-en/02-Numbers.md and update /Documentation/manual-en/Appendix-A.md and /Documentation/manual-en/Appendix-B.md
- At this stage, do not translate into the French, Italian and German documentation sets.

### decr(x, y) and incr(x, y)

- decrease or increase the value of x by y
- write manual entry for this keyword in /Documentation/manual-en/02-Numbers.md and update /Documentation/manual-en/Appendix-A.md and /Documentation/manual-en/Appendix-B.md
- At this stage, do not translate into the French, Italian and German documentation sets.

## Translate the documentation from English to XX. Create the directory /Documentation/manual-XX to hold it. Also translate the filenames, where possible. 

### finishing up

Increase program version number to 1.8.4.x

Write a RenkuBASIC program with the date as its filename in the pattern /Examples/yyyy-mm-dd.yab that demonstrates and tests the new additions. Once created, this date need not be changed if this round of enhancements lasts more than one day.

After getting approval from me, translate all changes to the documentation to German, French and Italian.

write a brief summary of changes for the GitHub release. prepend this to /CHANGES.md
