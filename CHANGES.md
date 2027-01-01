2027-01-01
RenkuBASIC 1.8.4.2 adds Unicode-aware string functions:

- `uleft$()`, `uright$()` and `umid$()` count positions and lengths in Unicode characters instead of bytes.
- `uupper$()` (synonym `uucase$()`) and `ulower$()` (synonym `ulcase$()`) change the case of Unicode letters outside ASCII.
- `uchr$()` returns the UTF-8 character for a decimal Unicode code point. `uasc()` (synonym `utf8()`) returns the code point of the first character.
- `utf2htm$()` converts non-ASCII characters to decimal HTML character tokens, for example `"Café"` to `"Caf&#233;"`.
- `htm2utf$()` converts decimal and hexadecimal HTML character tokens to UTF-8 text, for example `"Caf&#233;"` to `"Café"`.
- The manual recommends the Unicode-aware functions for new programs and notes that the classical functions are likely to be faster.
- New translations of the user manual are now in `Documentation/manual-ko` (Korean), `Documentation/manual-es` (Spanish) and `Documentation/manual-ja` (Japanese).

2026-12-23
rkb_launcher fixes:

- Each launcher now has its own application signature, made from its executable name (`application/x-vnd.renkubasic-launcher.<name>`). Launchers no longer share one Deskbar entry.
- If the launcher has an app signature resource (for example one set in FileTypes), it uses that signature. The "Signature in rsrc doesn't match constructor arg" warning no longer appears.

2026-12-22
RenkuBASIC 1.8.4.1 adds replicant support to views:

- `view replicant id$` makes a view a replicant container. A replicant can then be dragged onto the view.

2026-12-22
RenkuBASIC 1.8.3.3 (not released) adds font shortcuts and new built-in commands and functions:

- New font shortcuts for `draw set` and `textedit set`: `"system-italic"`, `"system-underline"`, `"system-strikeout"`, `"system-plain-double"`, `"system-bold-double"`, `"system-fixed-double"`, `"system-italic-double"`, `"system-underline-double"` and `"system-strikeout-double"`.
- `ulen(a$)` returns the number of Unicode characters in a UTF-8 string. `len()` still returns the byte count.
- `stylededit file$` opens a file, or no file, in StyledEdit. `lpe file$` does the same in Pe. Both return 0 on success and 1 on failure.
- `pdf` and `html` open a file, or no file, in the system default application for that file type. They return 0 on success and 1 on failure, including when no default application is defined.
- `docx`, `xlsx`, `pptx`, `odt`, `ods`, `odp` and `odg` open a file, or no file, in the first program in their list that exists: the preferred program, then fallback1, fallback2 and so on. They return 0 on success and 1 on failure, including when no program in the list exists.
- The new `renkubasic --fallbacks` option prints the preferred and fallback programs for the document commands and exits.
- `xcf` and `psd` open a file, or no file, in GIMP. They currently call `gimp` directly as a temporary workaround. This will be replaced with a MIME-based call later.
- The `shell` synonym now calls `system`, not `system$`.
- The new built-ins replace these standard library helpers, which are now marked as deprecated: `OpenStyledEdit()`, `OpenStyledEditWithFile(f$)`, `OpenPe()`, `OpenPeWithFile(a$)`, `OpenBePDF()` and `OpenBePDFWithFile(a$)`.

2026-12-21
RenkuBASIC 1.8.3.2 adds directory constants, new built-in commands and synonyms:

- Directory constants and variable: `programdir$`, `startdir$`, `bindir$`, `syslibdir$`, `userlibdir$`, `desktopdir$`, `trashdir$` and `tempdir$` are set when RenkuBASIC starts. `currentdir$` is read again on each use. All are case-insensitive, have no trailing slash and have no trailing newline.
- `screenblanker` activates the RenkuOS screen saver immediately.
- `screenshot destination$` takes a PNG screenshot of the whole screen and saves it to a file, to the clipboard (`"clipboard"`), or opens a file panel when the destination is empty.
- `kill filename$` (synonyms `rm` and `del`) deletes one file and returns a status code.
- `trash filename$` moves one file to the system trash and returns a status code.
- New synonyms: `cls` for `clear screen`, `lcase$` for `lower$`, `ucase$` for `upper$`, `sys` and `shell` for `system`, and `sys$` and `shell$` for `system$`.

The new built-ins replace these standard library helpers, which are now marked as deprecated: `FindTempDir$()`, `WhereAmI$()`, `ScreenBlanker()`, `ScreenshotToClipboard()`, `ScreenshotToDisk()` and `Killfile()`.

2026-12-20

Deprecated StripLF$() in the stdlib_core library in favour of the built-in CHOMP$()

2026-12-19
RenkuBASIC 1.8.3.1 adds five built-in commands and functions:

- `nano file$` opens a file, or no file, in the nano text editor. It runs in the current Terminal, or opens a new Terminal window for a GUI program. It returns 0 on success and 1 on failure.
- `expander file$` opens a file, or no file, in Expander. It returns 0 on success and 1 on failure.
- `notify text$` sends a notification through the RenkuOS notification server. It returns 1 without text or on failure, and 0 on success.
- `freefile` returns the number of the lowest file handle that is not in use.
- `language$` returns the current system language code, such as `en`, `de` or `fr`.

The new built-ins replace these standard library helpers, which are now marked as deprecated: `OpenNano()`, `OpenNanoNewTerm()`, `OpenNanoWithFile(a$)`, `OpenNanoNewTermWithFile(a$)`, `OpenExpander()`, `OpenExpanderWithFile(a$)`, `Notify()`, `FreeFile()` and `GetLanguage$()`.

2026-12-05
1.8.3.0-2
Cleaned up the Documentation - graphics were showing up in the tables of content.

2026-12-05
Our initial release 1.8.3.0-1 is a rebrand of yab with better documentation (we like to think), a few bug fixes and a huge user library. This initial version will only be available as a GitHub release. It is meant for testing and refinement.

Once we have gotten over the teething problems and start adding new features, RenkuBASIC will be listed on the Spritz repository.
