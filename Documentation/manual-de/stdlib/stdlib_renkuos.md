# RenkuOS-Unterprogramme

**Nutzen Dienstprogramme, die mit einer Standardinstallation von RenkuOS
geliefert werden.**

Beachten Sie, dass das zwischen RenkuOS-Versionen variiert und Routinen zwischen
`stdlib_renkuos` und `stdlib_repo` verschoben werden können, um dieser Bewegung
zu folgen. Außerdem gibt es Überschneidungen zwischen dieser Bibliothek und
`stdlib_core`. Diese Routinen sind eher GUI-bezogen und RenkuOS-spezifisch,
während `stdlib_core` eher systembezogen ist. Die Lage bleibt fließend, und
Routinen können in den frühen Phasen der Entwicklung von RenkuBASIC zwischen
diesen Bibliotheken wandern.

Für diese Bibliothek setzen Sie diese Befehle früh in Ihren Code:  
`import stdlib_core`  
`import stdlib_renkuos`

------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](../index.html)

---------------------------------------------------------------
DOCU ## Attribute

### AddAttr()

Fügt einer Datei ein erweitertes Attribut hinzu.

Funktioniert nur für Zeichenkettenattribute: Wenn Sie eine andere Art von
Attribut hinzufügen wollen, müssen Sie aus diesem ein eigenes Unterprogramm
ableiten.

**Verwendung**: `AddAttr (attr$,value$, file$)`

### ListAttr$()

Holt alle Attribute einer Datei in einer einzigen durch LF getrennten
Zeichenkette

**Verwendung**: `ListAttr$(File$)`

### RmAttr()

Entfernt ein erweitertes Attribut aus einer Datei

Funktioniert nur für Zeichenkettenattribute: Wenn Sie eine andere Art von
Attribut entfernen wollen, müssen Sie aus diesem ein eigenes Unterprogramm
ableiten.

**Verwendung**: `RmAttr (attr$, file$)`

## BePDF

### OpenBePDF(), OPENBEPDF(), openbepdf()

Öffnet den BePDF-Dokumentbetrachter.

### OpenBePDFWithFile(a$)

Öffnet den BePDF-Dokumentbetrachter mit einer geladenen Datei.

## Depot

Zugriff auf das Paketsystem von RenkuOS, sowohl die grafische Anwendung als auch
das Kommandozeilenprogramm

### InstallPackage()

Installiert ein bestimmtes Paket mit allen seinen Abhängigkeiten

**Verwendung**: `InstallPackage(pkgname$)`

### OpenRenkuOSDepot()

Öffnet die grafische Anwendung RenkuOSDepot

**Verwendung**: `OpenRenkuOSDepot()`


### OpenSoftwareUpdater()

Öffnet die grafische Anwendung SoftwareUpdater

**Verwendung**: `OpenSoftwareUpdater()`

### UpdatePackages()

Aktualisiert das ganze System ohne Grafik.

**Verwendung**: UpdatePackages()

## Desklink

### DesklinkAdd()

Fügt vorübergehend einen Link zu einem Programm oder einer Datei in die
Deskbar-Leiste ein.

Der Link bleibt in der Deskbar-Leiste, bis Sie den Computer neu starten oder ihn
mit `DesklinkRemove()` entfernen.

**Verwendung**: `DesklinkAdd(filename$")`

- `filename$`: Der vollständige Pfad zur Datei oder zum Programm, das Sie in die Deskbar legen wollen

**Beispiel**: `DesklinkAdd ("/boot/home/Nextcloud/RenkuBASIC/documentation/packages/RenkuBASIC/TODO")`

### DesklinkRemove()

Entfernt einen Eintrag aus der Deskbar-Leiste.

**Verwendung**: DesklinkRemove(text$)

Das entfernt den Eintrag der Deskbar-Leiste, dessen Name `text$` entspricht.
Geben Sie hier nicht den vollständigen Pfad an.

Wenn Sie das Beispiel oben verwenden,  
`DesklinkAdd ("/boot/home/Nextcloud/RenkuBASIC/documentation/packages/RenkuBASIC/TODO")`  
dann können Sie diesen Eintrag mit  
`DesklinkRemove("TODO")` entfernen.

Führen Sie `desklink --list` im Terminal aus, um die aktuelle Liste der Einträge
zu sehen.

## Expander

## OpenExpander()

DIESE FUNKTION IST VERALTET
Verwenden Sie stattdessen den eingebauten Befehl EXPANDER.

## OpenExpanderWithFile(a$)

