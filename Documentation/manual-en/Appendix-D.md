# Appendix D. The rkb_launcher stub


[Return to Index](./index.html)

---------------------------------------------------------------

RenkuBASIC itself is a background application: it has no window of its own and
no Deskbar entry. A program started from a Terminal therefore looks like an
anonymous process. The launcher stub, `rkb_launcher`, wraps a program in a small
native application so that it appears in the Deskbar and in Recent
Applications, and so that closing either side closes the other.

The stub lives in `cppstub/` and is built with a plain Makefile, separately from
the CMake build of the interpreter.

## Building a launcher

One launcher is built per program. Name the program you want wrapped, then run 
`make` with that name:

```sh
cd cppstub
make AllInOne.yab
```
This writes `./AllInOne`, a plain ELF executable. Nothing is hard-coded into it
except the way it finds the interpreter: the launcher looks for the program
whose name is its own executable name plus `.yab` (`AllInOne` starts `
AllInOne.yab`), first next to the launcher itself and then in the current
directory. `make clean` removes the launcher and its object file.

A program path given on the command line, or a file dropped on the launcher,
takes precedence over the name rule. One launcher runs one program: a further
drop is ignored while a program is running.

The stub carries no resources of its own, so it is a plain ELF executable. It
can be built anywhere; it finds its program next to itself or in the current
directory. Each launcher has its own application signature, made from its own
file name: for example `AllInOne` has
`application/x-vnd.renkubasic-launcher.AllInOne`. Deskbar groups running
applications by signature, so each launcher gets its own Deskbar entry and you
can run several launchers at the same time.

If the launcher has an app signature resource, for example one set with the
FileTypes Tracker Add-on, the launcher uses that signature instead of the one
made from its file name. The signature in the file and the signature used at
start therefore always agree, and no warning appears. FileTypes can also give
the launcher an icon.

![filetypes addon](../manual-images/d.0.png)

The file AllInOne.zip in the Examples directory contains a sample launcher with
an app signature and icon already in place. The binary in the zip was built
before each launcher had its own signature; rebuild it with `make AllInOne.yab`
to get the current behaviour. Put it in a directory along with AllInOne.yab and
double-click it. Observe how, unlike RenkuBASIC programs started from a
Terminal, there is no separate Deskbar entry for the interpreter itself,

![deskbar current](../manual-images/d.1.png)

and how after you close the program it, appears in the Recent Applications menu.

![recent apps](../manual-images/d.2.png)

## Using a launcher

Put the launcher and the `.yab` file in the same directory, then start the
launcher from Tracker, from the Deskbar, or from a Terminal:

```sh
./AllInOne
```
The Deskbar and Recent Applications show the launcher's own name (`AllInOne`).
Because the launcher is an ordinary foreground application, it is the Deskbar
entry for the program; the interpreter keeps running in the background behind
it.

## Shutting down

Either side takes the other down. When the program ends, the launcher quits;
when the launcher is quit, the interpreter is asked to quit and is killed if it
has not done so after 1.5 seconds. A program that holds unsaved data should
therefore handle `_QuitRequested` itself (see 
[chapter 10](10-Windows.html#messages)) rather than rely on being closed.

## Finding the interpreter

The stub looks for `renkubasic` in this order: the directory named by the `
RENKUBASIC_DIR` environment variable, the launcher's own directory, the
directories in `PATH`, and finally the standard binary directories. If the
interpreter is installed somewhere unusual, set `RENKUBASIC_DIR`.

## Application signature

All stubs are built from the same source, but each launcher has its own
application signature: `application/x-vnd.renkubasic-launcher.` followed by
the launcher's file name. Two launchers with different file names therefore
have different signatures and separate Deskbar entries. Two launchers with the
same file name, in different directories, have the same signature; give one of
them a different signature with FileTypes if you need them to be separate.

A launcher with no app signature resource uses the signature made from its file
name. A launcher with an app signature resource uses the signature from that
resource. To set a signature by hand, change it in the FileTypes Tracker
Add-on; the launcher picks it up on the next start without a warning.

---------------------------------------------------------------

[Return to Index](./index.html)

