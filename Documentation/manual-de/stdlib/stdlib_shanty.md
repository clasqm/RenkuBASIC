# Shanty-Unterprogramme

**Zeigen verschiedene grafische Widgets und holen Informationen vom Benutzer.**

Diese Unterprogramme brauchen das Dienstprogramm *shanty*. Es ist nicht Teil der
Standardinstallation von RenkuOS und muss mit dem Befehl
``pkgman install shanty`` installiert oder als Abhängigkeit im ``.PackageInfo.``
Ihrer Anwendung angegeben werden.
Diese Routinen prüfen NICHT, ob *shanty* verfügbar ist.

Für diese Bibliothek setzen Sie diese Befehle früh in Ihren Code:

`import stdlib_core`  
`import stdlib_shanty`

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](../index.html)

---------------------------------------------------------------

## ShantyCalendar$()
Wählt ein Datum in einem Kalender-Widget

**Verwendung**: `a$ = ShantyCalendar$(Title$,Text$, year$, month$, day$)`

- `Title$`: Text in der Titelleiste
- `Text$`: Text im Widget
- `year$`: Standardjahr, z. B. "1960"
- `month$`: Standardmonat, z. B. "2" oder "02"
- `day$`: Standardtag, z. B. "11"

Alle können als leere Zeichenketten angegeben werden; dann werden eingebaute
Standardwerte verwendet. Das Startdatum ist standardmäßig heute

Gibt das gewählte Datum im amerikanischen Format MM/DD/YY zurück  
`--date-format` scheint defekt zu sein

**Beispiel**

```
#!  renkubasic
import stdlib_shanty: clear screen
print ShantyCalendar$ ("Date selector", "Pick a date", "1960", "2", "11")
```

![](imgs/shanty_date.png)

## ShantyColor$()

Zeigt einen Farbwähler

**Verwendung**: `a$ = ShantyColor$(Title$)`

- `Title$`: Text in der Titelleiste (darf eine leere Zeichenkette sein)

Gibt eine Hexadezimalzeichenkette mit dem gewählten Farbcode zurück

**Beispiel**: `Print ShantyColor$("Pick a colour")`

## ShantyError()

Erzeugt einen Dialog mit einem „Error“-Symbol und einer einzigen Schaltfläche

**Verwendung**: `ShantyError (Text$)`

- Text$:	Text im Dialog

**Beispiel**: `ShantyError ("This is an example of a Shanty error box\nNote how we can break it up with a LF")`

![](imgs/shanty_error.png)

## ShantyInfo()

Erzeugt einen Dialog mit einem „info“-Symbol und einer einzigen Schaltfläche

**Verwendung**: `ShantyInfo (Text$)`

- Text$:	Text im Dialog

**Beispiel**: `ShantyInfo ("This is an example of a Shanty info box\nNote how we can break it up with a LF")`

![](imgs/shanty_info.png)

## ShantyNotify()

Zeigt eine Benachrichtigung in der linken unteren Ecke

**BENUTZEN SIE DIES ERST, WENN SHANTY REPARIERT IST**

Nebenbei: In Boxer funktioniert es einwandfrei

**Verwendung**: `ShantyNotify(Title$, Text$)`

DOCU - `Title$`: Text in der Titelleiste
DOCU - `Text$`: Text im Widget

## ShantyOpenFile$()

Öffnet das Dateifenster von Shanty im Modus Datei öffnen. Nur ein Eintrag kann
gewählt werden.

**Verwendung**: `a$ = ShantyOpenFile$(Title$)`

- `Title$` - Der Text im Titeltab.

**Ergebnis**: Der Name der gewählten Datei als Zeichenkette

**Beispiel**:

```
#!  renkubasic
import stdlib_core: import stdlib_shanty:clear screen
FTitle$ = "Pick a file"
print ShantyOpenFile$(FTitle$)
```

![](imgs/shanty_openfile.png)

## ShantyOpenFolder$()

Öffnet das Dateifenster von Shanty im Modus Verzeichnis öffnen. Nur ein Eintrag
kann gewählt werden.

**Verwendung**: `a$ = ShantyOpenFolder$(Title$)`

- `Title$` - Der Text im Titeltab.

**Ergebnis**: Der Name des gewählten Verzeichnisses als Zeichenkette

**Beispiel**:

```
#!  renkubasic
import stdlib_core: import stdlib_shanty:clear screen
DTitle$ = "Pick a folder"
print ShantyOpenFolder$(DTitle$)
```

![](imgs/shanty_openfolder.png)

## ShantyQuestion()

Zeigt einen Meldungsdialog mit zwei Schaltflächen

**Verwendung**: `a= ShantyQuestion(text$, yes$, no$)`

- `text$`: Der anzuzeigende Text
- `yes$`: Der Text auf der Yes/OK-Schaltfläche (Standard: Yes)
- `no$`: Der Text auf der No/Cancel-Schaltfläche (Standard: No)

