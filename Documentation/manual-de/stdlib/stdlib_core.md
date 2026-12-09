# Kern-Unterprogramme

**Systembezogene Unterprogramme**

Für diese Bibliothek setzen Sie diesen Befehl früh in Ihren Code:
`import stdlib_core`

Es gibt einige Überschneidungen zwischen dieser Bibliothek und `stdlib_renkuos`.
Diese Routinen sind eher systembezogen, während `stdlib_renkuos` eher
GUI-bezogen und RenkuOS-spezifisch ist. Die Lage bleibt fließend, und Routinen
können in den frühen Phasen der Entwicklung von RenkuBASIC zwischen diesen
Bibliotheken wandern.

Für diese Bibliothek setzen Sie diesen Befehl früh in Ihren Code:  
`import stdlib_core`  

----------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](../index.html)

---------------------------------------------------------------
## BrightnessDown()

Verringert die Bildschirmhelligkeit um 10 %

**Verwendung**: `BrightnessDown()`

## BrightnessMid()

Setzt die Bildschirmhelligkeit auf 50 %

**Verwendung**: `BrightnessMid()`

## BrightnessUp()

Erhöht die Bildschirmhelligkeit um 10 %

**Verwendung**: `BrightnessUp()`

## CatTextfile$()

Nimmt den Inhalt einer Textdatei und weist ihn einer Variablen zu

Eine Alternative zum OPEN einer Datei, zeilenweisem Lesen und dann CLOSE.

**Verwendung**: a$ = `CatTextfile$(filename$)`

## ClearKeyboard()
Leert den Tastaturpuffer, um versehentliche Tastendrücke zu vermeiden.
Angepasst von einer QuickBASIC-Routine von Matthew R. Usner

**Verwendung**: `ClearKeyboard()`

CLEAR SCREEN nötig

## DateISO$()

Gibt die Ausgabe des RenkuOS-Befehls `date` im ISO8601-Format zurück, das sich
vom nativen Format von RenkuBASIC unterscheidet.

Beachten Sie, dass dies die Zeit Ihrer **Hardware-Uhr** zurückgibt. Ist sie auf
GMT/UTC statt auf Ortszeit gestellt, bekommen Sie diese.

**Verwendung:** a$ = DateISO$()

**Beispiel**

```
import stdlib_core: clear screen
print date$
print DatePosix$()
print DateISO$()
inkey$
```

![](imgs/core_date.png)

## GetKey$()

Ersatz für INKEY$
INKEY$ funktioniert in der aktuellen Version von RenkuBASIC nicht. Es gibt eine
Unverträglichkeit zwischen der aktuellen Version von ncurses und yab-Code. Die
Untersuchung läuft, aber bis sie abgeschlossen ist, können Sie dies verwenden.
Erkennbare Tasten sind:
ABCDEFGHIJKLMNOPQRSTUVWXYZ abcdefghijklmnopqrstuvwxyz
1234567890 ~`!@#$%^&*()_+{}[]|\:";'<>,.?/
f1 .. f12 (kann auf manchen Tastaturen die Fn-Taste erfordern)
esc tab scrndown (auch PgDown) scrnup (auch PgUp) enter

**Verwendung**: `a$ = GetKey$(timeout)`

## GetLanguage$()

Holt die aktuelle Systemsprache, z. B. en, de, fr ... .

**Verwendung**: `a$ = GetLanguage()`

## DatePosix$(), DATEPOSIX$(), dateposix$()

Gibt die Standardausgabe des RenkuOS-Befehls `date` zurück, die ein anderes
Format hat als das native Format von RenkuBASIC.

**Verwendung:** a$ = DatePosix$()

**Beispiel:** siehe `DateISO$()` oben

## FindTempDir$()

Findet das TMP-Verzeichnis von RenkuOS (es wurde historisch mehrfach verschoben)

**Verwendung**: `a$ = FindTempDir$()`

Andere Standardverzeichnisse, die man durch Anpassen dieser Routine findet,
stehen hier:  
[file:///boot/system/documentation/BeBook/BDirectory.html#Constants_directory_which](file:///boot/system/documentation/BeBook/BDirectory.html#Constants_directory_which)  
oder  
[https://www.RenkuOS-os.org/legacy-docs/bebook/BDirectory.html#Constants_directory_which](https://www.RenkuOS-os.org/legacy-docs/bebook/BDirectory.html#Constants_directory_which)

## FreeFile()

Gibt den niedrigsten freien Dateihandle zurück

**Verwendung**: `handle = FreeFile() : open file.txt for writing as #handle`

