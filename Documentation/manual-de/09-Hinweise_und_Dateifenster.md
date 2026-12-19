# 9\. Hinweise und Dateifenster

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](./index.html)

---------------------------------------------------------------


Zwei Befehle setzen ein Standardfenster von RenkuOS auf den Bildschirm, ohne
eigene Fensterverwaltung: `alert` und `filepanel`.

## alert

`alert text$, button$, type$` zeigt eine Meldung mit einer Schaltfläche und
wartet, bis sie geschlossen wird. Der Typ wählt das Symbol links: `"none"`,
`"info"`, `"idea"`, `"warning"` oder `"stop"`.

```basic
alert "All your base are belong to us.", "Ok", "warning"
```
Die zweite Form zeigt bis zu drei Schaltflächen und gibt die Nummer der
gedrückten Schaltfläche zurück, von links gezählt. Übergeben Sie `""` für eine
Schaltfläche, die nicht erscheinen soll; die rechte Schaltfläche hat immer den
Fokus.

```basic
choice = alert "Save before quitting?", "Save", "Discard", "Cancel", "info"
print "You chose button ", choice
```
![alert](../manual-images/9.0.png)

Verwenden Sie `warning` und `stop` für Dinge, die schiefgehen können und schon
schiefgegangen sind, legen Sie die harmlose Wahl (Cancel) auf die rechte
Schaltfläche mit Fokus, und schreiben Sie ganze Sätze mit kurzen, groß
geschriebenen Schaltflächenbeschriftungen.

## filepanel

`filepanel mode$, title$, directory$` öffnet die Standard-Dateiauswahl von
RenkuOS und gibt den gewählten Pfad zurück, oder `""`, wenn der Benutzer
abgebrochen hat. Sie öffnet, liest oder speichert selbst nichts.

Der Modus entscheidet, was gewählt werden kann:


|Modus                     |Erlaubt                                                                  |
|---|---|
|`"load-file"`            |Auswahl einer Datei                                                      |
|`"load-directory"`       |Auswahl eines Verzeichnisses                                             |
|`"load-file-and-directory"`|Auswahl von beidem                                                      |
|`"save-file"`            |Auswahl einer vorhandenen Datei oder Eingabe eines neuen Namens (fragt vor dem Überschreiben)|

Das dritte Argument ist das Verzeichnis, in dem das Fenster beginnt; ein
ungültiges Verzeichnis fällt auf `/boot/home` zurück. Für `"save-file"` darf ein
viertes Argument einen vorgeschlagenen Dateinamen geben, und für die Lade-Modi
ist ein leeres viertes Argument nötig, damit die Lokalisierung funktioniert.

```basic
file$ = filepanel "load-file", "Open File", "/boot/home", ""
if (file$ <> "") print "You chose ", file$
file$ = filepanel "save-file", "Save File", "/boot/home", "untitled.txt"
```
![filepanel](../manual-images/9.1.png)

Die Aufrufe blockieren, bis der Benutzer fertig ist. Legen Sie sie in die
Nachrichtenschleife eines Fensters, wo ein Tastendruck die Datei anfordert:

```basic
window open 100,100 to 300,200, "Panel", "Panel"
button 10,10 to 190,30, "Open", "Open a file...", "Panel"
while (not quitting)
    if (instr(message$, "Open")) file$ = filepanel "load-file", "Open", "", ""
    if (instr(message$, "_QuitRequested")) quitting = true
wend
```

## notify

`notify text$` sendet eine Benachrichtigung über den Benachrichtigungsdienst von
RenkuOS. Benachrichtigungen verschwinden nach zehn Sekunden oder wenn man
darauf klickt. Ohne Text, oder wenn die Benachrichtigung nicht gesendet werden
konnte, gibt `notify` 1 zurück; bei Erfolg gibt es 0 zurück. Sowohl
`notify "..."` als auch `x = notify "..."` sind gültig.

```basic
x = notify "The download has finished."
```
---------------------------------------------------------------

[Zurück zum Inhalt](./index.html)


