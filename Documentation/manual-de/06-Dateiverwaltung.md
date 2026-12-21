# 6\. Dateiverwaltung

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](./index.html)

---------------------------------------------------------------


RenkuBASIC liest und schreibt Text über nummerierte Dateien. `open` gibt Ihnen
eine Nummer, `print #` und `input #` verwenden sie, und `close` gibt sie zurück.

Verglichen mit einigen anderen Dialekten ist die Dateiverwaltung von RenkuBASIC
leicht zu lernen. Vertrauen Sie uns, BaCon ist viel schwieriger!

Sie können theoretisch bis zu 124 Dateien gleichzeitig geöffnet haben. Bitte tun
Sie das nicht.

## open

Die einfachste Form öffnet eine Datei zum Lesen:

```basic
open 1, "notes.txt"
line input #1 a$
print a$
close 1
```
Die Dateinummer darf mit einem Rautezeichen geschrieben werden, und der Modus
darf als Zeichenkette oder als `for ... as`-Klausel angegeben werden:

```basic
open "log.txt" for writing as #2
print #2 "a line"
close #2

```
|Modus                |Bedeutung                                                               |
|--------------------|------------------------------------------------------------------------|
|`"r"` oder `for reading`|nur lesen; die Datei muss existieren (der Standard)                     |
|`"r+"`              |lesen und schreiben; wird angelegt, wenn sie fehlt, aber `print #` funktioniert nicht, nur `poke`|
|`"w"` oder `for writing`|nur schreiben; wird angelegt, eine vorhandene Datei wird geleert        |
|`"a"` oder `for appending`|anhängen; wird angelegt, wenn sie fehlt                                 |
|mit `b`, z. B. `"rb"`|Binärmodus statt Textmodus                                             |

