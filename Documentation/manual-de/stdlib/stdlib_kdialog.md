# Kdialog-Unterprogramme

**Zeigen verschiedene grafische Widgets und holen Informationen vom Benutzer.**

Diese Unterprogramme brauchen das Dienstprogramm *kdialog*. Es ist nicht Teil der
Standardinstallation von RenkuOS und muss mit dem Befehl
`pkgman install kdialog` oder `pkgman install kdialog_kf6` installiert werden, je
nachdem, wie Ihre KDE-Anwendungen eingerichtet sind, oder als Abhängigkeit im
`.PackageInfo.` Ihrer Anwendung angegeben werden.
Diese Unterprogramme prüfen NICHT, ob *kdialog* verfügbar ist.

KDE-Dialoge erscheinen auf ALLEN Arbeitsflächen. Wenn Ihnen das nicht gefällt,
sehen Sie sich lieber andere Bibliotheken an.


Für diese Bibliothek setzen Sie diesen Befehl früh in Ihren Code:  
`import stdlib_kdialog`

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](../index.html)

---------------------------------------------------------------

## KdlgErrorBox()

Die einfache Meldungsbox von kdialog mit einem STOP-Symbol

**Verwendung**: `KdlgErrorBox(Title$, Text$)`
- Title$ Wird im Tab des Widgets angezeigt. Darf eine leere Zeichenkette sein.
Text$ Wird im Körper des Widgets angezeigt

Gibt nichts zurück

**Beispiel**: `KdlgErrorBox("Test1", "This is a test of the kdialog\nerror function in RenkuBASIC.")`

![](imgs/kdialog_errorbox.png)

## KdlgImgBox()

Zeigt eine Bilddatei in einem Widget

**Verwendung**: `KdlgImgBox (Title$, Picture$)`

- Title$  Wird im Tab des Widgets angezeigt. Darf eine leere Zeichenkette sein.
- Picture$  Wird im Körper des Widgets angezeigt. Sie müssen den vollständigen
Pfad angeben. Erweiterungen sind auch nötig. Getestet mit PNG und JPG. Denken
Sie daran, dass das die Bildübersetzung von KDE ist, nicht die native von
RenkuOS. Treiben Sie es nicht mit seltsamen Bildformaten.

Verkleinern Sie Ihre Bilder, bevor Sie sie zeigen! Das ist eine einfache Routine,
die Ihr Bild Pixel für Pixel zeigt.

Gibt nichts zurück

**Beispiel**: KdlgImgBox ("This is a test", "/boot/home/Desktop/Documents/Images/CAM_1528.png")

![](imgs/kdialog_imgbox.png)

## KdlgMsgBox()

Die einfache Meldungsbox von kdialog mit einem INFO-Symbol

Verwendung: `KdlgMsgBox(Title$, Text$)`
- Title$ Wird im Tab des Widgets angezeigt. Darf eine leere Zeichenkette sein.
Text$ Wird im Körper des Widgets angezeigt

Gibt nichts zurück

**Beispiel**: `KdlgMsgBox("Test1", "This is a test of the kdialog\nmsgbox function in RenkuBASIC.")`

## KdlgNotify()

Erzeugt eine kurzlebige Meldungsbox OBEN LINKS auf dem Bildschirm, für eine
begrenzte Zeit oder bis zum Klick.

**Verwendung**: `KdlgNotify (Text$, duration)`

- `Text$` -  Wird im Körper des Widgets angezeigt
- `duration` - Sekunden, die das Widget bleibt, 0 für bleiben bis zum Klick.

**Beispiel 1**: `KdlgNotify("This is a test", 5)`  
**Beispiel 2**: `KdlgNotify("This is a test", 0)`

## KdlgSorrryBox()

Die einfache Meldungsbox von kdialog mit einem WARNING-Symbol

Verwendung: `KdlgSorrryBox(Title$, Text$)`
- Title$ Wird im Tab des Widgets angezeigt. Darf eine leere Zeichenkette sein.
Text$ Wird im Körper des Widgets angezeigt

Gibt nichts zurück

**Beispiel**: `KdlgSorrryBox("Test1", "This is a test of the kdialog\nsorrry function in RenkuBASIC.")`

## KdlgTextBox()

Zeigt eine Textdatei in einem Widget

**Verwendung**: `KdlgTextBox (Title$, Textfile$)`

- **Title$** - Wird im Tab des Widgets angezeigt. Darf eine leere Zeichenkette sein.
- **Textfile$** - Datei, die im Widget angezeigt wird

**Beispiel**: `KdlgTextBox ("Programming Inception", "stdlib_kdialog.yab"))`

![](imgs/kdialog_textbox.png)

## KdlgWarningYesNo()

Zeigt ein Widget mit einer Frage und den Schaltflächen Yes und No. Wie
KdlgYesNo(), aber mit einem anderen Symbol

**Verwendung:** `KdlgWarningYesNo(text$, title$, yes$, no$)`

- `text$`: Die eigentliche Frage im Widget. Pflicht
- `title$`: Der Text im Titeltab (Standard: Kdialog)
- `yes$`: Der Text auf der Yes-Schaltfläche (Standard: Yes)
- `no$`: Der Text auf der No-Schaltfläche (Standard: No)

**Ergebnis:** 1 für ja, 0 für nein

## KdlgYesNo()

Zeigt ein Widget mit einer Frage und den Schaltflächen Yes und No

**Verwendung:** `KdlgYesNo(text$, title$, yes$, no$)`

- `text$`: Die eigentliche Frage im Widget. Pflicht
- `title$`: Der Text im Titeltab (Standard: Kdialog)
- `yes$`: Der Text auf der Yes-Schaltfläche (Standard: Yes)
- `no$`: Der Text auf der No-Schaltfläche (Standard: No)

**Ergebnis:** 1 für ja, 0 für nein

**Beispiel**

```
import stdlib_core: import stdlib_kdialog: clear screen
if KdlgYesNo("Do you speak English?", "", "", "") then
    Print "All right!"
else
    Print "Oh well, let's try the next one on the list."
endif
```

![](imgs/kdialog_yesno.png)

Aber wie würde jemand antworten, der kein Englisch spricht? Machen wir es etwas
benutzerfreundlicher (und lustiger!):

```
import stdlib_core: import stdlib_kdialog: clear screen
if KdlgYesNo("Do you speak English?", "Language check", "Of Course!!", "?????") then
    Print "All right!"
else
    Print "Oh well, let's try the next one on the list."
endif
```

![](imgs/kdialog_yesno1.png)


---------------------------------------------------------------

[Zurück zum Inhalt](../index.html)

