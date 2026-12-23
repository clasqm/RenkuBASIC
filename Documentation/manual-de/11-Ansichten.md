# 11\. Ansichten und Zeichnen

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](./index.html)

---------------------------------------------------------------

Views teilen ein Fenster in Bereiche. Jede View hat eine ID, ein eigenes
Koordinatensystem mit 0,0 in der linken oberen Ecke, und kann Zeichnungen,
Widgets und weitere Views enthalten. Das Fenster selbst ist eine View, und viele
einfache Programme zeichnen Widgets direkt auf das Fenster. Es hat aber Vorteile,
Views als Zwischenstruktur zu verwenden. Sie können eine View mit allen ihren
Widgets zerstören, wenn Sie sie nicht mehr brauchen.

## view

`view x1, y1 to x2, y2, id$, parent$` erzeugt eine einfache View in `parent$`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
view 10, 10 to 190, 180, "Area", "Main"
draw set "bgcolor", 220, 220, 255, "Area"
```
Das ist die einfachste Art von View - sie zeigt nicht an, dass es sie gibt.

**view get**

`view get id$, option$` gibt eine Eigenschaft zurück: `"Position-X"`,
`"Position-Y"`, `"Width"`, `"Height"`, `"Exists"` oder `"Focused"`. Die letzten
beiden geben 1 oder 0 zurück.

```basic
print view get "Area", "Width"
print view get "Area", "Focused"
```
### view remove

`view remove id$` löscht eine View und alles darin. Das Fenster selbst kann so
nicht entfernt werden; verwenden Sie `window close`. Das Entfernen von Views,
während anderswo Menüs oder Dropboxen existieren, kann deren interne
Informationen löschen, und eine View, die ein Menükürzel trägt, darf nie entfernt
werden. Anders als eine Fenster-ID kann eine View-ID nach dem Entfernen wieder
verwendet werden.

```basic
view 10, 10 to 100, 100, "Temp", "Main"
view remove "Temp"
```
### view dropzone

`view dropzone id$` lässt eine View Dateien annehmen, die auf sie gezogen werden.
Die gezogenen Pfade kommen als Nachricht an, in umgekehrter Reihenfolge, wenn
mehrere Dateien gezogen werden.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
view 10, 10 to 190, 190, "Drop", "Main"
view dropzone "Drop"
if (instr(message$, "Drop")) print "a file was dropped on Drop"
```
### view scale

`view scale id$, option$, factor` skaliert eine View und alles, was in ihr
gezeichnet wird. Der Faktor 1.0 ist die normale Größe.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
view 10, 10 to 190, 180, "Area", "Main"
draw rect 0, 0 to 100, 100, "Area"
view scale "Area", "Scale", 0.5
```
### view replicant

`view replicant id$` macht die View `id$` zu einem Replicant-Container. Ein
Replicant kann dann auf die View gezogen werden. Der Replicant bleibt innerhalb
der Grenzen der View. Die View muss bereits existieren.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
view 10, 10 to 190, 190, "Shelf", "Main"
view replicant "Shelf"
```
## boxview

`boxview x1, y1 to x2, y2, id$, label$, lineType, parent$` erzeugt eine View mit
einem beschrifteten Rahmen. Linientyp 0 ist kein Rahmen, 1 eine einfache Linie
und 2 eine verzierte Linie. Ist die Beschriftung leer, wird keine gezeigt. Der
nutzbare Bereich der Boxview beginnt etwas innerhalb ihres Rahmens, damit
Zeichnungen den Rahmen nicht bedecken, und Kind-Views verwenden Koordinaten
relativ zu diesem inneren Bereich.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
boxview 10, 10 to 190, 190, "Box", "Options", 0, "Main"
```
### boxview set

`boxview set id$, option$, value$` ändert die `"Label"` oder den `"Line"`-Typ.

```basic
boxview set "Box", "Label", "Settings"
boxview set "Box", "Line", "1"
```
![boxview](../manual-images/11.0.png)

Eine Boxview wird mit `view remove` entfernt.

## canvas

`canvas x1, y1 to x2, y2, id$, parent$` ist eine View, die in eine Bitmap zeichnet,
daher flackert sie nie und braucht kein `draw flush`. Sie hat eine feste Größe,
lässt sich nicht skalieren und beginnt weiß, mit Schwarz als Standard-Zeichenfarbe.
`draw flush` kann eine Canvas nicht leeren: Die Zeichnung geht direkt in die
Bitmap, es gibt also keine Warteschlange zum Leeren.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
canvas 10, 10 to 190, 190, "Pad", "Main"
draw circle 90, 90, 60, "Pad"
```
![canvas](../manual-images/11.14.png)

