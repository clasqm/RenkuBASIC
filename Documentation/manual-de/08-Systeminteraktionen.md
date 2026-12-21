# 8\. Systeminteraktionen

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](./index.html)

---------------------------------------------------------------


## Andere Programme starten

### system()

`system(command$)` übergibt einen Befehl an die Shell und gibt seinen Exit-Code
zurück. Die Ausgabe des Befehls wird nicht gezeigt; verwenden Sie `system$()`,
wenn Sie sie wollen. `sys()` ist ein Synonym für `system()`.

```basic
if (system("mkdir " + dir$) <> 0) error "could not create the directory"
```
### system$()

`system$()` führt einen Befehl aus und gibt seine gesamte Ausgabe als eine
Zeichenkette zurück, einschließlich des abschließenden Zeilenwechsels. `shell()`,
`sys$()` und `shell$()` sind Synonyme für `system$()`. `chomp$()` entfernt diesen
Zeilenwechsel (siehe
[Kapitel 3](03-Zeichenketten.html#chomp)).

```basic
print "Today is ", chomp$(system$("date"))
```
Einige Posix-Befehle haben eigene Schalter, die den Zeilenwechsel unterdrücken.

**launch**

`launch file$` öffnet eine Datei mit der Anwendung, die RenkuOS ihrem Typ
zuordnet. Eine URL oder eine E-Mail-Adresse funktioniert auch.

```basic
launch "https://wayofrenkuos.miraheze.org"
```
## Datum und Uhrzeit

### date$

`date$` (ohne Klammern) gibt eine Zeichenkette fester Breite aus sechs Feldern
zurück, getrennt durch Bindestriche: Wochentagsnummer (0 = Sonntag),
Monatsnummer, Tag des Monats, vierstelliges Jahr, abgekürzter Wochentagsname und
abgekürzter Monatsname.

```basic
dim f$(6)
n = split(date$, f$(), "-")
print f$(4), "-", f$(2), "-", f$(3)
```
### time$

`time$` (oder `time$()`) gibt vier durch Bindestriche getrennte Felder zurück:
Stunden, Minuten, Sekunden und die Anzahl der Sekunden seit dem Programmstart.
Die ersten drei werden auf zwei Ziffern mit führenden Nullen aufgefüllt.

```basic
print "The time is ", left$(time$, 8)
```
### sleep, pause und wait

`sleep n`, `pause n` und `wait n` sind drei Namen für denselben Befehl: `n`
Sekunden warten, wobei `n` einen Bruchteil haben darf. Ein sleep lässt sich nicht
unterbrechen, aber `inkey$(n)` wartet höchstens `n` Sekunden auf eine Taste
(siehe [Kapitel 7](07-Bildschirmausgabe.html#inkey)).

```basic
print "Please wait ..."
sleep 1.5
print "done"
```
## Beenden und Fehlschlagen

### exit

`exit` hält das Programm sofort an. `exit n` gibt auch den Exit-Code `n` an die
Shell zurück.

```basic
print "leaving now"
exit 1
```
### error

`error message$` gibt einen RenkuBASIC-Fehler mit der aktuellen Zeilennummer aus
und hält das Programm an. Verwenden Sie es, um Eingaben oder unmögliche Zustände
abzulehnen.

```basic
a = 12
if (a > 10) error "value out of range: " + str$(a)
```
### iscomputeron

`iscomputeron` ist 1, solange der Computer an ist. Es existiert für
Endlosschleifen, die seltsam aussehen sollen; verwenden Sie in der Praxis
`while (1)`.

```basic
while (iscomputeron)
    sleep 1
wend
```
## peek, peek$ und poke

### peek

`peek` liest Zahlen vom Interpreter und vom System. Sein Argument wählt aus, was
gelesen wird:


|Argument                       |Ergebnis                                            |
|---|---|
|`peek(n)`                      |das nächste Byte der geöffneten Datei `n`            |
|`"screenwidth"`, `"screenheight"`|Terminalgröße in Zeichen, nach `clear screen`       |
|`"desktopwidth"`, `"desktopheight"`|Schreibtischgröße in Pixeln                        |
|`"menuheight"`                 |Höhe der Menüleiste in Pixeln                        |
|`"scrollbarwidth"`             |Breite einer senkrechten Bildlaufleiste in Pixeln    |
|`"tabheight"`                  |Höhe eines Tabs in einer Tab-View in Pixeln          |
|`"argument"`                   |Anzahl der verbleibenden Argumente für das Programm  |
|`"isbound"`                    |in RenkuBASIC immer 0, es gibt keine gebundenen Programme|
|`"version"`                    |die Hauptversionsnummer                              |
|`"loudness"`                   |die aktuelle Systemlautstärke                        |
|`"error"`                      |die Nummer des letzten `open`/`seek`-Fehlers (siehe unten)|

```basic
print "Desktop: ", peek("desktopwidth"), "x", peek("desktopheight")
```
### peek$()

`peek$` liest Zeichenketten:


|Argument             |Ergebnis                                 |
|---|---|
|`peek$("os")`        |der Name des Betriebssystems, `RenkuOS`  |
|`peek$("version")`   |die vollständige Versionszeichenkette    |
|`peek$("infolevel")` |`debug`, `note`, `warning`, `error` oder `fatal`|
|`peek$("error")`     |eine Beschreibung des letzten `open`/`seek`-Fehlers|
|`peek$("library")`   |die Bibliothek, in der diese Anweisung steht|
|`peek$("env", name$)`|der Wert einer Umgebungsvariablen        |
|`peek$("argument")`  |das nächste Argument, das dem Programm gegeben wurde|
|`peek$("refsreceived")`|die Datei, mit der eine Datendatei geöffnet wurde|
|`peek$("loudness")`  |die Lautstärke als Zeichenkette          |

```basic
while (peek("argument"))
    print peek("argument"), ": ", peek$("argument")
wend
```
Argumente sind die, die nach der Programmdatei kommen: In
`renkubasic app.yab one two` gibt `peek$("argument")` zuerst `one` und dann `two`
zurück, und `peek("argument")` zählt von 2 herunter. Verwenden Sie das für
Kommandozeilenoptionen:

```basic
print "Hello, ", peek$("argument")
```
### poke

`poke` ändert Dinge, die `peek` lesen kann:

- `poke "infolevel", "debug"` ändert, wie viel der Interpreter meldet;
- `poke #n, byte` schreibt ein Byte in die geöffnete Datei `n`.

```basic
poke "infolevel", "note"
print "notes are now shown"
poke "infolevel", "warning"
```
### peek und poke mit Dateien

`peek(n)` gibt das nächste Byte der Datei `n` zurück und rückt die Position
weiter; `eof(n)` sagt Ihnen, wann nichts mehr übrig ist. `poke #n, value`
schreibt ein Byte. So kopieren Sie eine Datei Byte für Byte und so behandeln Sie
Binärdateien, die mit einem `b`-Modus geöffnet wurden (siehe
[Kapitel 6](06-Dateiverwaltung.html)).

```basic
open "a.txt" for reading as 1
open "b.txt" for writing as 2
while (not eof(1))
    poke #2, peek(1)
wend
close -2
```
### Fehler bei open und seek [fehler-bei-open-und-seek]

Wenn `open` oder `seek` als Bedingung verwendet wird, hält ein Fehlschlag das
Programm nicht an, und `peek("error")` (eine Zahl) oder `peek$("error")` (eine
Meldung) erklären ihn.


|Code|Bedeutung                            |
|---|---|
|2   |diese Dateinummer wird bereits verwendet |
|3   |kein gültiger Dateimodus              |
|4   |die Datei konnte nicht geöffnet werden |
|5   |zu viele geöffnete Dateien            |
|9   |ungültige Stream-Nummer               |
|10  |seek konnte die Datei nicht positionieren |
|11  |seek auf einer Datei, die nicht geöffnet ist |
|12  |seek-Modus ist nicht `begin`, `end` oder `here`|

```basic
if (open(1, "missing.txt") = 0) print peek$("error")
```
## Die Zwischenablage

### clipboard copy und clipboard paste$

`clipboard copy text$` legt eine Zeichenkette in die Systemzwischenablage und
ersetzt, was dort war. `clipboard paste$` gibt den Inhalt der Zwischenablage als
Zeichenkette zurück.

```basic
clipboard copy "written by RenkuBASIC"
print clipboard paste$
```
## Dateien und Verzeichnisse

Diese Funktionen arbeiten mit Dateien über den Namen statt über nummerierte
Streams, und sie ergänzen die Befehle in
[Kapitel 6](06-Dateiverwaltung.html). Alle geben Zeichenketten zurück.

### Verzeichniskonstanten und currentdir$

RenkuBASIC setzt diese schreibgeschützten Zeichenkettenkonstanten beim Start.
Das Programm kann sie nicht ändern. Jeder Pfad kommt ohne abschließenden
Schrägstrich und ohne abschließenden Zeilenwechsel.

|Konstante|Wert|
|---|---|
|`programdir$`|das Verzeichnis, das das aktuelle Programm enthält, z. B. `/boot/home/Desktop`; im Direktmodus leer|
|`startdir$`|das Verzeichnis, aus dem das Programm gestartet wurde; im Direktmodus leer|
|`bindir$`|das Verzeichnis, das die ausführbare Datei `renkubasic` enthält|
|`syslibdir$`|das Verzeichnis, das die Bibliothek `librenkubasic.so` enthält|
|`userlibdir$`|das Verzeichnis, das die RenkuBASIC-Bibliotheken enthält, z. B. die Standardbibliotheken|
|`desktopdir$`|das Desktop-Verzeichnis (`B_DESKTOP_DIRECTORY`)|
|`trashdir$`|das Systempapierkorb-Verzeichnis (`B_TRASH_DIRECTORY`)|
|`tempdir$`|das System-Temporärverzeichnis (`B_SYSTEM_TEMP_DIRECTORY`)|

Direktmodus bedeutet, RenkuBASIC ohne Programmdatei auszuführen. `currentdir$`
ist eine Zeichenkettenvariable, keine Konstante. Sie enthält das aktive
Verzeichnis, wie `chomp$(system$("pwd"))`, und wird bei jeder Verwendung neu
gelesen. Wenn ein Programm ihr einen Wert zuweist, gibt die nächste Verwendung
noch das aktive Verzeichnis zurück. Alle diese Namen sind unabhängig von Groß-
und Kleinschreibung.

```basic
print "program: ", programdir$
print "started in: ", startdir$
print "now in: ", currentdir$
print "temp: ", tempdir$
```


|Funktion                          |Ergebnis                                                     |
|---|---|
|`BFILE_SIZE$(file$)`              |die Größe einer Datei, z. B. `12.5 KB`                       |
|`BDIR_SIZE$(path$)`               |die Gesamtgröße eines Verzeichnisses                         |
|`BFILE_COPY$(source$, destination$)`|`3:File copied` bei Erfolg, sonst ein Fehlercode und eine Meldung|
|`BFILE_LINK$(target$, link$)`     |`3:Symlink created: ...`, sonst ein Fehlercode und eine Meldung|
|`BFILE_DIR_EXISTS$(path$)`        |`1`, wenn die Datei oder das Verzeichnis existiert, sonst `0`|
|`BFILE_DELETE$(path$)`            |`1`, wenn die Datei oder das leere Verzeichnis gelöscht wurde, sonst `0`|

### BFILE\_SIZE$()

```basic
print "size: ", BFILE_SIZE$("/boot/system/bin/renkubasic")
```
### BDIR\_SIZE$()

```basic
print "home directory: ", BDIR_SIZE$("/boot/home")
```
### BFILE\_COPY$()

```basic
print BFILE_COPY$("a.txt", "b.txt")
```
### BFILE\_LINK$()

```basic
print BFILE_LINK$("/boot/home/a.txt", "/boot/home/b.txt")
```
### BFILE\_DIR\_EXISTS$()

```basic
if (BFILE_DIR_EXISTS$("/boot/home") = "1") print "home exists"
```
### BFILE\_DELETE$()

```basic
print BFILE_DELETE$("/boot/home/old.txt")
```
## Dateiattribute

RenkuOS speichert Attribute neben dem Inhalt einer Datei. Die
`attribute`-Befehle lesen und schreiben sie; der Attributname darf einen
Namensraum wie `Media:Width` enthalten.

### attribute set

`attribute set type$, name$, value$, file$` setzt ein Attribut und ersetzt es,
wenn es existiert. Der Typ ist einer von `String`, `Int`, `i8`, `u8`, `i16`,
`u16`, `i32`, `u32`, `i64`, `u64`, `Double`, `Float`, `Mime`, `Bool` oder `Time`.

```basic
attribute set "String", "MyApp:Comment", "written by RenkuBASIC", "notes.txt"
```
### attribute get$

`value$ = attribute get$ name$, file$` gibt ein Attribut als Zeichenkette
zurück. Ein leerer Name gibt eine Liste aller Attribute und ihrer Typen zurück;
leerer Name und leerer Dateiname geben das Verzeichnis des Programms zurück.

```basic
print attribute get$ "", "notes.txt"
```
### attribute get

`value = attribute get name$, file$` gibt den numerischen Wert eines Attributs
zurück, der bei `Bool`-Attributen 1 oder 0 ist.

```basic
if (attribute get "BEOS:PREF_APP", "notes.txt") print "has a preferred app"
```
### attribute clear

`attribute clear name$, file$` löscht ein Attribut.

```basic
attribute clear "MyApp:Comment", "notes.txt"
```
## Threads

### thread get

`id = thread get option$, program$` findet ein laufendes Programm. Mit `"teamid"`
ist das Programm eine vollständige Kommandozeile; mit `"threadid"` ist es ein
Programmname. Die Funktion gibt -1 zurück, wenn nichts passt.

```basic
print thread get "teamid", "/boot/system/bin/renkubasic"
```
### thread remove

`thread remove option$, id` beendet ein Team oder einen Thread und gibt bei
Erfolg 1 zurück. Das kann Ihr System zum Absturz bringen: Verwenden Sie es nur,
wenn Sie wissen, was Sie tun.

```basic
id = thread get "teamid", "/boot/home/kamikaze.yab"
print thread remove "teamid", id
```
## Lokalisierung [lokalisierung]

Diese Befehle übersetzen die Zeichenketten Ihres Programms mit Katalogdateien in
die Sprache des Benutzers.

### localize

`localize` schaltet die automatische Übersetzung für die Zeichenketten von
Fenstern, Widgets und Menüs ein; `localize catalog$` nennt den zu verwendenden
Katalog, zum Beispiel `x-vnd.myprogram`.

```basic
localize "x-vnd.myprogram"
window open 100,100 to 300,200, "Win", "Win"
window close "Win"
```
Kataloge liegen in `/boot/system/data/locale/catalogs` (installiert) oder
`/boot/home/config/non-packaged/data/locale/catalogs` (während der Entwicklung),
in einem Verzeichnis, das nach dem Katalog benannt ist, mit einer Datei je
Sprache wie `en.catalog` und `de.catalog`. Jede Zeile eines Katalogs enthält die
ursprüngliche Zeichenkette und ihre Übersetzung, beide in Anführungszeichen:

```
# English        German
"File"           "Datei"
"Quit"           "Beenden"
```
### localize stop

`localize stop` schaltet die automatische Übersetzung wieder aus. Widgets
arbeiten möglicherweise nicht richtig, bis die Lokalisierung wieder eingeschaltet
ist, verwenden Sie das also nur aus gutem Grund.

```basic
localize stop
print "untranslated from here on"
```
### translate$()

`translate$(text$)` übersetzt eine Zeichenkette mit dem aktiven Katalog.
Verwenden Sie es für Meldungen, die schon übersetzt zu Ihnen zurückkommen, etwa
Menümeldungen.

```basic
print translate$("File")
```
### language$

`language$` gibt die aktuelle Systemsprache als zweistelligen Code zurück, zum
Beispiel `en`, `de` oder `fr`. Verwenden Sie es, um übersetzte Meldungen oder
Dateien zu wählen.

```basic
a$ = language$
if (a$ = "de") print "Hallo"
```
### LANGUAGE_AVAILABLE$()

`LANGUAGE_AVAILABLE$(option$)` listet die installierten Sprachen. `"code"` gibt
Codes wie `en-EN`, `"realname"` gibt Namen wie `English (Europe)`, und
`"CD_with_index"` oder `"RN_with_index"` setzen vor jeden Eintrag eine Nummer.

```basic
print LANGUAGE_AVAILABLE$("code")
```
### TIMEZONES_AVAILABLE$ und DEFAULTTIMEZONE

`TIMEZONES_AVAILABLE$` listet die dem System bekannten Zeitzonen.
`DEFAULTTIMEZONE` gibt die aktuelle Zeitzone als Zahl zurück.

```basic
print DEFAULTTIMEZONE
```
## Eingebettete Dokumentation [eingebettete-dokumentation]

### doc

`doc` beginnt einen Kommentar, der gesammelt statt ignoriert wird: Der Text
landet im Feld `docu$()`, und `renkubasic -doc program.yab` gibt ihn aus. `docu`
und `documentation` werden ebenfalls akzeptiert.

```basic
doc  This program adds two numbers.
doc  It is an example of embedded documentation.
input "First: ", a
input "Second: ", b
print a + b
```
### docu$()

`docu$()` enthält die gesammelte Dokumentation, eine Zeile pro Eintrag, beginnend
bei Index 1. `arraysize(docu$(), 1)` gibt die Anzahl der Zeilen.

```basic
for i = 1 to arraysize(docu$(), 1)
    print docu$(i)
next i

docu  A line of documentation.
```

---------------------------------------------------------------

[Zurück zum Inhalt](./index.html)


