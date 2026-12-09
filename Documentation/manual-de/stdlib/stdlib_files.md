# Dateibezogene Unterprogramme

**Unterprogramme, die Informationen über Dateien holen oder sie bearbeiten.**

Denken Sie daran: Wenn auch nur die geringste Chance besteht, dass Ihr Dateiname
Leerzeichen enthält, sollten Sie ihn in Anführungszeichen setzen, z. B.
`a$ = chr$(34) + "/boot/home/Desktop/New text file" + chr$(34)`.

Für diese Bibliothek setzen Sie diesen Befehl früh in Ihren Code:  
`import stdlib_files`

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](../index.html)

---------------------------------------------------------------

## BaseName$()

Gibt einen Dateinamen ohne führende Verzeichnisteile zurück.

**Verwendung:** `a$ = BaseName(filename$)`

**Beispiel**

```
import stdlib_files:clear screen
print BaseName$("/boot/home/Nextcloud/RenkuBASIC/data/RenkuBASIC/libs/stdlib_files.yab")
```

## ByteCount()

Gibt eine Zahl mit der Anzahl der Bytes in einer Datei zurück

**Verwendung**: `a = ByteCount(File$)`

## CharCount()

Gibt eine Zahl mit der Anzahl der Zeichen in einer Datei zurück

**Verwendung**: `a = CharCount(File$)`

## DirectoryExists()

Prüft, ob ein Verzeichnis existiert.

**Verwendung**: DirectoryExists(File$)

Ergebnis: 1 für ja, 0 für nein

## ExecutableFileExists()

Prüft, ob eine ausführbare Datei existiert.

**Verwendung**: ExecutableFileExists(File$)

Ergebnis: 1 für ja, 0 für nein

## FileExists()

Prüft, ob eine Datei existiert.

**Verwendung**: FileExists(File$)

Ergebnis: 1 für ja, 0 für nein

## Killfile()

Löscht eine Datei

**Verwendung**: KillFile(filename$)

Nein, ich mache keine Version zum Löschen vieler Dateien. Die Möglichkeit von
Leerzeichen in den Dateinamen ist zu viel Aufwand. Versuchen Sie eine
FOR...NEXT-Schleife.

## LineCount()

Gibt eine Zahl mit der Anzahl der Zeilen in einer Datei zurück

**Verwendung**: `a = LineCount(File$)`

## MakeFileExecutable()
Macht eine Datei ausführbar

**Verwendung**: `MakeFileExecutable(File$)`

## MakeFileReadable()
Macht eine Datei lesbar

**Verwendung**: `MakeFileReadable(File$)`

## MakeFileWritable()
Macht eine Datei schreibbar

**Verwendung**: `MakeFileWritable(File$)`

## MakeFileUnUnExecutable()
Macht eine Datei nicht ausführbar

**Verwendung**: `MakeFileUnUnExecutable(File$)`

## MakeFileUnUnReadable()
Macht eine Datei nicht lesbar

**Verwendung**: `MakeFileUnUnReadable(File$)`

## MakeFileUnUnWritable()
Macht eine Datei nicht schreibbar

**Verwendung**: `MakeFileUnUnWritable(File$)`

## RemoveExtension$()

Entfernt die Erweiterung einer Datei

Das kann als erster Schritt nützlich sein, wenn Sie die Erweiterung einer Datei
ändern wollen, auch wenn Sie nicht wissen, welche sie hat.

Punktdateien (Dateien, die mit einem Punkt beginnen, meist für Konfiguration und
Einstellungen) und Dateien ohne Punkt im Namen werden NICHT geändert, weil Sie in
beiden Fällen eine leere Zeichenkette bekämen.

Beachten Sie, dass diese Routine die Datei nicht wirklich umbenennt: Das tut Ihr
Code. Sie gibt Ihnen einfach den Dateinamen ohne die Erweiterung.

**Verwendung** `a$ = RemoveExtension$(filename$)`

**Ergebnis:** `filename$` ohne die Erweiterung.

**Beispiel**

```
import stdlib_files:clear screen
print RemoveExtension$("stdlib_files.yab")
print RemoveExtension$("stdlib_files.yab") + ".bas"
print RemoveExtension$("/boot/home/RenkuBASIC/data/RenkuBASIC/libs/stdlib_files.yab")
```

## SymlinkExists()

Prüft, ob ein symbolischer Link existiert.

**Verwendung**: SymlinkExists(File$)

Ergebnis: 1 für ja, 0 für nein

## WordCount()

Gibt eine Zahl mit der Anzahl der Wörter in einer Datei zurück

**Verwendung**: `a = WordCount(File$)`


---------------------------------------------------------------

[Zurück zum Inhalt](../index.html)