**layout**

`layout layout$, view$` setzt das Größenänderungsverhalten von Widgets, die nach
diesem Befehl im Fenster der View erzeugt werden; Zeichnungen sind nicht
betroffen.

- `"Standard"`: Widgets folgen dem unteren und rechten Rand, außer Listboxen und
  Textfeldern, die allen Seiten folgen;
- `"All"`: allen Seiten folgen und skalieren;
- `"None"`: dem oberen und linken Rand folgen;
- eine Kombination aus einem horizontalen und einem vertikalen Teil, in dieser
  Reihenfolge: `"Left"`, `"Right"`, `"Left, Right"`, `"H-Center"`, und `"Top"`,
  `"Bottom"`, `"Top, Bottom"`, `"V-Center"`, z. B. `"Right, Top"`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
layout "All", "Main"
button 10, 10 to 100, 40, "Ok", "Ok", "Main"
```
## Bildlaufleisten

`scrollbar id$, type, view$` macht eine View scrollbar. `scrollbar get` gibt die
Position zurück, und `scrollbar set` ändert Rahmen, Position, Bereich und
Schrittweiten.

```basic
window open 100, 100 to 300, 300, "MainWindow", "Main"
view 0,0 to 185,200, "Main", "MainWindow"
scrollbar "Box", 1, "Main"
print scrollbar get "Box", "Vertical"
```
![Eine View mit Bildlaufleiste](../manual-images/11.1.png)

Wie Sie am Beispiel oben sehen, muss Ihre View etwas Platz (etwa 15 Pixel) für
die Bildlaufleiste lassen - sie klebt an der Seite (oder unten) statt Teil der
View selbst zu sein.

`scrollbar set` akzeptiert eine Rahmenoption (`"no-border"`, `"plain-border"`,
`"fancy-border"`) oder eine der Optionen `"Vertical Position"`,
`"Horizontal Position"`, `"Vertical Range"` mit Minimum und Maximum,
`"Horizontal Range"`, `"Vertical Steps"` und `"Horizontal Steps"` mit kleinen und
großen Schritten. Die Standardwerte sind Position 0, Bereich 1000 und Schritte 1
und 10.

```basic
scrollbar set "Box", "plain-border"
scrollbar set "Box", "Vertical Range", 0, 500
scrollbar set "Box", "Vertical Steps", 5, 50
```
Obwohl ein Fenster eine Art View ist, können Sie einem Fenster keine
Bildlaufleiste direkt hinzufügen.

Überlegen Sie gut, ob Sie Ihre View wirklich scrollen wollen. Es ist schwierig,
das richtig hinzubekommen, und nach dem Skalieren durch den Benutzer haben Sie
vielleicht eine Bildlaufleiste mitten im Fenster. Ist Ihr Fenster nicht groß
genug für alle Widgets, sollten Sie es vielleicht in eine Tab-View aufteilen
(siehe unten). Viele Widgets haben auch eigene Bildlaufleisten.

## Split-Views

`splitview x1, y1 to x2, y2, id$, vertical, normalStyle, parent$` erzeugt zwei
Views, `id$1` und `id$2`, getrennt durch einen ziehbaren Trenner. `vertical`
wählt einen senkrechten Trenner (nebeneinander), `normalStyle` einen dicken
Trenner.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
splitview 10, 10 to 390, 290, "Split", true, true, "Main"
draw set "bgcolor", 220, 220, 255, "Split1"
draw set "bgcolor", 255, 240, 220, "Split2"
```
![splitview](../manual-images/11.2.png)

`splitview get id$, "Divider"` gibt die Position des Trenners zurück;
`splitview set id$, "Divider", position` verschiebt ihn, und
`splitview set id$, "MinimumSizes", a, b` begrenzt, wie weit er sich bewegen kann.

```basic
splitview set "Split", "Divider", 100
print splitview get "Split", "Divider"
```
## Stack-Views