## InCount()

Gibt zurück, wie oft eine Teilzeichenkette in einer Zeichenkette vorkommt.

Während `INSTR()` Ihnen sagt, ob (und wo) eine Teilzeichenkette zu finden ist,
sagt `InCount` Ihnen, wie oft sie zu finden ist.

**Verwendung**: `a = InCount(Searchthis$, LookForThis$)`

**Beispiel**: `print InCount("abracadabra", "bra")`

Angepasst von einer QuickBASIC-Routine von Matthew R. Usner

## InTerminal()

Stellt fest, ob Ihr Programm in einem Terminal läuft oder nicht

**Verwendung**: `a = InTerminal()`

Gibt 1 zurück, wenn es in einem Terminal läuft, sonst 0

Verwenden Sie dies **VOR** `CLEAR SCREEN`, um festzustellen, ob Ihr Programm in
einem Terminal läuft. `CLEAR SCREEN` bringt Ihr Programm zum Absturz, wenn es
ohne Terminal läuft.

## KillProgram()

Für unsere Zwecke beendet dies ein ganzes Programm, zum Beispiel MediaPlayer
oder WebPositive, und ALLE seine Fenster, obwohl der zugrunde liegende
kill-Befehl feiner arbeiten kann.

**Verwendung**: `KillProgram(Program$)`

## LaunchMe()

Öffnet jedes Programm auf Ihrem System, oder jede Datei in ihrem
Standardprogramm.

(Kann nicht OPEN heißen: RenkuBASIC verwendet das schon)

**Verwendung**: `LaunchMe(pathname$)`

**Beispiel**: `LaunchMe("/boot/system/apps/Otter-Browser/Otter-Browser")`

## LoremIpsum()

Gibt Fülltext aus. Hinweis: kein LF am Ende

**Verwendung**: `LoremIpsum()`

## LoremIpsum$()

Speichert Fülltext in einer Zeichenkettenvariablen

**Verwendung**: `a$ = LoremIpsum$()`

## MkTempDir$()
Erzeugt ein temporäres Verzeichnis mit dem Standardprogramm `mktemp` von RenkuOS
und gibt seinen Namen zurück.

Das temporäre Verzeichnis hat das Muster /tmp/tmp.XXXXXXXXXX, wobei XXXXXXXXXX
eine zufällige alphanumerische Folge ist.

**Verwendung**: `a$ = MkTempDir$()`

## MkTempFile$()
Erzeugt eine temporäre Datei mit dem Standardprogramm `mktemp` von RenkuOS und
gibt ihren Namen zurück.

Die temporäre Datei hat das Muster /tmp/tmp.XXXXXXXXXX, wobei XXXXXXXXXX eine
zufällige alphanumerische Folge ist.

**Verwendung**: `a$ = MkTempFile$()`

## MountAllVolumes()

Hängt alle einhängbaren Datenträger les- und schreibbar ein

**Verwendung**: `MountAllVolumes()`

## MountVolume()

Hängt einen angegebenen Datenträger les- und schreibbar ein

**Verwendung**: `MountVolume(vol$)`

## MountVolumeRO()

Hängt einen angegebenen Datenträger nur lesbar ein

**Verwendung**: `MountVolumeRO(vol$)`

## NetworkIsUp()

Pingt den DNS-Server von Google an, um zu sehen, ob Ihr Netzwerk funktioniert.

Es schlägt fehl, wenn Google ausgefallen ist, aber dann ist die Zivilisation
zusammengebrochen und Sie haben größere Probleme! Genießen Sie die Apokalypse.

Ist Ihr Netzwerk wirklich ausgefallen, kann dies Ihr Programm einige Sekunden
einfrieren.

**Verwendung**: `if NetworkIsUp() do something ...`

Gibt 1 zurück, wenn das Netzwerk funktioniert, sonst 0.
## ReadLink$()

Gibt den wirklichen Pfad eines symbolischen Links

**Verwendung**: `a$ = ReadLink$(link$)`

**Beispiel**

```
import stdlib_core: clear screen
print ReadLink$("/boot/system/lib/libamd.so.2")

Output is: /boot/system/lib/libamd.so.2.4.6
```
## ScreenMode$()

Holt die Bildschirmeigenschaften der aktuellen Arbeitsfläche von RenkuOS

