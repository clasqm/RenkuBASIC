# 5\. Felder und Daten

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](./index.html)

---------------------------------------------------------------


Ein Feld enthält viele Werte unter einem Namen. Numerische Felder schreibt man
`a(...)`, Zeichenkettenfelder `a$(...)`.

## dim

`dim` erzeugt ein Feld oder vergrößert ein vorhandenes. Seine Argumente sind der
höchste Index für jede Dimension, und die Indizes beginnen bei 0, daher bleibt
Ihnen mit `dim a(5)` die Elemente `a(0)` bis `a(5)` — sechs davon. Die Elemente
beginnen als 0 oder `""`.

```basic
dim a(5)
for i = 1 to 5
    a(i) = i * i
next i
print a(1), a(5)
```
Mehrere Felder dürfen in einer Zeile erzeugt werden, und Felder dürfen bis zu
zehn Dimensionen haben:

```basic
dim a(10, 20), names$(5)
a(3, 4) = 12
names$(0) = "zero"
print a(3, 4), names$(0)
```
Wir raten davon ab, zu viele Dimensionen zu verwenden. Computer haben kein
Problem mit vielen Dimensionen, Menschen schon.

Das hier stellt ein eindimensionales Feld dar: `dim a(12)`

![Ein Feld mit einer Dimension](../manual-images/5.0.png)

Unser alter Freund, die Tabellenkalkulation, zeigt das zweidimensionale Feld:
`dim a(1000, 3000`)

![Zweidimensionales Feld](../manual-images/5.1.png)

Sogar drei Dimensionen bekommen wir hin: `dim a(6,10,5)`

![Eine dreidimensionale Tabelle](../manual-images/5.2.png)

Aber wie sieht es danach aus? Was Sie sich nicht vorstellen können, können Sie
nicht programmieren. Und Sie können es sicher nicht debuggen. Auch wenn
RenkuBASIC zehndimensionale Felder kann: Vertrauen Sie uns, Sie können es nicht.

`dim` kann nur vergrößern. Ein erneuter Aufruf mit größerer Größe behält die
alten Werte und füllt die neuen Elemente mit 0 oder `""`; ein Aufruf mit
kleinerer Größe tut nichts. Die Anzahl der Dimensionen eines vorhandenen Feldes
lässt sich nicht ändern. `redim` ist ein genaues Synonym für `dim`.

```basic
dim a(5)
a(3) = 99
dim a(8)
print a(3), a(8)
```
Gibt `99 0` aus.

