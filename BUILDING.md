# Creating RenkuBASIC - Planning document

RenkuBASIC is a programming langage that can access both ncurses 
and the Haiku/RenkuOS API (see AGENTS.md).

## Conversion status

The original version of this planning document is preserved as BUILDING-original.md.
Phases 0-7 have been implemented; phase 8 is still open.

### Phase 0 (build system) - implemented

- Root CMakeLists.txt plus src/CMakeLists.txt. Targets: `renkubasic` (the
  executable) and `librenkubasic.so`. Flex and Bison generate flex.c and bison.c
  in the build directory, using the original makefile's options: the lexer is
  case-insensitive and interactive (-i -I), and the parser keeps yydebug (-t).
- Build with `mkdir build && cd build && cmake .. && make`. `make clean` works
  through the generated build system.
- The interpreter and the library share one set of objects, so the executable
  does not need a runtime search path for the library.
- AutoFooter.mak and resattrMakefile were superseded by CMake and were removed
  in Phase 6.

### Phase 1 (renaming) - implemented

- Source files renamed: yabasic.* -> nkbasic.*, YAB.rdef -> NKB.rdef, and every
  Yab*.cpp/.h became Nkb*.cpp/.h (including column/YabColumnType.*).
- Executable is `renkubasic`, library is `librenkubasic.so`, and the default
  library path is /boot/home/config/settings/renkubasic.
- C++ class names (YabInterface, YabWindow, ...) were intentionally left alone:
  renaming them touches thousands of identifiers and is safer once the build is
  known to work. Only file names and the includes that reference them changed.

### Phase 2 (interpreter-only) - implemented

- Removed the BIND command (grammar, lexer keyword, command enum, executor),
  mybind(), isbound(), find_interpreter(), the -bind command line option and the
  embedded-program magic that yab appended to bound executables.
- peek("isbound") is kept for source compatibility and always returns 0.
- RenkuBASIC registers the interpreter as application/x-vnd.renkubasic and
  defaults programs to application/x-vnd.renkubasic-app. The per-program
  signature comment (`#mimetype "..."` or `// mimetype "..."` on one of the
  first lines) still works, because `message send` between two running
  programs depends on it; the reader lives in NkbMain.cpp.
  application/x-vnd.yab-app is no longer used as the default.

### Phase 3 (branding) - implemented

- New banner, version 1.8.3.0, build architecture BePC-RenkuOS, and yabos$
  returns "RenkuOS".
- User-visible "yab"/"yabasic"/"Haiku" text replaced with RenkuBASIC/RenkuOS,
  except copyright/history lines and compatibility identifiers (yabos$, the
  Yab* class names, peek("isbound"), the YabSendString scripting property, the
  .yab program-file extension).
### Phase 4 (launcher stub) - implemented

- New directory `cppstub/` holding `rkb_launcher.cpp`, a C++ program using the
  RenkuOS/Haiku API. It is built by a plain Makefile, deliberately separately
  from the CMake build, and one stub is built per RenkuBASIC program:
  `cd cppstub && make AllInOne.yab` builds `./AllInOne`, and `make clean`
  removes the stub and its object file. Running `make` with no program name
  prints that usage and fails.
- The stub is a plain ELF executable (application/x-vnd.Be-elfexecutable). It
  carries no application resources, so RenkuOS gives it the default launch
  flags, B_MULTIPLE_LAUNCH. The stub knows its program from its own file name:
  the launcher `AllInOne` starts `AllInOne.yab`, looked for next to the
  launcher and otherwise in the current directory. A program file given on the
  command line, or dropped on the stub, still takes precedence.
- The stub looks for the interpreter (RENKUBASIC_DIR, then the launcher's own
  directory, then PATH, then the standard bin directories), starts it as
  `renkubasic <program>.yab`, and waits. It passes an empty first argument
  followed by the program path, because the interpreter chops its first
  argument on whitespace and treats `--` as "the rest belongs to the program"
  rather than as the program file.