**Ergebnis**: 1 für Ja, 0 für Nein

**Beispiel:**

```
import stdlib_shanty: clear screen
print ShantyQuestion("Is this a question?", "Yes", "No")
```
![](imgs/shanty_question.png)

## ShantySaveFile$()

Öffnet das Dateifenster von Shanty im Modus Datei speichern. Nur ein Eintrag kann
gewählt werden.

**Verwendung**: `a$ = ShantySaveFile$(Title$, DefName$)`

- `Title$` - Der Text im Titeltab.
- `DefName$` - Vorgegebener Dateiname, der eingetragen wird.

**Ergebnis**: Der Name der gewählten Datei als Zeichenkette

**Beispiel**:

```
#!  renkubasic
import stdlib_core: import stdlib_shanty:clear screen
FTitle$ = "Save a file"
print ShantySaveFile$(FTitle$, "test.txt")
```

![](imgs/shanty_savefile.png)

## ShantySaveFolder$()

Öffnet das Dateifenster von Shanty im Modus Verzeichnis speichern. Nur ein
Eintrag kann gewählt werden.

**Verwendung**: `a$ = ShantySaveFolder$(Title$, DefName$)`

- `Title$` - Der Text im Titeltab.
- `DefName$` - Vorgegebener Dateiname, der eingetragen wird.

**Ergebnis**: Der Name des gewählten Verzeichnisses als Zeichenkette

**Beispiel**:

```
#!  renkubasic
import stdlib_core: import stdlib_shanty:clear screen
DTitle$ = "Create a folder"
print ShantySaveFolder$(DTitle$, "testing")
```

![](imgs/shanty_savefolder.png)

## ShantyScale10()

Zeigt ein Widget mit einer Schiebeskala von 0 bis 10

**Verwendung**: a= ShantyScale10(text$)

- `text$`: Der Text im Widget (Standard: Adjust the scale value)

**Ergebnis**: Der gewählte Wert als Zahlenvariable

Hinweis: Cancel drücken ergibt 0

## ShantyScale100()

Zeigt ein Widget mit einer Schiebeskala von 0 bis 100

**Verwendung**: a= ShantyScale100(text$)

**Ergebnis**: Der gewählte Wert als Zahlenvariable

- `text$`: Der Text im Widget (Standard: Adjust the scale value)

Hinweis: Cancel drücken ergibt 0

## ShantyTextInfo()

Zeigt eine Textdatei. Nicht bearbeitbar, gedacht für Hilfedateien und Ähnliches

**Verwendung**: `ShantyTextInfo(FileName$, Title$)`

- `FileName$`: Die Datei, die gezeigt wird
- `Title$`: Der Text in der Titelleiste

**Beispiel**

```
#!  renkubasic
import stdlib_shanty
ShantyTextInfo ("stdlib_shanty.yab", "An Example")
```

![](imgs/shanty_textinfo.png)

## ShantyTextInfo$()

Zeigt eine Textdatei. Wie ShantyTextInfo(), aber bearbeitbar.

**Ergebnis**: der bearbeitete Text als Zeichenkette.

**Verwendung**: `a$ = ShantyTextInfo(FileName$, Title$)`

- `FileName$`: Die Datei, die bearbeitet wird
- `Title$`: Der Text in der Titelleiste

## ShantyTextInput$()

Zeigt ein Widget, in dem der Benutzer eine Zeile Text eingeben kann

**Verwendung**: `a$ = ShantyTextInput$(Title$, Text$, DefaultText$, hide)`

- `Title$`: Text in der Titelleiste
- `Text$`: Text im Widget
- `DefaultText$`: Text, der am Anfang im Eingabefeld steht
- `Hide`: 1 zum Verstecken der Eingabe, sonst 0

Alle können als leere Zeichenketten angegeben werden; dann werden eingebaute
Standardwerte verwendet.

**Beispiel 1**:

```
#!  renkubasic
import stdlib_shanty: clear screen
print ShantyTextInput$("Text Input Widget", "This is a test of the shanty text input box", "some text")
```

![](imgs/shanty_textinput1.png)

**Beispiel 2**:

```
#!  renkubasic
import stdlib_shanty: clear screen
print ShantyTextInput$("Text Input Widget", "Enter a password", "", 1)
```

![](imgs/shanty_textinput2.png)

## ShantyWarning()

Erzeugt einen Dialog mit einem „Warning“-Symbol und einer einzigen Schaltfläche

**Verwendung**: `ShantyWarning (Text$)`

- Text$:	Text im Dialog

**Beispiel**: `ShantyWarning ("This is an example of a Shanty warning box\nNote how we can break it up with a LF")`

![](imgs/shanty_warning.png)


---------------------------------------------------------------

[Zurück zum Inhalt](../index.html)