DIESE FUNKTION IST VERALTET
Verwenden Sie stattdessen den eingebauten Befehl EXPANDER.

## Icon-O-Matic

### OpenIconOMatic()

Öffnet das Vektorzeichenprogramm Icon-O-matic.

### OpenIconOMaticWithFile(a$)

Öffnet das Vektorzeichenprogramm Icon-O-matic mit einer geladenen Datei.

## Nano

## OpenNano()

DIESE FUNKTION IST VERALTET
Verwenden Sie stattdessen den eingebauten Befehl NANO.

## OpenNanoNewTerm()

DIESE FUNKTION IST VERALTET
Verwenden Sie stattdessen den eingebauten Befehl NANO.

## OpenNanoWithFile(a$)

DIESE FUNKTION IST VERALTET
Verwenden Sie stattdessen den eingebauten Befehl NANO.

## OpenNanoNewTermWithFile(a$)

DIESE FUNKTION IST VERALTET
Verwenden Sie stattdessen den eingebauten Befehl NANO.

## Notify()

DIESE FUNKTION IST VERALTET
Verwenden Sie stattdessen den eingebauten Befehl NOTIFY.

## Pe

### OpenPe()

Öffnet den Texteditor Pe.

### OpenPeWithFile(a$)

Öffnet den Texteditor Pe mit einer geladenen Datei.

## PlayAudio

### PlayAudio()

Spielt jede Audiodatei ab, die MediaPlayer verarbeiten kann

Blockiert Ihr Programm bis zum Ende.

**Verwendung**: PlayAudio (File$)

### PlayAudioAnd()

Spielt jede Audiodatei ab, die MediaPlayer verarbeiten kann, aber in einem
getrennten Prozess, damit der Rest Ihres Programms weiterläuft.

Am besten geeignet für die kleinen Piepser und Bongs eines Programms.

**Verwendung**: PlayAudioAnd (File$)

## ScreenBlanker()

Aktiviert sofort den aktuell gewählten Bildschirmschoner von RenkuOS. Das
betrifft den ganzen Bildschirm, nicht nur das Terminal. Es kann eine Sekunde
dauern, bis die Kontrolle zurückkehrt

## Screenshot

Routinen für Bildschirmfotos

### ScreenshotToClipboard()

Macht ein Bildschirmfoto des aktuellen Fensters (einschließlich Rahmen, aber ohne
Mauszeiger) und legt es im PNG-Format in die Zwischenablage.

Warnung: Wenn Sie das Ergebnis in ein Grafikprogramm einfügen wollen, beachten
Sie, dass native Lösungen wie ArtPaint das besser verarbeiten als fremde wie
GIMP.

**Verwendung**: `ScreenshotToClipboard()`

**Beispiel**

```
import stdlib_core: import stdlib_renkuos: clear screen
ScreenshotToClipboard()
```

### ScreenshotToDisk()

Macht ein Bildschirmfoto des aktuellen Fensters (einschließlich Rahmen, aber ohne
Mauszeiger) und speichert es im PPM-Format auf der Platte.

**Verwendung**: ScreenshotToDisk(path_to_ppm_file$)

Wenn kein Pfad angegeben wird, wird die Datei als
`/boot/home/Desktop/RenkuBASIC_screenshot.ppm` gespeichert.

**Warum PPM?**

PPM ist heutzutage ein etwas obskures Format, hat aber den Vorteil, eine reine
ASCII-Darstellung der Grafik zu sein. (Sie müssen vielleicht die Einstellungen in
den DataTranslations-Einstellungen anpassen.) Ich verstecke PPM-Grafiken gern in
DATA-Anweisungen, was mit keinem anderen Format geht.

**Beispiel**

```
import stdlib_core: import stdlib_renkuos: clear screen
ScreenshotToDisk("")
```

## SetVolume()

Stellt die Systemlautstärke ein oder schaltet sie stumm

**Verwendung**: `SetVolume(vol$)`

vol$ kann eines von diesen sein

- `m`: stumm
- `u`: wieder laut
- `t`: Stummschaltung umschalten
- `i`: um 3 dB erhöhen
- `d`: um 3 dB verringern

**Beispiel:** `SetVolume ("m")`

## StyledEdit

### OpenStyledEdit()

Öffnet den Texteditor StyledEdit.

### OpenStyledEditWithFile(f$)

Öffnet den Texteditor StyledEdit mit einer geladenen Datei.


---------------------------------------------------------------

[Zurück zum Inhalt](../index.html)

