# 1\. Einleitung

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](./index.html)

---------------------------------------------------------------


## Was RenkuBASIC ist

RenkuBASIC ist ein traditioneller BASIC-Interpreter mit moderner grafischer
Oberfläche. Er kennt die klassischen BASIC-Konstrukte - Zeilennummern, `goto`,
`gosub`, `read`/`data`, Zeichenkettenvariablen mit `$` am Ende \- und fügt
richtige Unterprogramme und Funktionen, Bibliotheken, Felder, strukturierte
Schleifen und direkten Zugriff auf die RenkuOS-Oberfläche hinzu.

Er basiert auf [yab](https://github.com/lorglas/yab), das wiederum auf
[yabasic](https://github.com/marcIhm/yabasic) basiert. Für yab geschriebene
Programme laufen normalerweise unverändert. yabasic-Programme laufen, solange
sie das „Grafikfenster“ nicht aufrufen. RenkuBASIC ist die RenkuOS-Ausgabe dieser
Programmiertradition: Die Grafikbefehle sprechen die RenkuOS-API, der Interpreter
meldet sich als RenkuOS-Anwendung an, und ein kleiner Launcher-Stub gibt jedem
Programm seinen eigenen Deskbar- und „Zuletzt verwendete Anwendungen“-Eintrag
(siehe [Anhang D](Anhang-D.html)).

RenkuBASIC besteht aus dem Programm `renkubasic` und der Bibliothek
`librenkubasic.so`. Mehr brauchen Sie wirklich nicht. Es gibt einen Interpreter
für Konsolen- und GUI-Programme. Ein Programm, das kein Fenster öffnet, verhält
sich wie jedes Terminal-BASIC; eines, das ein Fenster öffnet, wird eine
RenkuOS-Anwendung, welcher Tradition es auch folgt. RenkuBASIC kann diesen
50 Jahre alten CLI-Code ausführen:

![Hammurabi](../manual-images/1.2.png)

und es kann ein modernes GUI-Programm erzeugen, das bis oben mit voll
funktionsfähigen Widgets gefüllt ist:

![AllInOne](../manual-images/1.3.png)

und alles dazwischen.

### Ein Programm starten

Schreiben Sie Ihr Programm in einem Texteditor und speichern Sie es mit der
Erweiterung `.yab`, zum Beispiel `Hello.yab`. Starten Sie es dann in einem
Terminal:

```sh
renkubasic Hello.yab
```
Ein Programm kann auch aus dem Tracker gestartet werden, indem Sie `renkubasic`
zum Programm machen, das `.yab`-Dateien öffnet, oder indem Sie einen
Launcher-Stub dafür bauen (siehe [Anhang D](Anhang-D.html)).

Der Interpreter liest die Datei, kompiliert sie und führt sie aus. Fehler werden
mit der Zeilennummer und dem fehlerhaften Text gemeldet; nichts läuft, bis das
ganze Programm gelesen und kompiliert ist, daher verhindert ein Syntaxfehler
irgendwo im Programm den Start.

Eine integrierte Entwicklungsumgebung ist ein anspruchsvollerer Texteditor, in
dem Sie Ihr Programm auf Knopfdruck starten können. RenkuBASIC wird ohne IDE
ausgeliefert. Das heißt nicht, dass es nie eine geben wird, sondern nur, dass
jede IDE, die wir für die Sprache entwickeln, in eigenen Paketen ausgeliefert
wird.

## Ein erstes Programm

Speichern Sie dies als `Hello.yab` (oder `test.bas`, oder wie Sie wollen), und
starten Sie es:

```basic
print "Hello, world!"
name$ = "RenkuBASIC"
print "This is " + name$
```
![Unser erstes Programm!](../manual-images/1.0.png)

`print` schreibt in das Terminalfenster (siehe [Kapitel 7](07-Bildschirmausgabe.html)).
Die zweite Zeile weist der Variablen `name$` eine Zeichenkette zu; das `$`
kennzeichnet eine Zeichenkettenvariable, und eine Variable ohne `$` enthält eine
Zahl.

Jedes RenkuBASIC-Programm ist eine RenkuOS-Anwendung und hat daher eine
MIME-Signatur: `application/x-vnd.renkubasic-app`, außer das Programm nennt in
einem Kommentar nahe dem Dateianfang eine eigene.

```basic
#mimetype "application/x-vnd.Pong.yab"
print "Hello, world!"
name$ = "RenkuBASIC"
print "This is " + name$
```
Andere Programme verwenden die Signatur, um diesem Programm eine Nachricht zu
senden (siehe `message send` in [Kapitel 10](10-Fenster.html#message-send)). Zwei
Anwendungen können keine Signatur teilen, daher braucht ein Programm, das neben
einem anderen laufen muss, eine eigene Signatur. Der Interpreter trägt keine
Signaturressource, daher warnt er nie über eine Abweichung.

## Direktmodus

Ohne Dateinamen gestartet, liest RenkuBASIC ein Programm von der Tastatur und
führt es aus, sobald Sie zweimal Return drücken:

```sh
renkubasic
```
![Direktmodus](../manual-images/1.1.png)

Das ist für schnelle Versuche gedacht: Das Programm kann nicht gespeichert
werden, verwenden Sie also einen Editor für alles, was Sie behalten wollen.

## Kommandozeilenoptionen [kommandozeilenoptionen]


|Option            |Bedeutung                                                                         |
|---|---|
|`\-help`         |kurze Hilfe; `\-help-usage` und `\-help-license` zeigen die Benutzung und die Lizenz|
|`\-version`      |gibt die Version aus und beendet das Programm                                     |
|`\-execute COMMANDS`|führt die Befehle in einer Zeichenkette aus, z. B. `renkubasic -execute "print 2+2"`|
|`\-check`        |nur kompilieren und mögliche Kompatibilitätsprobleme melden                       |
|`\-docu NAME`    |gibt die eingebettete Dokumentation eines Programms oder einer Bibliothek aus (siehe `doc`)|
|`\--fallbacks`   |gibt die bevorzugten und Ersatzprogramme für die Dokumentbefehle aus und beendet sich|
|`\-librarypath DIR`|sucht Bibliotheken in DIR vor dem Standardbibliotheksverzeichnis                  |
|`\-infolevel LEVEL`|wie viele Diagnoseausgaben gezeigt werden: `debug`, `note`, `warning` (Standard), `error` oder `fatal`|
|`\-enter`        |wartet nach dem Ende des Programms auf Return                                      |
|`\-\-`            |alles danach gehört zum Programm, nicht zum Interpreter                           |

Optionen dürfen abgekürzt werden. Eine Kurzform wählt die erste Option in der
Liste des Interpreters, zu der sie passt, daher bedeutet `\-e` `\-enter` und
nicht `\-execute`; schreiben Sie `\-ex` oder `\-execute` für Letzteres.

## Programmaufbau

Ein Programm ist eine Folge von Zeilen. Zeilennummern sind nicht Pflicht, aber
Sie dürfen sie verwenden, und `goto` und `gosub` akzeptieren eine Zeilennummer
oder eine Marke. Eine Zeile kann mehrere Anweisungen enthalten, getrennt durch
einen Doppelpunkt:

```basic
a = 1
b = 2
print a + b
```
und

```basic
a = 1 : b = 2 : print a + b
```
sind genau dasselbe Stück Code. Ein Doppelpunkt am Zeilenende ist erlaubt. Auch
eine Zeile, die nur aus einem Doppelpunkt besteht.

RenkuBASIC kennt keine Zeilenfortsetzung: Halten Sie jede Anweisung in einer
Zeile, oder trennen Sie mehrere Anweisungen mit Doppelpunkten.

### Marken

Eine Marke ist ein Name in einer eigenen Zeile; `goto` und `gosub` springen
dorthin:

```basic
goto skip
print "never printed"
label skip
print "jumped here"
```
**Wir erwähnen das nur aus historischer Vollständigkeit. RenkuBASIC kann moderne,
strukturierte Programmierung, die Zeilennummern und GOTO-Programmierung
unnötig macht. Wir hätten Marken ganz entfernt, wenn wir wüssten, wie man den
restore-Befehl sonst nutzen könnte.**

### Kommentare

Es gibt vier Arten von Kommentaren:

- `rem` (gefolgt von einem Leerzeichen) kommentiert den Rest der Zeile aus,
  wo immer es steht;
- `//` macht dasselbe;
- `\#` auch, aber nur als allererstes Zeichen einer Zeile - sonst ist `\#` eine
  Dateinummer;
- `'` wirkt wie `\#` und ist ebenfalls nur als allererstes Zeichen einer Zeile
  ein Kommentar.

`doc` (auch `docu` oder `documentation`) kennzeichnet eine Zeile als eingebettete
Dokumentation statt als Kommentar (siehe `doc` in [Kapitel 8](08-Systeminteraktionen.html)).

```basic
rem This whole line is a comment
// This one too
' and this
# and this
print "comments do not run" // trailing comment
print "they are for your eyes only" rem trailing comment
```
![Kommentare](../manual-images/1.5.png)

**Variablen**

Ein Variablenname darf Buchstaben, Ziffern, Punkte und Unterstriche enthalten
und unterscheidet Groß- und Kleinschreibung. `myvariable`, `MyVariable` und
`MYVARIABLE` sind drei verschiedene Variablen. Hier, ich beweise es Ihnen.

```basic
myvariable = 1: MyVariable = 2 : MYVARIABLE = 3
print myvariable, MyVariable , MYVARIABLE
```
![Groß- und Kleinschreibung](../manual-images/1.4.png)

Schlüsselwörter wie `print` unterscheiden dagegen keine Groß- und Kleinschreibung.
Sie können `PRINT` oder `Print` schreiben, wenn Sie wollen. Wir werden diese
Anomalie vielleicht in späteren Versionen von RenkuBASIC behandeln.

In RenkuBASIC gibt es zwei Arten von Variablen:

- numerische Variablen, zum Beispiel `count` oder `total.price`, die eine
  Gleitkommazahl doppelter Genauigkeit enthalten und mit 0 beginnen, bis ihnen
  ein anderer Wert zugewiesen wird; Es gibt keine eigene Integer-Variable.
  Ganzzahlen sind einfach Zahlen ohne Nachkommastellen, und große Ganzzahlen
  verlieren Genauigkeit wie jede Double-Zahl.
- Zeichenkettenvariablen, deren Name auf `$` endet, zum Beispiel `name$` oder
  `line$`, die Text enthalten und leer beginnen.
- In weiten Teilen dieses Handbuchs verwenden wir Variablennamen mit einem
  Zeichen wie a und a$. Sie können aber viel längere Namen verwenden, wie Sie
  unten sehen. Aber Vorsicht: Wenn sie zu lang werden, machen Sie beim Schreiben
  Tippfehler!

```basic
count = 3
count = count + 1
name$ = "Renku"
print name$, " ", count
```
Für gewöhnliche Variablen gibt es keine Deklaration: Eine Zuweisung erzeugt sie.
Felder sind die Ausnahme und müssen mit `dim` dimensioniert werden (siehe
[Kapitel 5](05-Felder.html)). Zeichenketten und Zahlen werden nie stillschweigend
gemischt: Verwenden Sie `str$()` und `val()` für die Umwandlung (siehe
[Kapitel 3](03-Zeichenketten.html)).

Davon abgesehen ist es gute Programmierpraxis, Variablen ausdrücklich zu
deklarieren, wenn Sie sie zum ersten Mal verwenden.

## Ausdrücke und Bedingungen [ausdruecke-und-bedingungen]

Es gibt keinen Unterschied zwischen einem Ausdruck und einer Bedingung: Ein
Vergleich ergibt einfach 1 für wahr und 0 für falsch. Das heißt, Sie können eine
Bedingung in einer Variablen speichern und jede Zahl in einem `if` verwenden:

```basic
a = 5
ok = a > 3 and a < 10
if (ok) print "in range"
```
`and` und `or` hören mit der Auswertung auf, sobald das Ergebnis bekannt ist,
daher ist `if (a <> 0 and 10/a > 2)` auch dann sicher, wenn `a` null ist. `not`
kehrt eine Bedingung um. Die vollständige Menge der Kontrollstrukturen finden
Sie in [Kapitel 4](04-Schleifen_und_Bedingungen.html).

## Zahlen- und Zeichenkettenliterale

Zahlen werden dezimal geschrieben (`42`, `\-1.5`), hexadezimal mit `0x` (`0xFF`)
oder binär mit `0b` (`0b1010`). Zeichenketten stehen in doppelten
Anführungszeichen. Der Backslash leitet Escape-Sequenzen in Zeichenketten ein:

```basic
print "a tab:\there"
print "a quote: \" and a backslash: \\"
print 0xFF, 0b1010
```
Die vollständige Liste der Escape-Sequenzen steht in
[Kapitel 16](16-Verschiedenes.html#escape-sequences).

## Fehler

Ein Laufzeitfehler gibt eine Meldung aus und hält das Programm an. Sie können
selbst einen auslösen mit `error` (siehe
[Kapitel 8](08-Systeminteraktionen.html)); `exit` beendet das Programm normal,
wahlweise mit einem Exit-Code:

```basic
print "before"
error "something went wrong"
print "never reached"
```
## Ein Programm beenden [programm-beenden]

`exit n` beendet mit n. Verwenden Sie `exit 0` für ein normales Ende.

Ein nicht abgefangener Fehler — ein Syntaxfehler, eine fehlende Datei, ein
Laufzeitfehler wie eine Division durch null — gibt die Meldung aus und beendet
mit einem Wert ungleich null; die Fehler des Interpreters nennen die Anweisung
oder die fehlende Sache statt eines allgemeinen Fehlers.

**Wie es weitergeht**

Kapitel [2](02-Zahlen.html) behandelt Zahlen und Arithmetik, Kapitel
[3](03-Zeichenketten.html) Zeichenketten, Kapitel
[4](04-Schleifen_und_Bedingungen.html) die Kontrollstrukturen und Unterprogramme.Die Grafik-Kapitel beginnen mit [Kapitel 9](09-Hinweise_und_Dateifenster.html).

---------------------------------------------------------------

[Zurück zum Inhalt](./index.html)