`stackview x1, y1 to x2, y2, id$, count, parent$` erzeugt `count` Views
übereinander, benannt `id$1`, `id$2` und so weiter. Nur eine ist sichtbar.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
stackview 10, 10 to 390, 290, "Stack", 3, "Main"
draw set "bgcolor", 255, 200, 200, "Stack1"
draw text 20, 40, "first", "Stack1"
```
![stackview](../manual-images/11.3.png)

`stackview set id$, n` zeigt View `n`; `stackview get id$` gibt die Nummer der
sichtbaren View zurück, ab 1 gezählt.

```basic
stackview set "Stack", 2
print stackview get "Stack"
```
## Tab-Views

`tabview x1, y1 to x2, y2, id$, position$, parent$` erzeugt eine Tab-View; die
Tabs dürfen bei `"top"`, `"bottom"`, `"left"` oder `"right"` stehen. Fügen Sie
Tabs mit `tabview add id$, tabName$` hinzu, was auch Views `id$1`, `id$2`, ...
für den Inhalt jedes Tabs erzeugt.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
tabview 10, 10 to 390, 290, "Tabs", "top", "Main"
tabview add "Tabs", "First"
tabview add "Tabs", "Second"
draw text 20, 40, "content", "Tabs1"
```
![tabview](../manual-images/11.4.png)

`tabview set id$, n` wählt ein Tab, `tabview get id$` gibt das aktuelle zurück.

```basic
tabview set "Tabs", 2
print tabview get "Tabs"
```
## Zeichnen

Alle draw-Befehle nehmen am Ende ein Ziel: eine View, eine Canvas oder eine
Bitmap. Die Koordinaten beziehen sich auf das Ziel.

### draw set

`draw set` ändert Farben, Transparenz, Füllstil und Schrift.

Farben sind `"bgcolor"`, `"lowcolor"` und `"highcolor"`, jede gefolgt von Rot-,
Grün- und Blauwerten von 0 bis 255:

```basic
window open 100, 100 to 300, 300, "Main", "Main"
draw set "bgcolor", 0, 0, 100, "Main"
draw set "highcolor", 255, 255, 0, "Main"
draw text 20, 80, "yellow on blue", "Main"
```
`draw set alpha, n` (0 transparent bis 255 undurchsichtig) wirkt auf die
Zeichenprimitive, nicht auf Bilder; transparentes Zeichnen gibt nicht richtig
aus.

`draw set stroke, pattern$, target$` wählt Umriss (`true`) oder Füllung (`false`)
und eines der Muster `"HighSolidFill"`, `"LowSolidFill"`, `"CheckeredFill"` oder
ein eigenes 8×8-Muster aus acht ASCII-Zeichen.

`draw set font$, target$` setzt die Zeichenschrift, entweder
`"Family, Style, Size, Option, Rotation, Shear"` (Option eines von `bold`,
`italic`, `outlined`, `underscore`, `strikeout`, `regular`; Rotation in Grad;
Shear 45 bis 135) oder als Systemschrift-Kürzel:

- `"system-plain"`, `"system-bold"`, `"system-fixed"`
- `"system-italic"`, `"system-underline"`, `"system-strikeout"`
- `"system-plain-double"`, `"system-bold-double"`, `"system-fixed-double"`
- `"system-italic-double"`, `"system-underline-double"`,
  `"system-strikeout-double"`

Die Kürzel für italic, underline und strikeout verwenden die einfache
Systemschrift mit diesem Stil. Die `-double`-Kürzel verwenden die doppelte Größe
der Grundschrift. Dieselben Kürzel funktionieren auch mit `textedit set` für die
Schrift eines Textedits.

```basic
draw set "bgcolor", 0, 0, 100, "Main"
draw set "lowcolor", 0, 0, 100, "Main"
draw set "highcolor", 255, 255, 0, "Main"
draw set "Zurich, Roman, 25", "Main"
draw text 20, 80, "RenkuBASIC", "Main"
```
### draw dot

`draw dot x, y, target$` zeichnet ein Pixel.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
for i = 0 to 280
    draw dot i, 100 + 50 * sin(i / 20), "Main"
next i
```
![draw dot](../manual-images/11.5.png)

### draw line

`draw line x1, y1 to x2, y2, target$` zeichnet eine gerade Linie.

```
window open 100, 100 to 400, 300, "Main", "Main"
draw line 10, 10 to 280, 180, "Main"
```
![draw line](../manual-images/11.6.png)

### draw rect und draw roundrect

`draw rect x1, y1 to x2, y2, target$` zeichnet ein Rechteck.
`draw roundrect x1, y1 to x2, y2, rx, ry, target$` rundet seine Ecken.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw rect 10, 10 to 100, 60, "Main"
draw roundrect 120, 10 to 220, 60, 10, 10, "Main"
```
![draw rect](../manual-images/11.7.png)

