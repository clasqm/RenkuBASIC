# 16\. Verschiedenes

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](./index.html)

---------------------------------------------------------------

## Escape-Sequenzen [escape-sequences]

In einem Zeichenkettenliteral leitet ein Backslash ein Sonderzeichen ein. Diese
Sequenzen werden beim Lesen des Programms ersetzt, daher ist `len("\n")` gleich 1.


|Sequenz|Zeichen                              |
|---|---|
|`\n`   |Zeilenwechsel                         |
|`\t`   |Tabulator                             |
|`\v`   |senkrechter Tabulator                 |
|`\b`   |Rückschritt                           |
|`\r`   |Wagenrücklauf                         |
|`\f`   |Seitenvorschub                        |
|`\a`   |Glocke                                |
|`\\`  |Backslash                             |
|`\'`   |einfaches Anführungszeichen           |
|`\"`   |doppeltes Anführungszeichen           |
|`\xHEX`|das Zeichen mit dem Hexadezimalcode HEX|

```basic
print "two\nlines"
print "a\ttab"
print "\x41 is A"
```
Weil `\` ein Escape-Zeichen ist, muss ein Backslash in einem Pfad verdoppelt
werden. RenkuOS-Pfade verwenden `/`, das betrifft also vor allem Text, der kein
Pfad ist.

Mit `input` oder `line input` gelesene Eingabe ist von Escape-Sequenzen nicht
betroffen: nur Literale sind es.

![escapes](../manual-images/16.0.png)

## Trennzeichen und Kommentare

`:` trennt Anweisungen in einer Zeile:

```basic
a = 1 : b = 2 : print a + b
```
Es gibt vier Kommentarstile: `rem` und `//` überall in einer Zeile, und `\#` und
`'` nur als allererstes Zeichen einer Zeile. Ein `\#` anderswo ist eine
Dateinummer oder ein Syntaxfehler, und ein `'` anderswo macht die Zeile zu einem
Syntaxfehler.

