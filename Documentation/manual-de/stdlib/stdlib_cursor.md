# Cursorbezogene Unterprogramme

**Bearbeiten den Cursor.**

Diese Unterprogramme brauchen das Dienstprogramm *tput*. Es ist Teil des Pakets
`ncurses` und sollte in einer Standardinstallation von RenkuOS schon vorhanden
sein.

Sicher, Sie können das mit PRINT AT machen. Das hier ist einfacher. Denken Sie
daran, dass `tput` bei 0,0 in der linken oberen Ecke zu zählen beginnt.

Für diese Bibliothek setzen Sie diese Befehle früh in Ihren Code:

`import stdlib_core`  
`import stdlib_cursor`

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](../index.html)

---------------------------------------------------------------

## CursorBottom()

Bewegt den Cursor nach links unten

**Verwendung**: `CursorBottom()`

## CursorDown()

Bewegt den Cursor x Zeilen nach unten

**Verwendung**: `CursorDown(rows)`
## CursorDownOne()

Bewegt den Cursor 1 Zeile nach unten

**Verwendung**: `CursorDownOne()`

## CursorHide()

Versteckt den Cursor

**Verwendung**: `CursorHide()`

## CursorHome()

Bewegt den Cursor nach links oben (0,0)

**Verwendung**: `CursorHome()`

## CursorLeft()

Bewegt den Cursor x Spalten nach links

**Verwendung**: `CursorLeft(columns)`

## CursorLeftOne()

Bewegt den Cursor 1 Spalte nach links

**Verwendung**: `CursorLeftOne()`

## CursorRestore()

Stellt die Cursorposition wieder her. Nur nach einem `CursorSave()` sinnvoll.

Beachten Sie, dass sie an EINER Stelle gespeichert wird; wenn mehrere Programme
sie verwenden, sind die Ergebnisse unvorhersehbar.

**Verwendung**: `CursorRestore()`

## CursorRight()

Bewegt den Cursor x Spalten nach rechts

**Verwendung**: `CursorRight(columns)`

## CursorRightOne()

Bewegt den Cursor 1 Spalte nach rechts

**Verwendung**: `CursorRightOne()`

## CursorSave()

Speichert die Cursorposition. Verwenden Sie danach `CursorRestore`, um sie
zurückzusetzen.

Beachten Sie, dass sie an EINER Stelle gespeichert wird; wenn mehrere Programme
sie verwenden, sind die Ergebnisse unvorhersehbar.

**Verwendung**: `CursorSave()`

## CursorShow()

Zeigt den Cursor.

**Verwendung**: `CursorShow()`

## CursorToColZero()

Bewegt den Cursor in Spalte null (ganz links)

**Verwendung:** `CursorToColZero()`

## CursorToLineZero()

Bewegt den Cursor in Zeile null (ganz oben)

**Verwendung:** `CursorToLineZero()`

## CursorToMiddle()

Bewegt den Cursor in die Mitte des Terminals

**Verwendung**: `CursorToMiddle()`

## CursorTop()

Ein Synonym für `CursorHome()`

Bewegt den Cursor nach links oben (0,0)

**Verwendung**: `CursorTop()`

## CursorToXY()

Bewegt den Cursor an die Position x, y (Spalte, Zeile)

Beachten Sie, dass das die richtige Reihenfolge ist, egal wie sehr andere
BASICs und sogar tput selbst auf (Zeile, Spalte) bestehen.

**Verwendung**: `CursorToXY(col, row)`

## CursorUp()

Bewegt den Cursor x Zeilen nach oben

**Verwendung**: `CursorUp(rows)`
## CursorUpOne()

Bewegt den Cursor 1 Zeile nach oben

**Verwendung**: `CursorUpOne()`


---------------------------------------------------------------

[Zurück zum Inhalt](../index.html)

