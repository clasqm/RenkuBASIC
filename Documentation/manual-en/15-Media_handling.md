# 15\. Media handling

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](./index.html)

---------------------------------------------------------------


## Bitmaps

A bitmap is a picture in memory. You can draw on it with the `draw` commands and
show it in a view with `draw bitmap`.

### bitmap

`bitmap width, height, id$` creates a bitmap of that size, filled with
transparent white.

```basic
bitmap 100, 100, "Tile"
draw set true, "HighSolidFill", "Tile"
draw circle 50, 50, 40, "Tile"
```
### bitmap color

`bitmap color x, y, id$, part$` returns the red, green or blue value of a pixel.

```basic
print bitmap color 50, 50, "Tile", "red"
```
### bitmap get

`bitmap get x1, y1 to x2, y2, target$, source$` copies a rectangle from a bitmap
or canvas into a new bitmap.

`bitmap get size, bitmap$, file$` copies the Tracker icon of a file at the given
square size, e.g. 40 for 40×40 pixels.

`bitmap get bitmap$, option$, path$` copies an icon: with `"Path"` the large
icon of a file (32×32), with `"Mime"` or `"Mime16"` the 16×16 icon of a MIME
type and with `"Mime32"` the 32×32 icon.

`bitmap get bitmap$, "Width"` and `"Height"` return the dimensions.

```basic
bitmap get "Icon", "mime32", "application/x-vnd.Be-MAIL"
print bitmap get "Icon", "width"
```
### bitmap image

`bitmap image file$, bitmap$` loads an image file into a new bitmap and returns
0, or non-zero if the file could not be loaded.

```basic
err = bitmap image "/boot/home/picture.png", "Photo"
```
### bitmap save

`bitmap save bitmap$, file$, format$` writes a bitmap to disk, replacing an
existing file. The format is `"png"`, `"tiff"`, `"ppm"`, `"bmp"`, `"jpeg"` or `
"tga"`. It returns 0 on success.

```basic
bitmap 20, 20, "Sq"
draw rect 0, 0 to 19, 19, "Sq"
print bitmap save "Sq", "/boot/home/square.png", "png"
```
### bitmap remove

`bitmap remove bitmap$` frees a bitmap.

```basic
bitmap remove "Sq"
```
### screenshot

`screenshot x1, y1 to x2, y2, bitmap$` copies part of the desktop into a new
bitmap.

```basic
screenshot 0, 0 to 200, 100, "Shot"
bitmap save "Shot", "/boot/home/shot.png", "png"
```
## Sound

### sound play, sound stop and sound wait

`sound play file$, loop` starts a sound file and returns an id; `loop` of 1
repeats it. `sound stop id` stops it, `sound wait id` blocks until it has
finished. The formats the system supports, such as WAV and MP3, all work.

```basic
id = sound play "/boot/home/ding.wav", 0
sound wait id
```
### mediasound play and mediasound stop

`mediasound play file$` plays a stream and returns an id, and `mediasound stop id`
stops it. Give the system a moment before stopping a stream:

```basic
id = mediasound play "/boot/home/tune.mp3"
sleep 3
mediasound stop id
```
### beep and bell

`beep` and `bell` ring the system bell once. They are synonyms.

```basic
beep
print "that was the bell"
```
Note: most computers these days no longer react to this instruction, which is
ASCII chr$(7), by the way. At most, you may recognize it as the sound your
computer makes when it boots up, although even that seems to be disappearing.
It remains in RenkuBASIC for backwards compatibility. 

### loudness set

`loudness set n` sets the system volume. `peek("loudness")` reads it back.

```basic
loudness set -20
print peek("loudness")
```
### Sound design

Sound should support the interface, not decorate it: not everything can hear it
(it may be muted, or the user may be deaf), so never put essential information
in sound alone, and do not ring the bell on every click.

## Printing

### printer

`printer job$, setup$, view$` sends a view to the printer queue under the name `
job$`. An empty `setup$` asks for the printer setup first; otherwise the file
saved by `printer setup` is used. Use short job names without slashes.

It returns 0 for success, 1 if the page setup failed, 2 for a failed setup
load, 3 if the view was not found, 4 if the job has no pages and 5 if printing
was cancelled or failed.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
view 10, 10 to 190, 160, "Page", "Main"
draw set "bgcolor", 255, 255, 255, "Page"
draw text 20, 40, "Printed page", "Page"
print printer "My job", "", "Page"
```
A white view prints best, and transparent drawings (`draw set alpha`) do not
print correctly. The images of `button image` and `checkbox image` may also fail
to print; use `draw image` instead.

### printer setup

`printer setup file$` opens the printer configuration and saves it in `file$`;
nothing is written if the user cancels. At least one window must be open.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
printer setup "/boot/home/printer.conf"
```
---------------------------------------------------------------

[Return to Index](./index.html)