### draw circle und draw ellipse

`draw circle x, y, radius, target$` zeichnet einen Kreis um `(x, y)`.
`draw ellipse x, y, radiusX, radiusY, target$` zeichnet eine Ellipse.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw circle 80, 100, 50, "Main"
draw ellipse 200, 100, 60, 30, "Main"
```
![draw circle](../manual-images/11.8.png)

### **draw arc**

`draw arc x, y, rx, ry, startAngle, span, target$` zeichnet einen Teil einer
Ellipse. Die Winkel sind in Grad, gegen den Uhrzeigersinn, mit 0 rechts.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw arc 140, 100, 80, 80, 270, 90, "Main"
```
![draw arc](../manual-images/11.9.png)

### draw curve

`draw curve x1, y1, x2, y2, x3, y3, x4, y4, target$` zeichnet eine
Bézier-Kurve durch vier Kontrollpunkte.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw curve 10, 150, 75, 60, 150, 20, 250, 140, "Main"
```
![draw curve](../manual-images/11.10.png)

### draw triangle und draw polygon

`draw triangle x1, y1, x2, y2, x3, y3, target$` zeichnet ein Dreieck.
`draw polygon x1, y1, x2, y2, x3, y3, x4, y4, target$` zeichnet ein Vieleck aus
bis zu vier Punkten (unbenutzte Punkte werden als 0, 0 angegeben).

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw triangle 40, 60, 80, 20, 120, 60, "Main"
draw polygon 150, 60, 190, 20, 230, 60, 190, 100, "Main"
```
![draw triangle](../manual-images/11.11.png)

### draw text

`draw text x, y, text$, target$` zeichnet Text mit seiner linken Grundlinie bei
`(x, y)`. Text wird mit der lowcolor geglättet, setzen Sie die lowcolor also auf
die Hintergrundfarbe für scharfen Text.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw set "bgcolor", 255, 200, 200, "Main"
draw set "lowcolor", 255, 200, 200, "Main"
draw set "highcolor", 0, 0, 0, "Main"
draw text 20, 50, "Drawn text", "Main"
```
![draw text](../manual-images/11.12.png)

### draw get und draw get$

`draw get "Text-Width", text$, target$` gibt die Breite einer Zeichenkette in
der aktuellen Schrift zurück; `draw get "Max-Text-Height", target$` die maximale
Höhe der Schrift, einschließlich des Teils unter der Grundlinie.

`draw get$ "FontFamily"` gibt alle Schriftfamilien zurück, getrennt durch `|`;
`draw get$ family$` gibt die für eine Familie verfügbaren Stile zurück.

```basic
w = draw get "Text-Width", "Hello", "Main"
h = draw get "Max-Text-Height", "Main"
print w, "x", h
```
### draw flush

`draw flush target$` löscht alles, was in einer View gezeichnet wurde. Es wirkt
nicht auf Canvases oder Bitmaps und nicht auf Widgets.

```basic
draw line 0, 0 to 100, 100, "Main"
draw flush "Main"
```
### draw image

`draw image x, y, file$, target$` lädt eine Bilddatei und zeichnet sie in ihrer
eigenen Größe; mit `to x2, y2` wird sie in dieses Rechteck skaliert. Eine
Koordinate von -1 behält das Seitenverhältnis, und -1 für beide Koordinaten
bedeutet keine Skalierung.

Die Funktion gibt 0 bei Erfolg zurück, 1, wenn die Datei nicht gefunden wurde, 2,
wenn das System keinen Übersetzer für das Format hat, 3, wenn die Übersetzung
fehlschlug, und 4, wenn die Bitmap nicht losgelöst werden konnte.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
err = draw image 10, 10 to 290,190, "engl_003.jpg", "Main"
if (err) print "could not load the picture: ", err
```
![draw image](../manual-images/11.13.png)

### draw bitmap

`draw bitmap x, y, bitmap$, mode$, target$` zeichnet eine Bitmap. `mode$` ist
`"Copy"`, was Transparenz ignoriert, oder `"Alpha"`, was sie beachtet. Die Form
mit `to x2, y2` skaliert die Bitmap, mit denselben -1-Regeln wie `draw image`.

```basic
draw bitmap 10, 10, "Picture", "Alpha", "Main"
```
Bitmaps selbst werden in [Kapitel 15](15-Medien.html#bitmaps) erzeugt und gefüllt.


---------------------------------------------------------------

[Zurück zum Inhalt](./index.html)


