# Dialog-Unterprogramme

**Zeigen verschiedene textbasierte Widgets und holen Informationen vom Benutzer.**

Diese Unterprogramme brauchen das Dienstprogramm *dialog*. Es ist nicht Teil der
Standardinstallation von RenkuOS und muss mit dem Befehl
`pkgman install dialog` installiert oder als Abhängigkeit im `.PackageInfo.`
Ihrer Anwendung angegeben werden.
Die Unterprogramme prüfen NICHT, ob `dialog` verfügbar ist.

Leider hat die RenkuOS-Version von dialog einen Fehler, der eine schwarze Linie
kurz nach dem Zeichnen des Widgets erzeugt, und manchmal auch eine zusätzliche
weiße Linie. Der einzige Ausweg ist, das ganze Widget bildschirmfüllend zu
machen, was nicht bei allen funktioniert. Wenn Sie damit leben können, ist
`dialog` der schnellste Satz von Widgets (außer denen in `stdlib_native`, kleiner
Hinweis, Augenzwinkern).

Wenn Sie die Farben der `dialog`-Widgets ändern wollen, müssen Sie eine eigene
`dialogrc`-Datei schreiben.

Dialog-Widgets kennen die Maus!

Unterprogramme in `RenkuBASIC` unterscheiden Groß- und Kleinschreibung, aber diese
Bibliothek akzeptiert NAMEOFSUBROUTINE, nameofsubroutine oder NameOfSubroutine.
Die letzte Form, bekannt als CamelCase, ist die ursprüngliche und wird die
schnellste sein, die anderen beiden verweisen meist nur darauf. Diese Lage dauert
nur in dieser Einführungsphase - wenn wir `RenkuBASIC` 1.0 erreichen, wird die
Optimierung der Bibliotheken Vorrang haben und nur die CamelCase-Form überleben.

Für diese Bibliothek setzen Sie diese Befehle früh in Ihren Code:  
`import stdlib_core`  
`import stdlib_dialog`

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](../index.html)

---------------------------------------------------------------
## DialogClear()
Leert den Bildschirm auf die Standardfarben von `dialog`.

In vielen dieser Routinen schon enthalten, aber zweimal schadet nicht.

## DialogEditBox$()
Öffnet eine bildschirmfüllende Oberfläche zum Ansehen und Bearbeiten von Text

Gibt eine Zeichenkette mit dem bearbeiteten Text zurück (Benutzer drückte OK)
oder eine leere Zeichenkette (Benutzer brach ab).

*Verwendung*: `a$ = DialogEditBox$(FileToEdit$, Title$, editable)`

- `FileToEdit$` muss schon existieren, sonst gibt es einen Fehler.
- `Title$` darf eine leere Zeichenkette sein
- editable : 1 für ja, 0 für nein

**Beispiel**

```
#!  renkubasic
import stdlib_core: import stdlib_dialog: clear screen
a$ =  DialogEditBox$("testdialog.bas", "testing 1 2 3", 0)
```

![](imgs/dialog_editbox.png)

## DialogInfoBox()

Zeigt eine Meldung und beendet sofort.

**Verwendung**: `DialogInfoBox(text$)`

**Ergebnis**: nichts

## DialogInputBox$()

Zeigt eine Box mit einer Meldung und einem einzeiligen Bereich für eine Antwort.

**Verwendung**: `a$ = DialogInputBox$(text$, ok$, cancel$)`

- `text$`: Text, der im Widget stehen soll
- `ok$`: Text für die OK-Schaltfläche (Standard OK)
- `cancel$`: Text für die Cancel-Schaltfläche (Standard Cancel

**Beispiel**

```
import stdlib_core: import stdlib_dialog: clear screen
print DialogInputBox$("Write a line of text here.")
```

![](imgs/dialog_inputbox.png)

## DialogMsgBox()

Zeigt eine Meldungsbox

**Verwendung**: `DialogMsgBox(text$, ok$)`

- `text$`: Die Frage
- `ok$`: Beschriftung der OK-Schaltfläche (Standard "Yes")

**Beispiel**

```
import stdlib_core: import stdlib_dialog: clear screen
DialogMsgBox("Help, I am being kept prisoner in a dialog factory!", "So what?")
```

![](imgs/dialog_msgbox.png)

## DialogPasswordBox$()

Zeigt eine Box mit einer Meldung und einem einzeiligen Bereich für eine
verschleierte Antwort.

**Verwendung**: `a$ = DialogPasswordBox$(text$, ok$, cancel$)`

- `text$`: Text, der im Widget stehen soll
- `ok$`: Text für die OK-Schaltfläche (Standard OK)
- `cancel$`: Text für die Cancel-Schaltfläche (Standard Cancel

**Beispiel**

```
import stdlib_core: import stdlib_dialog: clear screen
print DialogPasswordBox$("Type your password (will not be displayed):")
```

![](imgs/dialog_passwordbox.png)

## DialogTailBox()

Zeigt die letzten zehn Zeilen einer Datei und verfolgt Änderungen an dieser Datei

Diese Routine zeigt die letzten zehn Zeilen einer Textdatei in einer Box, und
wenn Zeilen ans ENDE dieser Datei angehängt werden, zeigt sie die Änderungen.
Im Wesentlichen die `dialog`-Entsprechung des Befehls `tail -s`.

Kann nützlich sein, wenn Ihr Programm eine Protokolldatei führt oder andere
interne Fortschrittsinformationen erzeugt.

RenkuBASIC hat keine Entsprechung für `dialog --tailboxbg`, aber eine aus diesem
Code zu bauen sollte nicht zu schwer sein.

**Verwendung**: `DialogTailBox(filename$)`

**Beispiel**

```
import stdlib_core: import stdlib_dialog: clear screen
DialogTailBox("/boot/home/Desktop/readme.md")
```

![](imgs/dialog_tailbox.png)

## DialogTextBox()

Zeigt eine Box mit dem Inhalt einer Textdatei

**Verwendung**: `DialogTextBox(filename$)`

**Beispiel**

```
import stdlib_core: import stdlib_dialog: clear screen
DialogTextBox("/boot/home/Nextcloud/RenkuBASIC/data/RenkuBASIC/libs/stdlib_native.yab")
```

![](imgs/dialog_textbox.png)

## DialogYesNo()

Zeigt einen Dialog mit Text (meist einer Frage) und den Möglichkeiten, mit Ja
oder Nein zu antworten.

**Verwendung**: `a = DialogYesNo(text$, yes$, no$)`

- `text$`: Die Frage
- `yes$`: Beschriftung der Yes-Schaltfläche (Standard "Yes")
- `no$`: Beschriftung der No-Schaltfläche (Standard "No")

Der erste GROSSBUCHSTABE der Variablen yes$ und no$ wird die Tastenkürzel dieser
Schaltflächen, stellen Sie also sicher, dass sie verschieden sind.

**Ergebnis**: 1 für Ja, 0 für Nein

**Beispiel**:

```
#!  renkubasic
import stdlib_core: import stdlib_dialog: clear screen
print DialogYesNo("Will you help me escape from captivity in the dialog factory?", "Don't think so", "Yeah, OK")

```

![](imgs/dialog_yesno.png)


---------------------------------------------------------------

[Zurück zum Inhalt](../index.html)