Innerhalb eines Unterprogramms erzeugt `local a(5)` oder `static a(5)` ein
lokales Feld ohne `dim` (siehe
[Kapitel 4](04-Schleifen_und_Bedingungen.html#unterprogramme)).

## Feldverweise

`a()` mit leeren Klammern verweist auf das Feld als Ganzes. Übergeben Sie einen
Feldverweis an ein Unterprogramm, arbeitet das Unterprogramm mit dem Feld des
Aufrufers, nicht mit einer Kopie, daher kann es die Elemente ändern. Das ist auch
der einzige Weg, wie ein Unterprogramm mehrere Werte zurückgeben kann.

```basic
dim n(5)
fill(n())
print n(1), n(5)

sub fill(arr())
    local i
    for i = 1 to 5 : arr(i) = i : next i
end sub
```
## arraydim()

`n = arraydim(a())` gibt die Anzahl der Dimensionen eines Feldes zurück: 1 für
einen Vektor, 2 für eine Matrix und so weiter.

```basic
dim a(10, 10), b(10)
print arraydim(a()), arraydim(b())
```
Gibt `2 1` aus.

## arraysize()

`n = arraysize(a(), d)` gibt den höchsten Index in Dimension `d` des Feldes
zurück. Für `dim a(10, 20)` ist `arraysize(a(), 1)` gleich 10 und
`arraysize(a(), 2)` gleich 20, passend zu den Zahlen, die `dim` bekam.

```basic
dim a(10, 20)
for i = 1 to arraysize(a(), 1)
    for j = 1 to arraysize(a(), 2)
        a(i, j) = i * j
    next j
next i
print a(10, 20)
```
## arrayerase()

`arrayerase(a())` löscht ein ganzes Feld und gibt seinen Speicher frei. Es meldet
`array 'a()' is Deleted` auf der Standardausgabe.

```basic
dim a(5)
a(1) = 1
arrayerase(a())
print "array removed"
```
Nur ganze Felder können so gelöscht werden; einzelne Elemente lassen sich nicht
entfernen. Setzen Sie ein Element auf 0 oder `""`, um es zu leeren.

## Gespeicherte Daten: data und read

`data` speichert Literalwerte im Programm; `read` holt sie zurück, eine Variable
nach der anderen, in der Reihenfolge ihres Erscheinens. Zahlen und Zeichenketten
dürfen in einer `data`-Anweisung gemischt sein, und ein Programm darf so viele
`data`-Anweisungen enthalten, wie es will.

```basic
read name$, age
print name$, " is ", age

data "Ada", 36
```
`read` kann auch Feldelemente füllen. Das ist der klassische Weg, eine Tabelle
in ein Feld zu laden:

```basic
dim prime(5)
for i = 1 to 5 : read prime(i) : next i
print prime(5)

data 2, 3, 5, 7, 11
```
`read` und `data` müssen im Typ übereinstimmen: Eine Zahl in eine
Zeichenkettenvariable zu lesen oder umgekehrt ist ein Fehler. Wenn die Daten zu
Ende sind, erzeugt `read` eine Warnung oder einen Fehler und die Variable bleibt
auf 0 oder `""`.

Wie kann das nützlich sein? Betrachten Sie das Format
[Netpbm](https://en.wikipedia.org/wiki/Netpbm). RenkuOS hat Übersetzer, die
.pbm- und .ppm-Dateien schreiben, Grafikdateien, die ganz in ASCII kodiert sind.
Diese können als data-Anweisungen gespeichert, nach Bedarf gelesen und
wiederhergestellt und dann als Grafik verwendet werden. So liefern Sie eine
einzige Datei aus statt eines ganzen Haufens kleiner Grafikdateien, die
beschädigt werden oder verloren gehen könnten. Wenn Sie das in Aktion sehen
wollen, sehen Sie sich den Texteditor Trope in den Beispielen an.

## restore

`restore` setzt den Datenzeiger an den Anfang zurück, daher beginnt das nächste
`read` wieder bei der ersten `data`-Anweisung. Mit einer Marke beginnt das Lesen
bei der ersten `data`-Anweisung nach dieser Marke, was mehrere unabhängige
Datensätze in einem Programm erlaubt.

```basic
for pass = 1 to 2
    restore
    read a, b
    print a, b
next pass

data 1, 2
```
Mit Marken:

```basic
restore german
read one, one$
print one, one$
end

label german
data 1, "eins"
```
Element 0 eines Feldes ist ein normales Element. Die Zeichenkettenfunktionen
`token()` und `split()` (siehe [Kapitel 3](03-Zeichenketten.html#token) ändern die
Größe des übergebenen Feldes und lassen Element 0 unbenutzt, daher beginnen
Schleifen über ihre Ergebnisse bei 1.

Was nicht möglich ist (und wir haben es so oft versucht), ist, `label1`,
`label2`, `label3` und so weiter einzurichten und dann zu berechnen, welche
verwendet wird: Etwas wie `restore "label" + chr$(choice)` funktioniert einfach
nicht.

Das Beste, was Sie tun können, ist eher

```basic
if choice = 1 then
    restore label1
elsif choice=2 then
    restore label2
else
    restore label3
end if
```
Ja, das ist unbeholfen. Aber das ist einfach eine Einschränkung unserer
gewählten Sprache.

---------------------------------------------------------------

[Zurück zum Inhalt](./index.html)


