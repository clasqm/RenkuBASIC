# Build report: RenkuBASIC

This report lists the steps that turned the yab source tree into RenkuBASIC.
The planning document is `BUILDING.md`; the first version is kept as
`BUILDING-original.md`. The program is built under RenkuOS with CMake.

## Phase 0 - Build system

I added a root `CMakeLists.txt` and `src/CMakeLists.txt`. The project is
`RenkuBASIC` version 1.8.3.0, in C99 and C++11. The default build type is
RelWithDebInfo. The sources predate C++11 and assign string literals to
`char*`, so C++ is compiled with `-fpermissive`.

The build makes two targets: the executable `renkubasic` and the shared
library `librenkubasic.so`. Both use one set of object files, so the
executable does not need a runtime search path. Flex and Bison generate the
lexer and parser in the build directory with the options of the old makefile.
The build is `mkdir build && cd build && cmake .. && make`, and `make clean`
works.

## Phase 1 - Renaming

Files with "yab" in the base name became "nkb": `yabasic.c` to `nkbasic.c`,
`YAB.rdef` to `NKB.rdef`, and each `Yab*.cpp`/`.h` to `Nkb*.cpp`/`.h`. The
includes were changed to match. The executable is `renkubasic`, the library is
`librenkubasic.so`, and the default library path is
`/boot/home/config/settings/renkubasic`. Class names such as `YabInterface`
stay the same, because renaming them touches thousands of identifiers.

## Phase 2 - Interpreter only

I removed the BIND command: the grammar rule, the lexer keyword, the command
enum, the executor, `mybind()`, `isbound()`, `find_interpreter()`, the `-bind`
option and the program data that yab appended to bound executables.
`peek("isbound")` stays for source compatibility and always returns 0.
RenkuBASIC now uses `application/x-vnd.renkubasic` and
`application/x-vnd.renkubasic-app`. The `#mimetype` comment in a program is
still read, because `message send` between programs needs it.

## Phase 3 - Branding

The direct-mode banner, help texts and messages now say RenkuBASIC and
RenkuOS. Historical sentences that name yab, BeOS or Haiku were left as they
are. Windows-only and non-RenkuOS UNIX code remains in the interpreter. It is
not compiled on RenkuOS.

## Phase 4 - Resources

`src/ApplyResources.cmake` runs after linking. It compiles `src/NKB.rdef` with
`rc` and applies the result with `xres`, which gives the executable its icon,
signature, version and app flags. The option `RENKUBASIC_APPLY_RDEF` controls
this step. If `rc` or `xres` is missing, or the step fails, the build continues
with a warning.

## Phase 5 - Manual

I wrote a new manual in `Documentation/manual-en`: 17 chapters, four
appendices and one page for each of the 16 standard library modules. French,
Italian and German translations followed, each in its own directory with
translated file names. `scripts/mk_renkubasic_*_help.sh` build the HTML
version with multimarkdown.

## Phase 6 - Source cleanup

I checked every file under `src/` against `src/CMakeLists.txt` and the include
graph. With the user's approval I deleted 11 files: the old resource tools
(`AutoFooter.mak`, `resattr.cpp`, `resattrMakefile`, `RdefApply`,
`NKB.rdef.rsrc`), dead code (`ControlLook.cpp`, `NkbToolTip.cpp`,
`column/ColumnTypes.cpp`, `column/ColumnTypes.h`) and two unused headers
(`SVGView.h`, `GameSoundDevice.h`). The ncurses build notes and the `inkey`
sources were kept.

The user downloads each phase and compiles and tests it. This report does not
claim a build that I ran myself. Phase 8, continuous development, is next.
