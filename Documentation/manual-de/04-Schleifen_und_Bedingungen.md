# 4\. Schleifen, Bedingungen und Unterprogramme

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](./index.html)

---------------------------------------------------------------


Dieses Kapitel behandelt die Anweisungen, die entscheiden, was als Nächstes
läuft: Verzweigungen, Schleifen, Sprünge und Unterprogramme.

## Bedingungen

Eine Bedingung ist ein gewöhnlicher Ausdruck. `true` ist 1 und `false` ist 0, und
beide Wörter dürfen statt der Zahlen verwendet werden:

```basic
ok = true
if (not ok) print "never"
```
`and`, `or` und `not` verbinden Bedingungen. `!` darf für `not` geschrieben
werden, und Klammern machen die Gruppierung deutlich. Sowohl `and` als auch `or`
hören mit der Auswertung auf, sobald das Ergebnis bekannt ist (siehe
[Kapitel 1](01-Einleitung.html#ausdruecke-und-bedingungen)).


|Schlüsselwort|Bedeutung|
|---|---|
|`true` |1      |
|`false`|0      |
|`not`, `!`|negieren |

```basic
a = 5
if (a > 0 and a < 10) print "single digit"
if (not (a > 10)) print "smaller than eleven"
```
## if

Es gibt zwei Formen. Die kurze Form hat kein `then` und endet am Zeilenende,
daher kann nur eine einzelne Zeile bedingt sein:

```basic
if (2 < 3) print "the short form"
```
Die lange Form verwendet `then` und muss mit `endif` (oder `fi`, oder `end if`)
geschlossen werden:

```basic
a = 2
if (a = 1) then
    print "one"
elsif (a = 2)
    print "two"
else
    print "something else"
endif
```
`elsif` darf auch als `elseif` geschrieben werden, und jedes `elsif` darf ein
optionales `then` tragen. Der `else`-Zweig ist optional. Nach einem `else` darf
keine Bedingung stehen; verwenden Sie dafür `elsif`.

### if ... then in einer Zeile

Nach `then` dürfen Anweisungen in derselben Zeile folgen; in diesem Fall ist
`endif` trotzdem nötig, wenn das Konstrukt über Zeilen gehen soll. Halten Sie die
beiden Formen auseinander, dann ist die Regel einfach: `then` plus Zeilenwechsel
braucht `endif`; kein `then` bedeutet nur diese Zeile.

## switch

`switch` vergleicht einen Ausdruck mit einer Reihe von Werten. Jeder Zweig
beginnt mit `case`, und die ganze Anweisung endet mit `end switch`. Anders als
in manchen BASIC-Dialekten endet ein Zweig **nicht** von selbst: Verwenden Sie
`break`, sonst läuft auch der nächste Fall.

```basic
n = 3
switch n
    case 1 : print "one" : break
    case 2 : print "two" : break
    default : print "many"
end switch
```
Mehrere `case`-Marken dürfen einen Zweig teilen. Ein `default`-Zweig ist optional
und fängt alles ab, was zu keinem `case` passt.

```basic
switch n
    case 2 : case 3 : print "two or three" : break
    case 4 : print "four" : break
end switch
```
`case` vergleicht Zahlen mit Zahlen und Zeichenketten mit Zeichenketten; der
Ausdruck des `switch` entscheidet, was gilt.

## Schleifen

### for ... next

`for` zählt eine Variable durch einen Bereich. `step` setzt die Schrittweite,
die negativ sein darf; der Standard ist 1. `next` darf die Variable nennen oder
nicht.

```basic
for a = 1 to 5
    print a
next a
```
Die Grenzen und die Schrittweite werden bei jedem Durchlauf neu ausgewertet,
daher dürfen sie von der Schleifenvariablen abhängen.

```basic
for a = 10 to 1 step -3
    print a
next
```
### while ... wend

`while` prüft seine Bedingung vor jedem Durchlauf, daher kann der Rumpf auch null
Mal laufen. `wend` darf als `end while` geschrieben werden.

```basic
a = 1
while (a <= 3)
    print a
    a = a + 1
wend
```
### repeat ... until

`repeat` prüft seine Bedingung nach jedem Durchlauf, daher läuft der Rumpf
mindestens einmal, und wiederholt **bis** die Bedingung wahr wird.

```basic
a = 1
repeat
    print a
    a = a + 1
until (a > 3)
```
### do ... loop

`do` und `loop` bilden eine Endlosschleife; verlassen Sie sie mit `break` oder
`goto`.

```basic
a = 1
do
    print a
    a = a + 1
    if (a > 3) break
loop
```
### break und continue

`break` verlässt die innerste Schleife oder den `switch`. `continue` beginnt
sofort den nächsten Durchlauf einer `for`-, `while`-, `repeat`- oder
`do`-Schleife; bei `for` und `while` wird die Bedingung erneut geprüft, bei
`repeat` und `do` nicht.

```basic
for a = 1 to 6
    if (mod(a, 2) = 0) continue
    print a
next a
```
Gibt die ungeraden Zahlen `1 3 5` aus.

## Sprünge

`goto` setzt an einer Marke oder Zeilennummer fort; `gosub` merkt sich auch, wo
es herkam, und `return` geht dorthin zurück.

```basic
goto skip
print "never"
label skip
print "here"
print "before"
gosub hello
print "after"
end
label hello
print "inside"
return
```
Marken sind lokal für das Programm oder die Bibliothek, in der sie stehen, daher
dürfen zwei Bibliotheken dieselbe Marke verwenden. `goto` darf eine Schleife
verlassen, darf aber nicht verwendet werden, um ein Unterprogramm zu verlassen.

`on goto` und `on gosub` wählen ein Ziel nach Nummer aus einer Liste. Eine Zahl
von 1 oder kleiner wählt das erste Ziel; eine Zahl über dem Ende wählt das
letzte, daher sind der erste und der letzte Eintrag bequeme Auffangwerte.

```basic
choice = 2
on choice goto first, second, first
label first
print "first"
end
label second
print "second"
```
## Unterprogramme [unterprogramme]

`sub` definiert ein Unterprogramm mit einem Namen, einer optionalen
Parameterliste, einem Rumpf und `end sub`. Ein Name, der auf `$` endet, gibt eine
Zeichenkette zurück; jeder andere Name gibt eine Zahl zurück.

```basic
print twice(21)

sub twice(n)
    return n * 2
end sub
```
Ein Unterprogramm darf aufgerufen werden, bevor seine Definition erscheint, darf
`return` überall verwenden, und `return` ohne Wert ergibt 0 oder die leere
Zeichenkette. Fehlende Argumente sind 0 oder `""`.

```basic
print greet$("Renku")

sub greet$(name$)
    return "Hello, " + name$ + "!"
end sub
```
Parameter sind immer lokal. Andere Variablen sind global, sofern nicht anders
deklariert:

- `local` macht eine Variable lokal für diesen Aufruf und setzt sie bei jedem
  Aufruf auf 0 oder `""`;
- `static` macht eine Variable lokal für das Unterprogramm, behält aber ihren
  Wert zwischen den Aufrufen;
- Felder dürfen ohne `dim` als local oder static deklariert werden.

```basic
count()
count()


sub count()
    static calls
    calls = calls + 1
    print calls
end sub
```
`numparams` (auch `numparam` geschrieben) enthält die Anzahl der tatsächlich
übergebenen Argumente, was einem Unterprogramm mehrere Aufrufformen erlaubt:

```basic
print part$("123456789", 4)
print part$("123456789", 3, 7)

sub part$(a$, startpos, endpos)
    if (numparams = 2) return mid$(a$, startpos)
    return mid$(a$, startpos, endpos - startpos + 1)
end sub
```
`from` und `to` sind reservierte Wörter (siehe
[Kapitel 16](16-Verschiedenes.html#reserved-words)), deshalb heißen die
Parameter oben `startpos` und `endpos`.

Ein Unterprogramm und ein Feld dürfen keinen Namen teilen, weil `name(...)`
zwischen einem Aufruf und einem Element mehrdeutig ist.

## Bibliotheken und import

Eine Bibliothek ist eine `.yab`-Datei, die Unterprogramme und Variablen
definiert. `import` lädt sie; der Dateiname wird ohne `.yab` angegeben.

```basic
import mylib

print mylib.square(5)
```
Mit `export` gekennzeichnete Unterprogramme sind auch ohne Bibliothekspräfix
verfügbar, ungekennzeichnete nur mit Präfix:

```basic
export sub square(n)
    return n * n
end sub
```
`import` sucht im aktuellen Verzeichnis, dann in `libs` und `subs` darunter, dann
im Einstellungsverzeichnis von RenkuBASIC
(`/boot/home/config/settings/renkubasic`) oder im Verzeichnis, das mit
`\-librarypath` angegeben wurde (siehe
[Kapitel 1](01-Einleitung.html#kommandozeilenoptionen)).

## Das Programm beenden [programm-beenden]

`end` hält das Programm an. Wenn ein Fenster geöffnet oder der Bildschirm
geleert wurde, gibt der Interpreter `\---Program done, press RETURN---` aus und
wartet, damit die Ausgabe gelesen werden kann. `exit` hält sofort an und darf
einen Exit-Code tragen (siehe [Kapitel 8](08-Systeminteraktionen.html#exit)).

## Unterbrechungen

Strg-C hält das Programm normalerweise mit einem Fehler an. `on interrupt
continue` ignoriert Strg-C bis zum Programmende, und `on interrupt break`
stellt den Standard wieder her. Das um eine Dateiaktualisierung zu legen, ist
eine vernünftige Vorsichtsmaßnahme.

```basic
on interrupt continue
print "critical work"
on interrupt break
```

---------------------------------------------------------------

[Zurück zum Inhalt](./index.html)