- The launcher is a normal foreground BApplication, so it is the Deskbar entry
  (and the Recent applications entry) for the program it runs. RenkuBASIC
  itself is a background application and has no Deskbar entry of its own: the
  CMake build now applies `NKB.rdef` to `renkubasic` with `rc` and `xres`
  after linking, and that file carries app_flags 5 (B_MULTIPLE_LAUNCH 0x1 |
  B_BACKGROUND_APP 0x4). It deliberately has no app_signature resource: the
  interpreter's signature comes from the program (Phase 2), so a fixed one in
  the binary would only make BApplication print "Signature in rsrc doesn't
  match constructor arg." on every start. The step is optional and never
  fatal: with -DRENKUBASIC_APPLY_RDEF=OFF it is skipped; if `rc` or `xres` is
  missing, CMake says so at configure time; and if `rc` rejects the rdef or
  `xres` cannot write it, the build still succeeds and the step only prints a
  warning.
- Either side takes the other down. When the interpreter exits, the launcher
  quits; when the launcher is quit, the interpreter is sent B_QUIT_REQUESTED
  and is killed after a 1.5 second grace period.
- Dropping program files on the launcher or on its Deskbar entry works through
  B_REFS_RECEIVED. A further drop is ignored while a program runs, because one
  launcher runs one program; start another launcher for another program.
- The Deskbar label is the stub's executable name, so it reads "AllInOne"
  for the program AllInOne.yab.
- Each launcher registers its own application signature, made from its
executable name: application/x-vnd.renkubasic-launcher.<name>. Deskbar groups
running applications by signature, so two launchers now get two Deskbar
entries. If the executable has an app_signature resource (for example one set
with FileTypes), the launcher uses that signature instead, so the resource and
the BApplication constructor argument always agree and no "Signature in rsrc
doesn't match constructor arg." warning appears.

### Phase 5 (user manual) - implemented

- The English manual is in `Documentation/manual-en/`: `index.md`, the sixteen
  chapters of the prescribed layout and appendices A to D. It is Markdown, one
  file per chapter, with the exact file names the plan requires.
- It was written from `Documentation/Help_EN`, corrected against `src/` where
  the help text is wrong or stale (for example `xor(7,4)` is 3, not 2, and
  `arrayerase` only deletes whole arrays). Each keyword or function has a short
  example that runs on its own.
- Branding follows Phase 3: "yab" and "yabasic" read "RenkuBASIC" except in
  historical sentences, and "BeOS", "Zeta" and "Haiku" read "RenkuOS".
- Appendix A lists every command alphabetically with chapter links; Appendix B
  (RenkuBASIC-only commands) is empty; Appendix C lists `bind`, the `-bind`
  option and the `peek("isbound")` behaviour; Appendix D describes
  `rkb_launcher`.
- The manual has been handed over for editing. German, French and Italian
  translations follow once the English text is settled.
- `Documentation/` still holds the old help files and still documents `bind`.
  They are left in place; the new manual does not rely on them.

### Phase 6 (source cleanup) - implemented, waiting for the user's build test

- Every file under `src/` was checked against `src/CMakeLists.txt` and against
the include graph. The user approved the deletions, and these files are removed:

  - Superseded by the CMake build and by the rc/xres step:
    `src/AutoFooter.mak`, `src/resattr.cpp`, `src/resattrMakefile`,
    `src/RdefApply`, `src/NKB.rdef.rsrc`. The last one was a prebuilt resource
    file; CMake compiles `src/NKB.rdef` on every build.
  - Dead code: `src/ControlLook.cpp` (a copy of Haiku's control look, not
    built), `src/NkbToolTip.cpp` (its `ToolTip.h` is not in the tree),
    `src/column/ColumnTypes.cpp` and `src/column/ColumnTypes.h` (the column
    list uses `NkbColumnType` instead).
  - Only used with `#define LIBBSVG`, which is off in `src/config.h`:
    `src/SVGView.h`.
  - Included only in a commented-out line: `src/GameSoundDevice.h`.

- Kept: `src/nkbWithNcurses.txt` (it documents the ncurses build) and
  `inkey/inkey.cpp` with `inkey/gemini.txt` (the source and notes for the
  bundled `libs/bin/stdlib_inkey` utility).

