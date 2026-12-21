# 7\. Bildschirmausgabe und Eingabe

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](./index.html)

---------------------------------------------------------------


Alles in diesem Kapitel geschieht im Terminalfenster, in dem das Programm
gestartet wurde. Die Bildschirmbefehle am Ende des Kapitels brauchen einen Build
mit ncurses-Unterstützung, den das RenkuBASIC-Paket hat.

## print

`print` schreibt seine Argumente auf den Bildschirm und beginnt dann eine neue
Zeile. Elemente, die durch Kommas getrennt sind, werden mit einem Tabulator
dazwischen geschrieben; Elemente dürfen Zahlen oder Zeichenketten sein.

```basic
name$ = "Renku"
print "Hello, ", name$, " version ", 1.8
```
Ein abschließendes Semikolon unterdrückt den Zeilenwechsel, daher setzt das
nächste `print` in derselben Zeile fort:

```basic
print "Hello ";
print "world!"
```
Ein abschließendes Komma lässt die Ausgabe stattdessen an einem Tabulatorstopp
stehen:

```basic
print 1, 2,
print 3
```
`print` ohne Argumente schreibt eine leere Zeile. Dieselbe Anweisung schreibt in
eine Datei, wenn eine Dateinummer mit `\#` folgt, wie in
[Kapitel 6](06-Dateiverwaltung.html) gezeigt, das `print #` behandelt.

## print using

`print value using format$` gibt eine Zahl in einem Format aus, das in
[Kapitel 3](03-Zeichenketten.html#str) beschrieben wird. `using` entspricht
genau dem Formatieren der Zahl mit `str$()`:

```basic
for i = 1 to 3
    print sqrt(i) using "##.###"
next i
```
Ein zweites Argument ersetzt den Dezimalpunkt und das Tausendertrennzeichen, für
Sprachen, die `3,141.59` als `3.141,59` schreiben:

```basic
print 3141.59 using("##,###.##", ".,")
```
## input

`input` fragt den Benutzer nach einem Wert. Sein erstes Argument darf eine
Aufforderung sein; der Wert wird in der folgenden Variablen gespeichert. Ohne
Aufforderung wird ein `?` ausgegeben.

```basic
input "Your name: ", name$
print "Hello, ", name$
```
`input` teilt die Eingabe an Leerraum, daher liest das Einlesen von zwei
Variablen zwei Wörter aus einer Zeile:

```basic
input "Two numbers: ", a, b
print a + b
```
Das Lesen aus einer Datei funktioniert genauso mit einer Dateinummer nach `\#`;
siehe [Kapitel 6](06-Dateiverwaltung.html), das `input #` behandelt.

## line input

`line input` liest eine ganze Zeile, Leerzeichen eingeschlossen, und entfernt den
abschließenden Zeilenwechsel. Das ist der richtige Befehl für Namen, Sätze und
Dateizeilen.

```basic
line input "Say something: ", text$
print len(text$), " characters"
```
## Der Bildschirm: clear screen

Die fortgeschrittenen Bildschirmbefehle brauchen zuerst einen geleerten
Bildschirm. `clear screen` löscht das Terminal und schaltet RenkuBASIC in den
Vollbildmodus, in dem der Cursor überall platziert werden kann. `cls` ist ein
Synonym für `clear screen`. Denken Sie daran als Entsprechung zu `tput init` in
einem Bash-Skript: Beide aktivieren `ncurses`.

```basic
clear screen
print "The screen is now ours."
```
Nach einem Programm, das den Bildschirm geleert hat, gibt der Interpreter
`\---Program done, press RETURN---` aus und wartet, damit die Ausgabe gelesen
werden kann (siehe `end` in
[Kapitel 4](04-Schleifen_und_Bedingungen.html#programm-beenden)).

## print at

`print at(x, y)` gibt an einer Position im geleerten Bildschirm aus, gezählt von
0, 0 in der linken oberen Ecke. `@` darf für `at` geschrieben werden. Positionen
außerhalb des Bildschirms werden auf seinen Rand gekürzt. `peek("screenwidth")`
und `peek("screenheight")` geben die Größe des Terminals.

```basic
clear screen
w = peek("screenwidth") - 1
h = peek("screenheight") - 1
print at(w/2, h/2) "middle"
```
Die Position darf mit Farben kombiniert werden; die Reihenfolge ist zuerst
`color`, dann `at`.

## print color

`print color(fore$)` oder `print color(fore$, back$)` ändert die Textfarben für
diese Ausgabe. Die Namen sind `black`, `white`, `red`, `blue`, `green`, `yellow`,
`cyan` und `magenta` und dürfen auf drei Buchstaben abgekürzt werden. `colour`
ist eine akzeptierte Schreibweise. Farben brauchen `clear screen`.

```basic
clear screen
print color("red") "red text"
print color("black", "yellow") "black on yellow"
```
## print reverse

`print reverse` tauscht Vordergrund und Hintergrund für diese Ausgabe, was Text
hervorhebt. Es braucht `clear screen`.

```basic
clear screen
print "normal, "
print reverse "reversed"
```
## inkey$

`inkey$` wartet auf einen Tastendruck und gibt die Taste als Zeichenkette
zurück. Mit einem Argument wartet es höchstens so viele Sekunden und gibt `""`
zurück, wenn nichts gedrückt wurde. `inkey$` braucht `clear screen`.

Gewöhnliche Tasten geben sich selbst zurück; Funktionstasten geben `f1` bis `f24`
zurück, und die Sondertasten geben `enter`, `backspace`, `del`, `esc`, `tab`,
`up`, `down`, `left`, `right`, `home`, `end`, `ins`, `scrnup` und `scrndown`
zurück. Mausereignisse in einem Grafikfenster werden in
[Kapitel 10](10-Fenster.html#mouse) beschrieben.

```basic
clear screen
print "Press a key, or wait three seconds."
k$ = inkey$(3)
print "You pressed: ", k$
```
## getscreen$() und putscreen

`getscreen$(x1, y1, x2, y2)` kopiert ein Rechteck des Bildschirms in eine
Zeichenkette, und `putscreen s$, x, y` zeichnet eine solche Zeichenkette an einer
Position. Beide brauchen `clear screen`.

```basic
clear screen
print "Hello"
s$ = getscreen$(0, 0, 5, 1)
putscreen s$, 10, 5
```
## peek und das Terminal

`peek("screenwidth")` und `peek("screenheight")` geben die Größe des Terminals in
Zeichen zurück. Ihr Gegenstück `peek$()` und die anderen `peek`-Ziele werden in
[Kapitel 8](08-Systeminteraktionen.html#peek) beschrieben.

---------------------------------------------------------------

[Zurück zum Inhalt](./index.html)


