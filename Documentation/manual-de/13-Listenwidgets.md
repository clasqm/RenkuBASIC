# 13\. Listenwidgets

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](./index.html)

---------------------------------------------------------------

Vier Widgets zeigen viele Einträge: die Listbox (reiner Text), die Dropbox (ein
Auswahlfeld), die Columnbox (eine Tabelle mit optionalen Symbolen) und die
Treebox (verschachtelte Einträge).

## Listboxen

### listbox

`listbox x1, y1 to x2, y2, id$, scrollbarType, view$` erzeugt eine Liste.
Bildlaufleistentyp 0 ist keine, 1 senkrecht, 2 waagerecht, 3 beide. Positionen
zählen ab 1.

Die Liste sendet `id$:_Select:n`, wenn ein Eintrag gewählt wird, und
`id$:_Invoke:n`, wenn er doppelt angeklickt oder mit Return bestätigt wird.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
listbox 10, 10 to 290, 200, "List", 1, "Main"
listbox add "List", "Apple"
listbox add "List", "Banana"
if (instr(message$, "_Select")) print listbox get$ "List", listbox get "List"
```
### ![listbox](../manual-images/13.0.png)

**listbox add**

`listbox add id$, item$` hängt einen Eintrag an; `listbox add id$, position,
item$` fügt ihn an einer Position ein.

```basic
listbox add "List", "Cherry"
listbox add "List", 1, "Apricot"
```
### listbox get und listbox get$

`listbox get id$` gibt die Nummer des gewählten Eintrags zurück, oder 0.
`listbox get$ id$, position` gibt den Text eines Eintrags zurück.

```basic
listbox select "List", 2
print listbox get$ "List", 2
```
### listbox count, remove, clear und sort

`listbox count id$` gibt die Anzahl der Einträge zurück. `listbox remove id$,
position` löscht einen, `listbox clear id$` löscht alle, und `listbox sort id$`
sortiert alphabetisch (also kommt `"10"` vor `"2"`). Das Sortieren entfernt die
Auswahl.

```basic
listbox sort "List"
print listbox count "List"
```
### listbox select

`listbox select id$, position` wählt einen Eintrag; 0 entfernt die Auswahl. Das
sendet auch die Auswahlnachricht.

```basic
listbox select "List", 1
```
## Dropboxen

### dropbox

`dropbox x1, y1 to x2, y2, id$, label$, view$` erzeugt ein Menüfeld: eine
Beschriftung und eine Schaltfläche, die eine Liste von Auswahlmöglichkeiten
öffnet. Die Wahl eines Eintrags sendet den Text des Eintrags als Nachricht.

```basic
window open 100, 100 to 400, 200, "Main", "Main"
dropbox 10, 10 to 190, 30, "Category", "Category:", "Main"
dropbox add "Category", "Audio"
dropbox add "Category", "Video"
if (instr(message$, "Category")) print dropbox get$ "Category", dropbox get "Category"
```
### ![dropbox](../manual-images/13.1.png)

**dropbox add, remove, clear und count**

`dropbox add id$, item$` hängt einen Eintrag an; `item$` von `"--"` fügt einen
Trenner hinzu. `dropbox remove id$, position` löscht einen Eintrag,
`dropbox clear id$` löscht alle und `dropbox count id$` gibt ihre Anzahl zurück.
Positionen zählen ab **0**.

```basic
dropbox add "Category", "--"
dropbox add "Category", "Graphics"
print dropbox count "Category"
```
### dropbox get und get$

`dropbox get id$` gibt die Position des gewählten Eintrags zurück,
`dropbox get$ id$, position` seinen Text. Ein gewählter Eintrag wird in
Nachrichten mit seinem Text gemeldet, nicht mit seiner Nummer.

```basic
print dropbox get$ "Category", 0
```
### dropbox select

`dropbox select id$, position` wählt einen Eintrag. Positionen zählen ab 0.

```basic
dropbox select "Category", 1
```
Beachten Sie, dass das Löschen des gewählten Eintrags seinen Nachbarn wählt, und
dass über diese Änderung keine Nachricht gesendet wird.

## Columnboxen

Eine Columnbox ist eine Tabelle: Zeilen und nummerierte Spalten, mit Text,
Bildern oder Symbolen in den Zellen. Zeilen und Spalten können vom Programm
nicht sortiert werden; der Benutzer kann durch Klicken auf einen Spaltentitel
sortieren, sofern nicht `"no-sorting"` angegeben wurde.

### columnbox

`columnbox x1, y1 to x2, y2, id$, hasHScrollbar, options$, view$` erzeugt die
Tabelle. Eine Columnbox hat immer eine senkrechte Bildlaufleiste. Die Optionen,
die mit Kommas kombiniert werden dürfen, sind `"movable"`, `"resizable"`,
`"popup"`, `"removable"`, `"no-sorting"` und `"no-border"`. Wenn Spalten
entfernt werden dürfen, erlauben Sie `"popup"`, damit sie zurückgeholt werden
können.

Nachrichten sind `id$:_Select:row` und `id$:_Invoke:row`.

```basic
window open 100, 100 to 400, 400, "Main", "Main"
columnbox 10, 10 to 290, 290, "Table", true, "movable, resizable", "Main"
columnbox column "Table", "Name", 1, 140, 60, 120, "align-left"
columnbox column "Table", "Age", 2, 100, 40, 80, "align-right"
columnbox add "Table", 1, 1, 16, "Ada"
columnbox add "Table", 2, 1, 16, "36"
```
### ![columnbox](../manual-images/13.2.png)

**columnbox column**

`columnbox column id$, name$, number, maxWidth, minWidth, width, alignment$`
fügt eine Spalte hinzu. Die Ausrichtung ist `"align-left"`, `"align-center"`
oder `"align-right"`. Spalten müssen existieren, bevor Einträge hinzugefügt
werden.

```basic
columnbox column "Table", "City", 3, 160, 60, 140, "align-left"
```
### columnbox add

`columnbox add id$, column, row, height, item$` platziert einen Eintrag in einer
Zelle und erzeugt die Zeile bei Bedarf; `height` ist die Zeilenhöhe in Pixeln
(14 oder 16 für Text, 18 für kleine Symbole). Ein vorhandener Eintrag wird
überschrieben.

Ein Eintrag darf auch ein Symbol sein:

- `"__Icon__=file$"` zeigt eine Bilddatei;
- `"__Path__=file$"` zeigt das große Tracker-Symbol einer Datei;
- `"__Mime__=signature$"` zeigt das kleine Symbol eines MIME-Typs.

Diese Bezeichner unterscheiden Groß- und Kleinschreibung.

```basic
columnbox add "Table", 1, 2, 16, "Grace"
columnbox add "Table", 1, 3, 18, "__Mime__=application/x-person"
```
### columnbox get und get$

`columnbox get id$` gibt die Nummer der gewählten Zeile zurück, oder 0.
`columnbox get$ id$, column, row` gibt den Text einer Zelle zurück (bei Symbolen
den Bezeichner und die Datei).

```basic
row = columnbox get "Table"
print columnbox get$ "Table", 1, row
```
### columnbox count und count column

`columnbox count id$` gibt die Anzahl der Zeilen zurück; `columnbox count column
id$` die Anzahl der Spalten.

```basic
print columnbox count "Table", columnbox count column "Table"
```
### columnbox remove und remove column

`columnbox remove id$, row` löscht eine Zeile; `columnbox remove column id$,
number` löscht eine Spalte.

```basic
columnbox remove "Table", 2
```
### columnbox clear und select

`columnbox clear id$` entfernt alle Zeilen. `columnbox select id$, row` wählt
eine Zeile; 0 entfernt die Auswahl.

```basic
columnbox select "Table", 1
```
### columnbox color

`columnbox color id$, part$, r, g, b` färbt einen Teil: `"text"`, `"selection"`,
`"selection-text"`, `"non-focus-selection"`, `"row-divider"` oder
`"background"`.

```basic
columnbox color "Table", "selection", 200, 200, 255
```
## Treeboxen

### treebox

`treebox x1, y1 to x2, y2, id$, scrollbarType, view$` erzeugt eine Liste, die
verschachtelte Einträge zeigen kann.

```basic
window open 100, 100 to 400, 400, "Main", "Main"
treebox 10, 10 to 290, 290, "Tree", 1, "Main"
treebox add "Tree", "Fruit"
treebox add "Tree", "Fruit", "Apple", true
```
### ![treebox](../manual-images/13.3.png)

**treebox add**

`treebox add id$, item$` fügt einen Eintrag der obersten Ebene hinzu;
`treebox add id$, head$, item$, expanded` fügt einen Eintrag unter `head$` hinzu,
aufgeklappt oder zugeklappt.

```basic
treebox add "Tree", "Fruit", "Banana", false
```
### treebox remove

`treebox remove id$, position` entfernt einen Eintrag der obersten Ebene;
`treebox remove id$, head$, item$` entfernt einen verschachtelten.

```basic
treebox remove "Tree", "Fruit", "Banana"
```
### treebox get$, count, select und sort

`treebox get$ id$, position` gibt einen Eintrag zurück; `treebox count id$` die
Anzahl der Einträge; `treebox select id$, position` wählt einen;
`treebox sort id$` sortiert alphabetisch.

```basic
treebox sort "Tree"
print treebox get$ "Tree", 1
```
### treebox expand und collapse

`treebox expand id$, head$` öffnet einen Zweig, `treebox collapse id$, head$`
schließt ihn.

```basic
treebox collapse "Tree", "Fruit"
treebox expand "Tree", "Fruit"
```
### treebox clear

`treebox clear id$` entfernt den ganzen Baum.

```basic
treebox clear "Tree"
```
---------------------------------------------------------------
[Zurück zum Inhalt](./index.html)