- The user will download, compile and test.

### Phase 7 (build report) - implemented

- `BUILDREPORT.md` in the repository root describes the steps of phases 0-6 in
  about 500 words: the CMake build, the renaming, the removal of BIND, the
  branding, the resource step, the manual and the source cleanup.

- Not done: Phase 8 (continuous development).

### Decisions awaiting the user's permission

- Windows-only code and non-BeOS UNIX/X11 code remain in the interpreter as
  cruft. It is not compiled on RenkuOS; removing it is a Phase 3 question.
- The old help files in Documentation/ still document `bind`. The Phase 5
  manual supersedes them, but they are left untouched; deleting them is a Phase
  6 question.
- The .rdef is now applied to the executable by the CMake build (Phase 4,
  using rc and xres). resattr.cpp and resattrMakefile were removed in Phase 6.

RenkuBASIC code will be based on and largely backwards-compatible with yab. Version numbering will follow the
underlying yab version, with a fourth version number added to document new RenkuBASIC-specific additions. 

From a discussion forum post (https://forum.desktoponfire.com/d/97-embracing-extending-but-not-extinguishing-yab):

## Relevant sources of comparative material

https://github.com/marcIhm/yabasic 
https://github.com/lorglas/yab

We will NOT be writing an IDE in this round of development.

Build the new program in a directory called /src. Ignore the branch naming conventions 
in AGENTS.md. Since this is neither a BeOS conversion nor a QT4 conversion, all code 
may be pushed to the main branch.

Phase 0: Refine this planning document (keep a copy of the original document). The 
planning document may be added to, adapted or deleted from as the development 
process proceeds. 

Create a cmake configuration setup as detailed in AGENTS.md.
The test for this phase will be to compile the yab executable and the libyab.so 
library and to run both ncurses and Haiku API programs against them.
Push modifications, User will download, compile and test. Iterate until faultless compilation 
and successful testing is reported by user.

Phase 1: Source code files will be renamed, with "yab" in the basename (not the extension) 
replaced with "nkb". Internal links and references within the code to be adjusted
On compilation, the executable formerly known as yab will be called renkubasic,
while the library formerly called libyab.so will be called librenkubasic.so.
The default library path will be /boot/home/config/settings/renkubasic
Push modifications, User will download, compile and test. Iterate until faultless compilation 
and successful testing is reported by user.

Phase 2: Remove ability to "bind" programs from code. The MIME
type application/x-vnd.yab-app is still required by yab but not by RenkuBASIC. 
RenkuBASIC will be interpreter-only.
Push modifications, User will download, compile and test. Iterate until faultless compilation 
and successful testing is reported by user.

Phase3: take note of any windows-only or unix-only abilities in the code and ask permission 
	to remove them from code.All references to "yab" or "yabasic" to be 
	changed to "RenkuBASIC", except where there is a historical context to be preserved 
	e.g. "RenkuBASIC is based on yabasic". All references to "BeOS", "Zeta" or "Haiku" to 
	be changed to "RenkuOS".
	
	in particular, the direct mode banner must change from 
```

        yab is yabasic, a BASIC programming language for Haiku.
        This is version 1.8.2, built on BePC-Haiku on Mar 21 2024

        Original yabasic Copyright 1995-2006 by Marc-Oliver Ihm
        yab Copyright 2006-2009 by Jan Bungeroth
        yab improvements Copyright 2013-2018 by Jim Saxton
        yab improvements Copyright 2018-2020 by BeSly Software Solutions (also thanks to Stephan Aßmus for Correction of Code)
        yab improvements Copyright 2021 by BeSly Software Solutions
```

to

```
    RenkuBASIC, a BASIC programming language for RenkuOS.
    This is version 1.8.2, built on Mar 21 2024

    Original yabasic Copyright 1995-2026 by Marc-Oliver Ihm
    yab Copyright 2006-2009 by Jan Bungeroth
    yab improvements Copyright 2013-2018 by Jim Saxton
    yab improvements Copyright 2018-2026 by BeSly Software Solutions 
    (also thanks to Stephan Aßmus for Correction of Code)
    RenkuBASIC Copyright 2026 Michel Clasquin.

```
	
	If any requested feature removal above would lead to major cascading changes in the 
  code, it is acceptable to leave it in the code as cruft and remove it from the online
  help and documentation. Make a note of it for future rounds of refactoring. In case 
  of uncertainty of what would be "major", ask the user and supply options.
  
  This will result in version 1.8.3.0 of RenkuBASIC. The first time a new capability is added to the language,
  the version will jump to 1.8.3.1, and so on. When changes from a later version of yab are incoprporated, the 
  versioning will jump to 1.8.4.0, and so on. Do not increment version number without first asking the user's permission.
  
  Push modifications, User will download, compile and test. Iterate until faultless compilation 
	and successful testing is reported by user.

Phase 4: in the directory /cppstub, develop a stub launcher program called rkb_launcher in C++ and the RenkuOS/Haiku API that calls RenkuBASIC with a filename as its sole parameter. 
	Its pupose is to give a RenkuBASIC application a Deskbar entry in the current apps list as well as in Recent Applications (RenkuBASIC itself will have the Backgound App flag set), so it needs to be compiled against 
	the required system libraries. It should compile separately from RenkuBASIC from a simple Makefile. Closing down the payload application should close down the launcher, and vice versa.
	
Phase 5: Write unified documentation as a user manual in markdown format. Use the existing material in the /Documentation
	directory as source material. For each keyword or function discussed, give a short example of 1-6 lines of code that 
	can be run as an independent RenkuBASIC program. If that brevity is impossible, ask the user for permission to use a longer example.
	If possible, each example code snippet must only use keywords and functions that have already been explained. 
	If that is not possible, there must be brief links to the chapters/sections explaining the keywords.
	
	All references to "yab" or "yabasic" to be changed to "RenkuBASIC", except where there is a historical context to be preserved 
	e.g. "RenkuBASIC is based on yab". All references to "BeOS", "Zeta" or "Haiku" to 
	be changed to "RenkuOS". Write the manual in English (in /Documentation/manual-en), 
	hand over to user for editing and refinement, then translate it into German, French and Italian. Appropriately named directories are provided.
	
	Chapter layout
	
	index.md (chapter index)
	01-Introduction.md
	02-Numbers.md
	03-Strings.md
	04-Loops_and-conditions.md
	05-Arrays.md
	06-File_handling.md
	07-Console_printing.md
	08-System_interactions.md
	09-Alerts_and_filepanels.md
	10-Windows.md
	11-Views.md
	12-Widgets.md
	13-List-widgets.md
	14-Menus.md
	15-Media_handling.md
	16-Miscellaneous.md
	Appendix-A.md (Full alphabetical list of commands, with links to the regular chapters where they are discussed)
	Appendix-B.md (List of commands and functions unique to RenkuBASIC, sorted by date added, with links to the regular chapters where they are discussed. Will be empty at first)
	Appendix-C.md (list of yab commands and functions that have been removed from RenkuBASIC)
	Appendix-D.md (rkb_launcher)
	
	This help system (and its translations) is to be kept up to date on a continuous basis as new abilities are added to the language. If there is uncertainty about which
	is the relevant chapter, ask the user.

Phase 6: Clean up unused files: create list of any source files that are no longer needed to compile the 
  program, nor act as documentation, and ask user if they may be deleted.
  Push modifications, User will download, compile and test. Iterate until faultless compilation 
	and successful testing is reported by user.

Phase 7: write a document of about 500 words listing the steps taken to create this build. Name it ./BUILDREPORT.md

Phase 8: This is the continous development phase. The user will ask for new abilities to be added to the language
	and may refer to implementations to similar features in other BASIC dialects. After five such additions without a version increment, ask the user if the version should be incremented. If
	the answer is negative, reset to zero and wait for another five changes.
  Push modifications, User will download, compile and test. Iterate until faultless compilation 
	and successful testing is reported by user.