```basic
# a whole-line comment
' and a second one
rem another one
print "code" // and a trailing comment
```
`doc` (auch `docu` oder `documentation` geschrieben) ist ein Kommentar, den der
Compiler getrennt sammelt, damit Dokumentation im Programm leben kann; siehe
[Kapitel 8](08-Systeminteraktionen.html#eingebettete-dokumentation).

## Code erzeugen, während das Programm läuft

RenkuBASIC kann Code kompilieren und ausführen, der nicht in der Datei war, was
nützlich ist, wenn der Code vom Benutzer kommt.

### compile

`compile(code$)` kompiliert ein Stück Code und macht es zum Teil des laufenden
Programms. Kompilierte Unterprogramme bleiben für den Rest der Programmlaufzeit;
es gibt keine Möglichkeit, sie zu entfernen.

```basic
compile("sub double(n):return n*2:end sub")
print double(21)
```
### execute und execute$

`execute(name$, args...)` ruft ein numerisches Unterprogramm auf, dessen Name in
einer Zeichenkette steht; `execute$()` tut dasselbe für ein
Zeichenketten-Unterprogramm. Das ist der einzige Weg, ein Unterprogramm
aufzurufen, dessen Name beim Schreiben des Programms nicht bekannt war, etwa
eines, das gerade mit `compile()` erzeugt wurde.

```basic
compile("sub addit(a,b):return a+b:end sub")
print execute("addit", 2, 3)
print execute$("greet$", "Renku")
sub greet$(name$)
    return "Hello, " + name$ + "!"
end sub
```
Fast immer sollten Sie einfach den Namen des Unterprogramms direkt schreiben;
verwenden Sie `execute`, wenn der Name ein Datum ist.

## nano

`nano file$` öffnet `file$` im Texteditor nano im aktuellen Terminalfenster.
Ohne Argument startet `nano` den Editor ohne geladene Datei. Hat das Programm
kein Terminalfenster (ein GUI-Programm), öffnet sich ein neues Terminalfenster.
`nano` gibt bei Erfolg 0 und bei einem Fehler 1 zurück; `x = nano` ist gültig.

```basic
x = nano "notes.txt"
if (x <> 0) print "nano did not start"
```

## expander

`expander file$` öffnet `file$` in Expander, dem Archivwerkzeug von RenkuOS
(`/boot/system/apps/Expander`). Ohne Argument öffnet es Expander ohne geladene
Datei. `expander` gibt bei Erfolg 0 und bei einem Fehler 1 zurück;
`x = expander` ist gültig.

```basic
x = expander "archive.zip"
```

## screenblanker

`screenblanker` aktiviert sofort den aktuellen Bildschirmschoner von RenkuOS.
Er arbeitet auf dem ganzen Bildschirm, nicht nur auf einem Terminal, und der
Bildschirmschoner kann einen Moment brauchen, um die Kontrolle zurückzugeben.
`screenblanker` gibt bei Erfolg 0 und bei einem Fehler 1 zurück;
`x = screenblanker` ist gültig.

```basic
x = screenblanker
if (x <> 0) print "could not start the screen saver"
```

## screenshot destination$

`screenshot destination$` macht ein Bildschirmfoto des gesamten Bildschirms und
speichert es als PNG-Datei. Das Schlüsselwort gibt bei Erfolg 0 und bei einem
Fehler 1 zurück; sowohl `screenshot destination$` als auch
`x = screenshot destination$` sind gültig.

- Wenn `destination$` `"clipboard"` ist, geht das Bildschirmfoto im PNG-Format in
  die Systemzwischenablage.
- Wenn `destination$` ein Dateipfad ist, wird das Bildschirmfoto in dieser Datei
  gespeichert. Das Format ist immer PNG: Eine andere Erweiterung wird entfernt
  und bei Bedarf `.png` angehängt.
- Wenn `destination$` leer ist, öffnet sich ein Dateifenster. Es beginnt im
  Desktop-Verzeichnis und schlägt den Namen `screenshot.png` vor.

```basic
x = screenshot tempdir$ + "/desktop.png"
if (x <> 0) print "screenshot failed"
screenshot "clipboard"
```

Der Befehl `screenshot x1, y1 to x2, y2, bitmap$` in
[Kapitel 15](15-Medien.html#screenshot) kopiert stattdessen einen Teil des
Desktops in eine Bitmap-Variable.

## stylededit

`stylededit file$` öffnet `file$` in StyledEdit
(`/boot/system/apps/StyledEdit`). Ohne Argument öffnet `stylededit`
StyledEdit ohne geladene Datei. Es wird keine Dateitypprüfung für `file$` gemacht.
StyledEdit startet als externes Programm, und Kontrolle und Fokus kehren zum
RenkuBASIC-Programm zurück. `stylededit` gibt bei Erfolg 0 und bei einem Fehler 1
zurück; `x = stylededit` ist gültig.

```basic
x = stylededit "notes.txt"
```

## lpe

`lpe file$` öffnet `file$` im Texteditor Pe
(`/boot/system/apps/Pe/Pe`). Ohne Argument öffnet `lpe` Pe ohne geladene
Datei. Es wird keine Dateitypprüfung für `file$` gemacht. Pe startet als
externes Programm, und Kontrolle und Fokus kehren zum RenkuBASIC-Programm
zurück. `lpe` gibt bei Erfolg 0 und bei einem Fehler 1 zurück; `x = lpe` ist
gültig.

```basic
x = lpe "notes.txt"
```

## pdf

`pdf file$` öffnet `file$` im Standard-PDF-Betrachter des Systems. Ohne
Argument öffnet `pdf` den Betrachter ohne geladene Datei. Es wird keine
Dateitypprüfung für `file$` gemacht. Der Betrachter startet als externes
Programm, und Kontrolle und Fokus kehren zum RenkuBASIC-Programm zurück. `pdf`
gibt bei Erfolg 0 und bei einem Fehler 1 zurück. Es gibt auch 1 zurück, wenn
keine Standardanwendung für PDF-Dateien festgelegt ist; `x = pdf` ist gültig.

```basic
x = pdf "manual.pdf"
```

## html

`html file$` öffnet `file$` im Standardbetrachter für `text/html` des Systems.
Das ist die Anwendung, die für das Öffnen von HTML-Dateien eingestellt ist,
nicht die Anwendung für das Öffnen von URLs. Ohne Argument öffnet `html` den
Betrachter ohne geladene Datei. Es wird keine Dateitypprüfung für `file$`
gemacht. Der Betrachter startet als externes Programm, und Kontrolle und Fokus
kehren zum RenkuBASIC-Programm zurück. `html` gibt bei Erfolg 0 und bei einem
Fehler 1 zurück. Es gibt auch 1 zurück, wenn keine Standardanwendung für
HTML-Dateien festgelegt ist; `x = html` ist gültig.

```basic
x = html "page.html"
```

Die Dokumentbefehle unten suchen ein Programm in einer festen Liste. Sie
verwenden das bevorzugte Programm, wenn es existiert. Wenn es nicht existiert,
versuchen sie Ersatz1, dann Ersatz2 und so weiter. Führen Sie
`renkubasic --fallbacks` aus, um die Liste aller Dokumentbefehle und ihrer
bevorzugten und Ersatzprogramme auszugeben.

## docx

`docx file$` öffnet `file$` im ersten Programm seiner Liste, das existiert:

1. bevorzugt: `/boot/system/apps/LibreOffice/LibreOffice Writer`
2. Ersatz1: `/boot/system/apps/Calligra/Words`
3. Ersatz2: `/boot/system/apps/PureWriter/PureWriter`
4. Ersatz3: `/boot/system/apps/Ixel`

Ohne Argument öffnet `docx` das Programm ohne geladene Datei. Es wird keine
Dateitypprüfung für `file$` gemacht. Das Programm startet als externes
Programm, und Kontrolle und Fokus kehren zum RenkuBASIC-Programm zurück. `docx`
gibt bei Erfolg 0 und bei einem Fehler 1 zurück. Es gibt auch 1 zurück, wenn
kein Programm in der Liste existiert; `x = docx` ist gültig.

```basic
x = docx "report.docx"
```

## xlsx

`xlsx file$` öffnet `file$` im ersten Programm seiner Liste, das existiert:

1. bevorzugt: `/boot/system/apps/LibreOffice/LibreOffice Calc`
2. Ersatz1: `/boot/system/apps/Calligra/Sheets`
3. Ersatz2: `/boot/system/apps/Atomo123/Atomo123`

Ohne Argument öffnet `xlsx` das Programm ohne geladene Datei. Es wird keine
Dateitypprüfung für `file$` gemacht. Das Programm startet als externes
Programm, und Kontrolle und Fokus kehren zum RenkuBASIC-Programm zurück. `xlsx`
gibt bei Erfolg 0 und bei einem Fehler 1 zurück. Es gibt auch 1 zurück, wenn
kein Programm in der Liste existiert; `x = xlsx` ist gültig.

```basic
x = xlsx "sheet.xlsx"
```

## pptx

`pptx file$` öffnet `file$` im ersten Programm seiner Liste, das existiert:

1. bevorzugt: `/boot/system/apps/LibreOffice/LibreOffice Impress`
2. Ersatz1: `/boot/system/apps/Calligra/Stage`

Ohne Argument öffnet `pptx` das Programm ohne geladene Datei. Es wird keine
Dateitypprüfung für `file$` gemacht. Das Programm startet als externes
Programm, und Kontrolle und Fokus kehren zum RenkuBASIC-Programm zurück. `pptx`
gibt bei Erfolg 0 und bei einem Fehler 1 zurück. Es gibt auch 1 zurück, wenn
kein Programm in der Liste existiert; `x = pptx` ist gültig.

```basic
x = pptx "slides.pptx"
```

## odt

`odt file$` öffnet `file$` im ersten Programm seiner Liste, das existiert:

1. bevorzugt: `/boot/system/apps/LibreOffice/LibreOffice Writer`
2. Ersatz1: `/boot/system/apps/Calligra/Words`
3. Ersatz2: `/boot/system/apps/PureWriter/PureWriter`
4. Ersatz3: `/boot/system/apps/Zwriter`

Ohne Argument öffnet `odt` das Programm ohne geladene Datei. Es wird keine
Dateitypprüfung für `file$` gemacht. Das Programm startet als externes
Programm, und Kontrolle und Fokus kehren zum RenkuBASIC-Programm zurück. `odt`
gibt bei Erfolg 0 und bei einem Fehler 1 zurück. Es gibt auch 1 zurück, wenn
kein Programm in der Liste existiert; `x = odt` ist gültig.

```basic
x = odt "document.odt"
```

## ods

`ods file$` öffnet `file$` im ersten Programm seiner Liste, das existiert:

1. bevorzugt: `/boot/system/apps/LibreOffice/LibreOffice Calc`
2. Ersatz1: `/boot/system/apps/Calligra/Sheets`
3. Ersatz2: `/boot/system/apps/Atomo123/Atomo123`

Ohne Argument öffnet `ods` das Programm ohne geladene Datei. Es wird keine
Dateitypprüfung für `file$` gemacht. Das Programm startet als externes
Programm, und Kontrolle und Fokus kehren zum RenkuBASIC-Programm zurück. `ods`
gibt bei Erfolg 0 und bei einem Fehler 1 zurück. Es gibt auch 1 zurück, wenn
kein Programm in der Liste existiert; `x = ods` ist gültig.

```basic
x = ods "sheet.ods"
```

## odp

`odp file$` öffnet `file$` im ersten Programm seiner Liste, das existiert:

1. bevorzugt: `/boot/system/apps/LibreOffice/LibreOffice Impress`
2. Ersatz1: `/boot/system/apps/Calligra/Stage`

Ohne Argument öffnet `odp` das Programm ohne geladene Datei. Es wird keine
Dateitypprüfung für `file$` gemacht. Das Programm startet als externes
Programm, und Kontrolle und Fokus kehren zum RenkuBASIC-Programm zurück. `odp`
gibt bei Erfolg 0 und bei einem Fehler 1 zurück. Es gibt auch 1 zurück, wenn
kein Programm in der Liste existiert; `x = odp` ist gültig.

```basic
x = odp "slides.odp"
```

## odg

`odg file$` öffnet `file$` im ersten Programm seiner Liste, das existiert:

1. bevorzugt: `/boot/system/apps/LibreOffice/LibreOffice Draw`
2. Ersatz1: `/boot/system/apps/Calligra/Karbon`

Ohne Argument öffnet `odg` das Programm ohne geladene Datei. Es wird keine
Dateitypprüfung für `file$` gemacht. Das Programm startet als externes
Programm, und Kontrolle und Fokus kehren zum RenkuBASIC-Programm zurück. `odg`
gibt bei Erfolg 0 und bei einem Fehler 1 zurück. Es gibt auch 1 zurück, wenn
kein Programm in der Liste existiert; `x = odg` ist gültig.

```basic
x = odg "drawing.odg"
```

## xcf

`xcf file$` öffnet `file$` in GIMP. Ohne Argument öffnet `xcf` GIMP ohne
geladene Datei. Es wird keine Dateitypprüfung für `file$` gemacht. GIMP startet
als externes Programm, und Kontrolle und Fokus kehren zum RenkuBASIC-Programm
zurück. `xcf` gibt bei Erfolg 0 und bei einem Fehler 1 zurück. Es gibt auch 1
zurück, wenn `gimp` nicht gestartet werden kann; `x = xcf` ist gültig.

```basic
x = xcf "image.xcf"
```

## psd

`psd file$` öffnet `file$` in GIMP. Ohne Argument öffnet `psd` GIMP ohne
geladene Datei. Es wird keine Dateitypprüfung für `file$` gemacht. GIMP startet
als externes Programm, und Kontrolle und Fokus kehren zum RenkuBASIC-Programm
zurück. `psd` gibt bei Erfolg 0 und bei einem Fehler 1 zurück. Es gibt auch 1
zurück, wenn `gimp` nicht gestartet werden kann; `x = psd` ist gültig.

```basic
x = psd "image.psd"
```

## Reservierte Wörter [reserved-words]

Jeder Befehls- und Funktionsname ist ein Schlüsselwort und darf nicht als
Variablenname verwendet werden. Die vollständige Liste steht in
[Anhang A](Anhang-A.html); die Namen, über die man am leichtesten stolpert, sind
`to`, `at`, `color`, `count`, `text`, `line`, `set`, `get`, `send`, `save`,
`new`, `add`, `remove`, `sort`, `select`, `expand`, `collapse` und `scale`, die
wie gewöhnliche Wörter aussehen, bis der Compiler sie als Variablen ablehnt.

Funktionsnamen mit `$` am Ende sind von den numerischen verschieden: `get` und
`get$` sind zwei verschiedene Funktionen, und eine Variable darf `getter$`
heißen, weil das kein Schlüsselwort ist.

Einige Bezeichner, die wie Variablen aussehen, sind ebenfalls reserviert:
`argument`, `debug`, `fatal`, `infolevel`, `library`, `main`, `note`, `os`,
`screen`, `screenheight`, `screenwidth`, `version`, `warning`, dazu die von
`inkey$` und `keyboard message$()` zurückgegebenen Tastennamen wie `up`, `down`,
`left`, `right`, `home`, `end`, `ins`, `del`, `esc`, `enter`, `backspace`, `tab`,
`scrnup`, `scrndown` und `f1` bis `f24`.

## Allerlei

- `to` ist sowohl die obere Grenze in `for`-Schleifen als auch der Trenner
  zwischen zwei Punkten in Zeichenbefehlen:
  `draw line 10,10 to 100,100, "Main"`.
- `;` am Ende von `print` unterdrückt den Zeilenwechsel; `,` rückt zum nächsten
  Tabulatorstopp.
- `\--` als einziges Argument eines Menü- oder Popup-Menüeintrags ist eine
  Trennlinie.
- Ein Programm darf mit einer Shebang-Zeile beginnen,
  `\#!/boot/system/bin/renkubasic`, um direkt aus einem Terminal gestartet zu
  werden; das `\#` muss das erste Zeichen sein.

---------------------------------------------------------------
  
[Zurück zum Inhalt](./index.html)


