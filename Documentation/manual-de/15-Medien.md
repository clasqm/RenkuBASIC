# 15\. Medien

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](./index.html)

---------------------------------------------------------------


## Bitmaps [bitmaps]

Eine Bitmap ist ein Bild im Speicher. Sie können mit den `draw`-Befehlen darauf
zeichnen und sie mit `draw bitmap` in einer View zeigen.

### bitmap

`bitmap width, height, id$` erzeugt eine Bitmap dieser Größe, gefüllt mit
transparentem Weiß.

```basic
bitmap 100, 100, "Tile"
draw set true, "HighSolidFill", "Tile"
draw circle 50, 50, 40, "Tile"
```
### bitmap color

`bitmap color x, y, id$, part$` gibt den Rot-, Grün- oder Blauwert eines Pixels
zurück.

```basic
print bitmap color 50, 50, "Tile", "red"
```
### bitmap get

`bitmap get x1, y1 to x2, y2, target$, source$` kopiert ein Rechteck aus einer
Bitmap oder Canvas in eine neue Bitmap.

`bitmap get size, bitmap$, file$` kopiert das Tracker-Symbol einer Datei in der
angegebenen quadratischen Größe, z. B. 40 für 40×40 Pixel.

`bitmap get bitmap$, option$, path$` kopiert ein Symbol: mit `"Path"` das große
Symbol einer Datei (32×32), mit `"Mime"` oder `"Mime16"` das 16×16-Symbol eines
MIME-Typs und mit `"Mime32"` das 32×32-Symbol.

`bitmap get bitmap$, "Width"` und `"Height"` geben die Abmessungen zurück.

```basic
bitmap get "Icon", "mime32", "application/x-vnd.Be-MAIL"
print bitmap get "Icon", "width"
```
### bitmap image

`bitmap image file$, bitmap$` lädt eine Bilddatei in eine neue Bitmap und gibt 0
zurück, oder einen Wert ungleich null, wenn die Datei nicht geladen werden
konnte.

```basic
err = bitmap image "/boot/home/picture.png", "Photo"
```
### bitmap save

`bitmap save bitmap$, file$, format$` schreibt eine Bitmap auf die Platte und
ersetzt eine vorhandene Datei. Das Format ist `"png"`, `"tiff"`, `"ppm"`,
`"bmp"`, `"jpeg"` oder `"tga"`. Es gibt bei Erfolg 0 zurück.

```basic
bitmap 20, 20, "Sq"
draw rect 0, 0 to 19, 19, "Sq"
print bitmap save "Sq", "/boot/home/square.png", "png"
```
### bitmap remove

`bitmap remove bitmap$` gibt eine Bitmap frei.

```basic
bitmap remove "Sq"
```
### screenshot

`screenshot x1, y1 to x2, y2, bitmap$` kopiert einen Teil des Schreibtischs in
eine neue Bitmap.

```basic
screenshot 0, 0 to 200, 100, "Shot"
bitmap save "Shot", "/boot/home/shot.png", "png"
```
## Ton

### sound play, sound stop und sound wait

`sound play file$, loop` startet eine Tondatei und gibt eine ID zurück; `loop`
von 1 wiederholt sie. `sound stop id` hält sie an, `sound wait id` blockiert, bis
sie fertig ist. Die vom System unterstützten Formate wie WAV und MP3
funktionieren alle.

```basic
id = sound play "/boot/home/ding.wav", 0
sound wait id
```
### mediasound play und mediasound stop

`mediasound play file$` spielt einen Stream ab und gibt eine ID zurück, und
`mediasound stop id` hält ihn an. Geben Sie dem System einen Moment, bevor Sie
einen Stream anhalten:

```basic
id = mediasound play "/boot/home/tune.mp3"
sleep 3
mediasound stop id
```
### beep und bell

`beep` und `bell` läuten einmal die Systemglocke. Sie sind Synonyme.

```basic
beep
print "that was the bell"
```
Hinweis: Die meisten Computer reagieren heutzutage nicht mehr auf diese
Anweisung, die übrigens ASCII chr$(7) ist. Höchstens erkennen Sie sie als das
Geräusch, das Ihr Computer beim Start macht, obwohl auch das zu verschwinden
scheint. Sie bleibt aus Rückwärtskompatibilität in RenkuBASIC.

### loudness set

`loudness set n` setzt die Systemlautstärke. `peek("loudness")` liest sie
zurück.

```basic
loudness set -20
print peek("loudness")
```
### Klanggestaltung

Ton sollte die Oberfläche unterstützen, nicht schmücken: Nicht jeder kann ihn
hören (er kann stumm sein, oder der Benutzer kann taub sein), legen Sie also nie
wesentliche Informationen allein in den Ton, und läuten Sie nicht bei jedem Klick
die Glocke.

## Drucken

### printer

`printer job$, setup$, view$` schickt eine View unter dem Namen `job$` an die
Druckerwarteschlange. Ein leeres `setup$` fragt zuerst nach der
Druckereinrichtung; sonst wird die von `printer setup` gespeicherte Datei
verwendet. Verwenden Sie kurze Auftragsnamen ohne Schrägstriche.

Es gibt 0 bei Erfolg zurück, 1, wenn die Seiteneinrichtung fehlschlug, 2 bei
einem fehlgeschlagenen Laden der Einrichtung, 3, wenn die View nicht gefunden
wurde, 4, wenn der Auftrag keine Seiten hat, und 5, wenn das Drucken abgebrochen
wurde oder fehlschlug.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
view 10, 10 to 190, 160, "Page", "Main"
draw set "bgcolor", 255, 255, 255, "Page"
draw text 20, 40, "Printed page", "Page"
print printer "My job", "", "Page"
```
Eine weiße View druckt am besten, und transparente Zeichnungen
(`draw set alpha`) drucken nicht richtig. Die Bilder von `button image` und
`checkbox image` drucken möglicherweise auch nicht; verwenden Sie stattdessen
`draw image`.

### printer setup

`printer setup file$` öffnet die Druckerkonfiguration und speichert sie in
`file$`; wenn der Benutzer abbricht, wird nichts geschrieben. Mindestens ein
Fenster muss geöffnet sein.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
printer setup "/boot/home/printer.conf"
```
---------------------------------------------------------------

[Zurück zum Inhalt](./index.html)


