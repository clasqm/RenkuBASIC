# 12\. Widgets

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](./index.html)

---------------------------------------------------------------


Widgets sind die Steuerelemente in einem Fenster: Schaltflächen, Kontrollkästchen,
Schieberegler und so weiter. Jedes Widget wird mit seinen Koordinaten, einer ID
und der ID der View erzeugt, auf der es liegt, und jedes sendet Nachrichten mit
seiner ID.

## Wie Widgets mit Ihrem Programm sprechen

Ein Widget meldet seine Benutzung mit einer Nachricht, die seine ID enthält, und
die Nachrichtenschleife (siehe [Kapitel 10](10-Fenster.html#nachrichten)) nimmt
sie auf:

```basic
window open 100, 100 to 300, 200, "Main", "Main"
button 20, 40 to 180, 60, "MyButton", "Hello", "Main"
while (not quitting)
    m$ = message$
    if (m$ = "MyButton|") alert "You pressed the button", "Ok", "info"
    if (instr(m$, "_QuitRequested")) quitting = true
wend
window close "Main"
```
Nachrichten enden mit `|`, und mehrere können zusammen ankommen, daher teilt die
empfohlene Schleife die Zeichenkette mit `token()` auf (siehe
[Kapitel 10](10-Fenster.html#nachrichten)). Die genaue Nachricht jedes Widgets
steht beim Widget unten.

Widgets können nicht auf eine Canvas gesetzt werden, nur auf Fenster und Views.

## Schaltflächen

### button

`button x1, y1 to x2, y2, id$, label$, view$` erzeugt eine Drucktaste, die beim
Drücken ihre ID sendet.

```basic
window open 100, 100 to 300, 200, "Main", "Main"
button 20, 40 to 180, 60, "Ok", "OK", "Main"
```
### ![button](../manual-images/12.0.png)

**button image**

Trotz des Namens zeigt dieses Widget keine Schaltfläche. Es zeigt ein Bild und
macht es anklickbar. Wenn es wie eine Schaltfläche aussehen soll, müssen Sie das
Bild so gestalten.

`button image x, y, id$, pressed$, normal$, disabled$, view$` erzeugt eine
Schaltfläche, deren Flächen Bilddateien sind. Die Größe des ersten Bildes wird
für die Schaltfläche verwendet. `disabled$` darf `""` sein. Relative Pfade
können fehlschlagen, wenn das Programm aus dem Tracker gestartet wird, verwenden
Sie daher absolute Pfade.

```basic
button image 10, 10, "IconButton", "/boot/home/pressed.png", "/boot/home/normal.png", "", "Main"
```
## Kontrollkästchen

### checkbox

`checkbox x, y, id$, label$, selected, view$` erzeugt ein Kontrollkästchen, das
`id$:ON` und `id$:OFF` sendet.

```basic
window open 100, 100 to 400, 200, "Main", "Main"
checkbox 10, 10, "Check", "Select me", false, "Main"
if (message$ = "Check:ON|") print "selected"
```
### ![checkbox](../manual-images/12.1.png)

**checkbox image**

`checkbox image x, y, id$, on$, off$, disabledOn$, disabledOff$, selected, view$`
verwendet Bilder statt eines Kästchens und einer Beschriftung. Die letzten beiden
dürfen `""` sein.

```basic
checkbox image 10, 10, "Check", "on.png", "off.png", "", "", false, "Main"
```
### checkbox set

`checkbox set id$, selected` wählt ein Kontrollkästchen aus oder ab.

```basic
checkbox set "Check", true
```
## Optionsfelder

### radiobutton

`radiobutton x, y, id$, label$, activated, view$` erzeugt ein Optionsfeld. Alle
Optionsfelder auf einer View bilden eine Gruppe, aus der der Benutzer nur eines
wählen kann. Jedes sendet seine eigene ID.

```basic
window open 100, 100 to 200, 200, "Main", "Main"
radiobutton 10, 10, "Radio1", "Classic", true, "Main"
radiobutton 10, 30, "Radio2", "Jazz", false, "Main"
```
### ![radiobutton](../manual-images/12.3.png)

**radiobutton set**

`radiobutton set id$, activated` wählt ein Optionsfeld aus oder ab. Code kann
mehrere gleichzeitig wählen, was selten nützlich ist.

```basic
radiobutton set "Radio2", true
```
## Schieberegler

### slider

`slider x1, y1 to x2, y2, id$, label$, min, max, view$` erzeugt einen waagerechten
Schieberegler; eine Optionszeichenkette `"block, vertical"` oder
`"triangle, horizontal"` (und so weiter) ändert seine Form und Richtung.

```basic
window open 100, 100 to 300, 160, "Main", "Main"
slider 10, 10 to 190, 60, "Level", "Volume", 0, 10, "Main"
```
![slider](../manual-images/12.4.png)

Halten Sie die Beschriftung kurz: Eine lange Beschriftung macht den
Schieberegler breiter.

### slider get

`slider get id$` gibt den aktuellen Wert zurück.

```basic
print slider get "Level"
```
### slider set

`slider set id$, value` bewegt den Schieberegler. `slider set id$, location$,
count` fügt Teilstriche hinzu, wobei location `"none"`, `"bottom"`, `"top"` oder
`"both"` ist (`"left"`, `"right"` bei senkrechten Schiebereglern).

```basic
slider set "Level", 5
slider set "Level", "both", 5
```
### slider label

`slider label id$, start$, end$` beschriftet die beiden Enden des
Schiebereglers.

```basic
slider label "Level", "quiet", "loud"
```
### slider color

`slider color id$, part$, r, g, b` färbt die `"barcolor"` (den gefüllten Teil)
oder die `"fillcolor"` (den Rest).

```basic
slider color "Level", "barcolor", 0, 128, 255
```
## Drehfelder

### spincontrol

`spincontrol x, y, id$, label$, min, max, step, view$` erzeugt ein Zahlenfeld
mit Pfeilen nach oben und unten.

```basic
window open 100, 100 to 300, 160, "Main", "Main"
spincontrol 10, 10, "Spin", "Count", 0, 100, 5, "Main"
```
### ![spin control](../manual-images/12.5.png)

**spincontrol get und spincontrol set**

`spincontrol get id$` gibt den aktuellen Wert zurück; `spincontrol set id$,
value` setzt ihn.

```basic
spincontrol set "Spin", 25
print spincontrol get "Spin"
```
## Statusleisten

### statusbar

`statusbar x1, y1 to x2, y2, id$, left$, right$, view$` erzeugt einen
Fortschrittsbalken mit einer Beschriftung an jedem Ende.

```basic
window open 100, 100 to 300, 150, "Main", "Main"
statusbar 10, 10 to 190, 40, "Bar", "Start", "End", "Main"
statusbar set "Bar", "Start", "End", 40
```
### ![status bar](../manual-images/12.6.png)

**statusbar set**

`statusbar set id$, left$, right$, value` füllt den Balken bis `value`, das von 0
bis 100 läuft. `statusbar set id$, r, g, b` färbt ihn.

```basic
statusbar set "Bar", "half way", "done", 50
statusbar set "Bar", 0, 160, 0
```
## Statischer Text

### text

`text x, y, id$, text$, view$` platziert eine Textbeschriftung. Mit einem zweiten
Koordinatenpaar kann die Beschriftung in diesem Bereich ausgerichtet werden.
Anders als `draw text` flackert `text` nie, kann seinen Inhalt ändern, und seine
y-Koordinate ist der obere Rand des Textes, nicht die Grundlinie.

```basic
window open 100, 100 to 300, 160, "Main", "Main"
text 10, 10, "Label", "Hello World", "Main"
```
### ![text](../manual-images/12.7.png)

**text set**

`text set id$, alignment$` richtet eine Beschriftung im Bereich aus, der bei
ihrer Erzeugung angegeben wurde: `"Align-Left"`, `"Align-Center"` oder
`"Align-Right"`.

```basic
text 10, 20 to 190, 40, "Label", "Centred", "Main"
text set "Label", "Align-Center"
```
## Textfelder

### textcontrol

`textcontrol x1, y1 to x2, y2, id$, label$, text$, view$` erzeugt ein
einzeiliges Texteingabefeld. Es sendet `id$:text`, wenn der Benutzer Return
drückt.

```basic
window open 100, 100 to 400, 160, "Main", "Main"
textcontrol 10, 10 to 190, 35, "Name", "Name:", "", "Main"
if (instr(message$, "Name")) print textcontrol get$ "Name"
```
### ![textcontrol](../manual-images/12.8.png)

**textcontrol get$**

`textcontrol get$ id$` gibt den Text zurück, auch wenn Return nicht gedrückt
wurde.

```basic
print textcontrol get$ "Name"
```
### textcontrol clear

`textcontrol clear id$` leert das Feld.

```basic
textcontrol clear "Name"
```
### textcontrol set

`textcontrol set id$, block$` versteckt die Eingabe mit `*` (`true`) oder zeigt
sie (`false`). `textcontrol set id$, text$` ersetzt den Text.
`textcontrol set id$, option$, value$` setzt `"align"` (`left`, `center`,
`right`), `"exclude"` oder `"include"` (erlaubte Zeichen), `"length"` (maximale
Zeichenzahl), `"type"` (`"number"` erlaubt Ziffern und einen Punkt,
`"alphanumeric"` alles), `"focus"` (`true`/`false`) und `"cursor"` (eine
Position, die dem Feld auch den Fokus gibt).

```basic
textcontrol set "Name", true
textcontrol set "Name", "length", "20"
textcontrol set "Name", "type", "number"
```
## Texteditoren

### textedit

`textedit x1, y1 to x2, y2, id$, scrollbarType, view$` erzeugt einen mehrzeiligen
Editor. Bildlaufleistentyp 0 ist keine, 1 senkrecht, 2 waagerecht, 3 beide. Er
folgt im Standardlayout allen Seiten.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
textedit 10, 10 to 290, 190, "Edit", 3, "Main"
textedit add "Edit", "first line"
```
### ![textedit](../manual-images/12.9.png)

**textedit add**

`textedit add id$, text$` hängt Text an. `textedit clear id$` entfernt allen
Text. Beides funktioniert auch, wenn der Editor nicht bearbeitbar ist.

```basic
textedit add "Edit", "another line"
```
### textedit get$ und textedit get

`textedit get$ id$` gibt den ganzen Text zurück; `textedit get$ id$, line` eine
Zeile. `textedit get id$, option$` gibt Zahlen zurück: `"countlines"`,
`"countphysicallines"`, `"currentline"`, `"textlength"`, `"cursor-position"`,
`"vertical-scrollbar"`, `"horizontal-scrollbar"` und `"hasChanged"`. Die
Optionen `"Line-Width"` und `"Line-Height"` nehmen eine Zeilennummer.

`textedit get id$, "Find", text$` (oder `"Case-Sensitive-Find"`) gibt die Nummer
der Zeile zurück, die den Text enthält, oder 0.

```basic
print textedit get$ "Edit"
print textedit get "Edit", "countlines"
```
### textedit set

Mit zwei Argumenten führt `textedit set` Bearbeitungsbefehle aus: `"cut"`,
`"copy"`, `"paste"`, `"clear"`, `"select-all"` und `"undo"`.

Mit einem Wahr/Falsch-Wert setzt es `"editable"`, `"wordwrap"`, `"autoindent"`,
`"changed"` (nach dem Speichern zurücksetzen), `"has-autocompletion"`,
`"color-case-sensitive"` und `"focus"`.

Mit einer Zahl setzt es `"autocomplete-start"` (Zeichen, bevor die Ergänzung
beginnt), `"Cursor"` (Versatz), `"gotoline"`, `"select"` (Zeile), `"tabwidth"`
und `"textwidth"` (beide in Pixeln).

Mit einer Zeichenkette setzt es `"font"` (wie in `draw set`), `"autocomplete"`
(ein Wort hinzufügen), `"align"` (`left`, `center`, `right`) oder `"plain"`,
`"fixed"` und `"bold"` mit einer Punktgröße als Zeichenkette.

```basic
textedit set "Edit", "editable", false
textedit set "Edit", "font", "system-fixed"
textedit set "Edit", "gotoline", 1
```
### textedit color

`textedit color id$, part$, r, g, b` setzt `"bgcolor"`, `"textcolor"`, `"color1"`
bis `"color4"` oder `"char-color"`. `textedit color id$, part$, command$` fügt
ein Wort zur Syntaxhervorhebung hinzu; `"char-color"` hebt nur sein erstes
Zeichen hervor.

```basic
textedit color "Edit", "color1", 0, 0, 200
textedit color "Edit", "color1", "print"
```
## Hyperlinks

### texturl

`texturl x, y, id$, label$, address$, view$` platziert einen anklickbaren Link,
der den Handler des Systems für die Adresse startet (Web, E-Mail oder FTP) und
ein Kontextmenü und Ziehen anbietet.

```basic
window open 100, 100 to 400, 160, "Main", "Main"
texturl 10, 10, "Link", "RenkuOS wiki", "https://wayofrenkuos.miraheze.org", "Main"
```
![hyperlink](../manual-images/12.10.png)

**texturl color**

`texturl color id$, part$, r, g, b` setzt die Farbe `"Label"`, `"Click"` oder
`"Mouse-over"`.

```basic
texturl color "Link", "Label", 0, 0, 200
```
## Farbwähler

### colorcontrol

`colorcontrol x, y, id$, view$` erzeugt den Standard-Farbwähler, 276 mal 54
Pixel. Er sendet keine Nachricht; lesen Sie ihn mit `colorcontrol get` und
setzen Sie ihn mit `colorcontrol set`.

```basic
window open 100, 100 to 426, 176, "Main", "Main"
colorcontrol 10, 10, "Picker", "Main"
colorcontrol set "Picker", 255, 255, 255
print colorcontrol get "Picker", "red"
```
![colorcontrol](../manual-images/12.11.png)

`colorcontrol get id$, part$` gibt `"red"`, `"green"` oder `"blue"` zurück,
jeweils 0 bis 255.

## Kalender

### calendar

`calendar x, y, id$, format$, date$, view$` erzeugt ein Datumsfeld mit einem
aufklappbaren Kalender. Das Format ist `"DDMMYYYY"` oder `"MMDDYYYY"` gefolgt von
`.`, `/` oder `\-`, zum Beispiel `"DDMMYYYY."`. Ein leeres Datum bedeutet
heute. Der Kalender sendet keine Nachrichten.

```basic
window open 100, 100 to 300, 200, "Main", "Main"
calendar 10, 10, "Cal", "DDMMYYYY.", "", "Main"
```
### ![calendar](../manual-images/12.12.png)

**calendar get$ und calendar set**

`calendar get$ id$` gibt das gewählte Datum im eigenen Format des Kalenders
zurück; `calendar set id$, date$` setzt es im selben Format.

```basic
calendar set "Cal", "07.12.2026"
print calendar get$ "Cal"
```
## Optionen und Tooltips

### option set

`option set id$, option$` und `option set id$, option$, value` stellen ein
Steuerelement ein:


|Option       |Wert      |Wirkung                                                |
|---|---|---|
|`"Auto-Resize"`|\-         |die View auf ihre bevorzugte Größe bringen             |
|`"Focus"`    |true/false |den Tastaturfokus geben oder nehmen                    |
|`"Enabled"`  |true/false |ein Steuerelement aktivieren oder deaktivieren         |
|`"Label"`    |Text       |die Beschriftung eines Steuerelements ändern           |
|`"Visible"`  |true/false |ein Steuerelement zeigen oder verstecken               |
|`"Bgcolor"`  |Farbname   |den Hintergrund ändern, z. B. `"B_PANEL_BACKGROUND_COLOR"`|

Steuerelemente sind hier Kontrollkästchen, Optionsfelder, Schieberegler,
Textfelder, Schaltflächen, Farbwähler, Drehfelder und Kalender.

```basic
option set "Ok", "Enabled", false
option set "Ok", "Label", "Not now"
option set "Name", "Focus", true
```
### option color

`option color view$, "BGColor", r, g, b` setzt den Hintergrund jeder View. Anders
als `draw set` ändert es die View selbst und übersteht das Zeichnen.

```basic
option color "Main", "BGColor", 240, 240, 240
```
### tooltip

`tooltip id$, text$` zeigt einen einzeiligen Hinweis, wenn die Maus über einer
View oder einem Widget ruht; ein leerer Text entfernt den Tooltip.

```basic
tooltip "Ok", "Save the file and close the window"
```
### tooltip color

`tooltip color "bgcolor"|"textcolor", r, g, b` ändert die Farben aller Tooltips
im Programm.

```basic
tooltip color "bgcolor", 0, 0, 0
tooltip color "textcolor", 255, 255, 255
```
---------------------------------------------------------------
[Zurück zum Inhalt](./index.html)