`open` kann auch als Funktion verwendet werden. Sie gibt dann die Dateinummer
zurück, oder 0, wenn die Datei nicht geöffnet werden konnte, daher funktioniert
sie in einer Bedingung. `peek$("error")` sagt Ihnen, was schiefging, und die
Codes stehen in [Kapitel 8](08-Systeminteraktionen.html#fehler-bei-open-und-seek):

```basic
f = open("missing.txt", "r")
if (f = 0) print "could not open: ", peek$("error")
```
Wenn Sie die Nummer weglassen, wählt `open()` eine und gibt sie zurück:

```basic
f = open("notes.txt")
print eof(f)
close f
```
Wenn Sie jedoch `open()` die Nummer wählen lassen, durchsucht es nur 1–123, daher
endet die automatische Auswahl bei 123 Kanälen; #124 ist nur erreichbar, wenn Sie
es ausdrücklich nennen.

**close**

`close n` schließt eine Datei; `close -2` schließt jede geöffnete Datei. Das
Schließen gibt die Nummer zur Wiederverwendung frei und schreibt ausstehende
Ausgaben.

```basic
open "data.txt" for writing as 1
print #1 "one"
close -2
```
Nicht benötigte Kanäle so bald wie möglich zu schließen ist eine der wichtigsten
Fähigkeiten in RenkuBASIC.

**Schreiben: print**

`print #n` schreibt genau so in eine Datei, wie `print` auf den Bildschirm
schreibt: Ein Komma trennt Elemente mit einem Tabulator, ein abschließendes
Semikolon unterdrückt den Zeilenwechsel, und `using` formatiert Zahlen. Siehe
[Kapitel 7](07-Bildschirmausgabe.html#print).

```basic
open "table.txt" for writing as 1
for i = 1 to 3
    print #1 i, i * i
next i
close 1
```
## freefile

`freefile` gibt die niedrigste Dateinummer zurück, die nicht benutzt wird.
Verwenden Sie sie, wenn Sie eine Dateinummer selbst übernehmen. Das Ergebnis ist
eine Zahl, also funktioniert `handle = freefile` auch ohne Klammern.

```basic
handle = freefile : open "file.txt" for writing as #handle
print #handle "written through the first free channel"
close #handle
```
Wenn alle Kanäle benutzt werden, gibt `freefile` 0 zurück.

## kill, rm und del

`kill filename$` löscht eine Datei vollständig. `rm` und `del` sind Synonyme für
`kill`. Der Name muss eine einzelne Datei sein: Wenn er `*` oder `?` enthält,
löscht `kill` nichts und gibt 2 zurück. `kill` gibt zurück:

|Code|Bedeutung|
|---|---|
|0|die Datei wurde gelöscht|
|1|die Datei existiert nicht|
|2|der Name enthält `*` oder `?`, oder es ist kein einzelner Dateiname|
|4|ein anderer Fehler, zum Beispiel ein Verzeichnis oder keine Berechtigung|

Sowohl `kill "old.txt"` als auch `x = kill "old.txt"` sind gültig.

```basic
x = kill "old.txt"
if (x = 1) print "no such file"
```

## trash

`trash filename$` verschiebt eine Datei in den Systempapierkorb. Wie `kill`
akzeptiert es nur einen Dateinamen. Die Rückgabecodes sind dieselben wie bei
`kill`: 0 bei Erfolg, 1 wenn die Datei nicht existiert, 2 wenn der Name `*` oder
`?` enthält, und 4 bei jedem anderen Fehler. `x = trash "old.txt"` ist gültig.

```basic
x = trash "old.txt"
if (x <> 0) print "could not move the file to the trash: ", x
```

## Lesen: input # und line input

`line input #n` liest eine vollständige Zeile, einschließlich Leerzeichen, ohne
den abschließenden Zeilenwechsel. `input #n` liest jeweils ein Element und hält
bei Leerraum an, daher nehmen drei Variablen drei Wörter aus der Zeile.

```basic
open "table.txt"
line input #1 a$
print a$
close 1
open "words.txt" for writing as 1
print #1 "alpha beta"
close 1
open 1, "words.txt"
input #1 first$, second$
print second$, first$
close 1
```
## eof()

`eof(n)` gibt 1 zurück, wenn nichts mehr zu lesen ist, sonst 0. Schleifen Sie mit
`while (not eof(n))`, um eine ganze Datei zu lesen:

```basic
open 1, "notes.txt"
while (not eof(1))
    line input #1 a$
    print a$
wend
close 1
```
## seek und tell

`seek #n, position` verschiebt die Lese-/Schreibposition. Das optionale dritte
Argument sagt, von wo aus die Position zählt: `"begin"` (der Standard), `"end"`
oder `"here"`.

`tell(#n)` gibt die aktuelle Position in Bytes zurück.

```basic
open 1, "notes.txt"
seek #1, 0, "end"
print "size: ", tell(#1)
close 1
```
Das Schreiben an einer Position überschreibt die Bytes dort; es fügt sie nicht
ein. Um die Größe einer Datei zu finden, ist die Kombination aus Sprung ans Ende
und tell oben der traditionelle Weg, und `BFile_Size$()` (siehe
[Kapitel 8](08-Systeminteraktionen.html#bfile_size)) ist der direkte.

## Einzelne Bytes lesen und schreiben

`peek(n)` gibt das nächste Byte einer geöffneten Datei als Zahl zurück und rückt
die Position weiter; am Dateiende erzeugt es einen Fehler, prüfen Sie also mit
`eof()`. `poke #n, byte` schreibt ein Byte. So werden Binärdateien behandelt;
öffnen Sie sie mit einem `b`-Modus.

```basic
open 1, "notes.txt", "rb"
while (not eof(1))
    print peek(1), " "
wend
close 1
```
## Dateien und der Rest des Handbuchs

`peek` und `poke` werden in [Kapitel 8](08-Systeminteraktionen.html#peek)
beschrieben, zusammen mit den `BFile_*`-Funktionen zum Kopieren, Löschen,
Verlinken und Messen von Dateien und den `attribute`-Befehlen für RenkuOS-
Dateiattribute. `filepanel` in
[Kapitel 9](09-Hinweise_und_Dateifenster.html#filepanel) fragt den Benutzer nach
einem Dateinamen.

---------------------------------------------------------------

[Zurück zum Inhalt](./index.html)