**Verwendung**: `a$ = ScreenMode$()`

**Ergebnis**: eine Zeichenkette mit den folgenden Angaben, getrennt durch
Leerzeichen:

x-Abmessung y-Abmessung Farbtiefe Frequenz

Verwenden Sie TOKEN oder SPLIT, um das Stück zu holen, das Sie brauchen, dann VAL,
um es in einen Zahlenwert zu wandeln.

## SetType()
Setzt den MIME-Typ einer Datei

**Verwendung**: SetType (type$, file$)

## ShutDown()

Fährt den Computer herunter oder startet ihn neu

Zeigt einen Dialog zum Herunterfahren/Neustarten/Abbrechen

**Verwendung:** `ShutDown()`

## StripLF$()

Wenn eine Funktion oder ein Unterprogramm eine Zeichenkette mit einem
unerwünschten LF am Ende zurückgibt (sollte nicht passieren, aber ...), entfernt
dieses sie. Es prüft auch CR-Endungen, wenn Sie Daten aus DOS/Windows-Dateien
lesen. Das eingebaute STRIP (oder RSTRIP) tut das auch, aber vielleicht wollen
Sie die Leerzeichen und Tabulatoren behalten?

**Verwendung**:	`a$ = StripLF$(Other_Function)`  
oder  
`a$ = Other_Function(parameters)`  
`a$ = StripLF$(a$)`

Diese Routine wird in anderen Bibliotheken viel verwendet.

## SwitchToWorkspace()

Wechselt zur angegebenen Arbeitsfläche (0 bis 31, NICHT 1 bis 32)

**Verwendung**: `SwitchToWorkspace(space)`

Wenn Sie versuchen, zu einer Arbeitsfläche zu wechseln, die es nicht gibt, hat
das keine Wirkung.

## SysInfo$()

Holt Systeminformationen.

Holt Systeminformationen vom Programm `sysinfo`, in einer sehr großen durch LF
getrennten Zeichenkette.

**Verwendung**: a$ = SysInfo$()

## TermHeight()

Eine Alternative zu `peek("screenheight")`

Ich finde sie etwas zuverlässiger, besonders mit Konsole

**Verwendung**: `a = TermHeight()`

## TermSizeWarning()

Warnt den Benutzer, wenn die Terminalgröße zu klein ist.

Ein Terminal- oder Konsole-Fenster lässt sich auf wirklich lächerliche Größen
verkleinern. Einige Befehle in RenkuBASIC (besonders die „box“-Befehle in
`stdlib_native`) setzen ein Terminal von mindestens 80x25 voraus. Es geht nur um
vernünftige Standardwerte.

Diese Routine bittet den Benutzer, sein Terminal mindestens auf diese Größe zu
bringen, wenn Sie sie früh im Programm aufrufen (aber nach `clear screen`).

**Verwendung:** `TermSizeWarning()`

**Beispiel:**

```
import stdlib_core: clear screen
TermSizeWarning()
```

## TermWidth()

Eine Alternative zu `peek("screenwidth")`

Ich finde sie etwas zuverlässiger, besonders mit Konsole

**Verwendung**: `a = TermWidth()`

## UnmountVolume()

Hängt einen angegebenen Datenträger aus

**Verwendung**: `UnmountVolume(vol$)`

## Vmstat$()

Holt Systeminformationen.

Holt Systeminformationen vom Programm `vmstat`, in einer großen durch LF
getrennten Zeichenkette, in dieser Reihenfolge:

- maximaler Speicher
- freier Speicher
- benötigter Speicher
- Blockspeicher-Cache
- maximaler Auslagerungsspeicher
- freier Auslagerungsspeicher
- Seitenfehler

**Verwendung**: a$ = Vmstat$()

## Uname$()

Holt Systeminformationen.

Holt Systeminformationen vom Programm `uname`, in einer großen Zeichenkette, in
dieser Reihenfolge:

- Kernelname
- Netzwerkknotenname
- Kernel-Release
- Kernelversion
- Maschine
- Prozessor
- Betriebssystem

Auf meinem Rechner ergibt das:  
`RenkuOS shredder 1 hrev57937+129 Dec 10 2024 21:49 x86_64 x86_64 RenkuOS`

Etwas wiederholend, aber Sie können SPLIT oder TOKEN verwenden, um die Stücke zu
holen, die Sie wirklich brauchen.


---------------------------------------------------------------

[Zurück zum Inhalt](../index.html)

