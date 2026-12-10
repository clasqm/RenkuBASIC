# 10\. Fenster

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](./index.html)

---------------------------------------------------------------

Ein RenkuBASIC-Programm mit grafischer Oberfläche öffnet ein oder mehrere
Fenster, setzt Widgets und Zeichnungen hinein und liest dann Nachrichten in einer
Schleife.

## window open

`window open x1, y1 to x2, y2, id$, title$` öffnet ein Fenster an den
Bildschirmkoordinaten `(x1, y1)` mit der rechten unteren Ecke bei `(x2, y2)`.
`id$` benennt das Fenster für alle späteren Befehle; das Fenster ist auch eine
View und kann bemalt oder mit Widgets gefüllt werden. `title$` ist der Text im
Tab und darf leer sein.

```basic
window open 100, 100 to 400, 300, "Main", "My first window"
sleep 10
window close "Main"
```
![Mein erstes Fenster](../manual-images/10.0.png)

Nichts wird gezeigt, bis das Programm dem Fenster Gelegenheit zum Zeichnen gibt.
Ein Aufruf von `message$` tut das (siehe unten); ein `sleep`-Befehl wirkt auch.

Wenn ein Fenster beim Start viel zu zeichnen hat, können Sie es mit negativen
Koordinaten außerhalb des Bildschirms öffnen, es füllen und dann mit
`window set ..., "MoveTo", x, y` an seinen Platz schieben.

## window close

`window close id$` schließt ein Fenster und löscht alles darin: Widgets, Views
und Zeichnungen. Ihre IDs sind danach ungültig, und ihre Verwendung ist ein
Fehler, entfernen Sie sie also auch aus Ihrer Verwaltung.

```basic
window open 300, 300 to 500, 420, "Small", "Small"
window close "Small"
```
## window count

`window count` gibt die Anzahl der offenen Fenster Ihrer Anwendung zurück.

```basic
window open 100, 100 to 200, 200, "One", "One"
window open 300, 100 to 400, 200, "Two", "Two"
print window count
```
Gibt `2` aus.

## window get

`window get id$, option$` gibt eine Eigenschaft eines Fensters zurück. Die
Optionen sind:


|Option                           |Ergebnis                                |
|---|---|
|`"Position-X"`, `"Position-Y"`   |linke obere Ecke relativ zum Bildschirm|
|`"Width"`, `"Height"`            |aktuelle Größe                          |
|`"Minimum-Width"`, `"Minimum-Height"`|kleinste erlaubte Größe              |
|`"Maximum-Width"`, `"Maximum-Height"`|größte erlaubte Größe                |
|`"Exists"`                       |1, wenn das Fenster existiert, sonst 0  |
|`"Minimized-To-Deskbar"`         |1, wenn das Fenster minimiert ist       |

```basic
window open 100, 100 to 300, 300, "Main", "Main"
print window get "Main", "Width"
print window get "Main", "Exists"
```
## window set

`window set id$, option$`, mit optionalen Zahlen oder einem Wert, ändert, wie ein
Fenster aussieht und sich verhält.

Optionen ohne Argumente:


|Option                             |Wirkung                                      |
|---|---|
|`"Activate"`, `"Deactivate"`       |das Fenster nach vorn holen oder zurückschicken|
|`"Minimize"`                       |minimieren, oder ein minimiertes Fenster wiederherstellen|
|`"Maximize"`                       |das Fenster zoomen                           |
|`"Enable-Updates"`, `"Disable-Updates"`|Zeichnungsaktualisierungen ein- oder ausschalten|

Optionen mit `x, y`: `"ResizeTo"`, `"MoveTo"`, `"MinimumTo"`, `"MaximumTo"`.

```basic
window set "Main", "MinimumTo", 200, 150
window set "Main", "MoveTo", 50, 50
```
Optionen mit einem Zeichenkettenwert:

- `"Look"`: `"Document"`, `"Titled"` (Standard), `"Floating"`, `"Modal"`,
  `"Bordered"`, `"No-Border"`;
- `"Feel"`: `"Normal"` (Standard), `"Modal-App"`, `"Modal-All"`,
  `"Floating-App"`, `"Floating-All"`;
- `"Flags"`: eine beliebige Kombination von `"Not-Closable"`, `"Not-Zoomable"`,
  `"Not-Minimizable"`, `"Not-H-Resizable"`, `"Not-V-Resizable"`,
  `"Not-Resizable"`, `"Accept-First-Click"` oder `"Reset"`;
- `"Workspace"`: `"Current"` (Standard) oder `"All"`;
- `"Title"`: der neue Titel.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
window set "Main", "Look", "Document"
window set "Main", "Flags", "Not-Resizable"
window set "Main", "Title", "Renamed"
```
Ein `"Modal-All"`-Fenster blockiert das ganze System; vermeiden Sie es, wenn das
Programm es nicht wirklich braucht.

## pcworkspaces

`pcworkspaces` gibt die Anzahl der Arbeitsflächen zurück, für die das System
eingerichtet ist.

```basic
print "You have ", pcworkspaces, " workspaces"
```
## Nachrichten [nachrichten]

### message$

`message$` gibt die seit dem letzten Aufruf angekommenen Nachrichten als eine
Zeichenkette zurück, deren Teile durch `|` getrennt sind. Es blockiert nie; wenn
nichts geschehen ist, gibt es `""` zurück. Die Warteschlange wird durch den
Aufruf geleert, daher wird eine Nachricht einmal gesehen — speichern Sie sie
oder teilen Sie sie sofort auf.

Nachrichten, die Sie behandeln sollten:


|Nachricht                       |Bedeutung                                         |
|---|---|
|`_QuitRequested`                |die Anwendung soll beendet werden                 |
|`id$:_QuitRequested`            |die Schließen-Schaltfläche des Fensters wurde gedrückt|
|`id$:_Activated`, `id$:_Deactivated`|das Fenster hat den Fokus bekommen oder verloren|
|Widget-ID und Wert              |ein Widget wurde verwendet (siehe Kapitel 12 und 13)|
|`_Scripting:...`                |eine Nachricht von einem anderen Programm (siehe `message send`)|

Das ist die empfohlene Schleife: Teilen Sie die ganze Zeichenkette in Token auf
und behandeln Sie jeden Teil.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
dim m$(8)
while (not quitting)
    for i = 1 to token(message$, m$(), "|")
        if (m$(i) = "Main:_QuitRequested" or m$(i) = "_QuitRequested") quitting = true
    next i
wend
window close "Main"
```
`message$` gibt Fenstern und Widgets auch die Zeit zum Zeichnen, daher sollte ein
Zeichenprogramm es regelmäßig aufrufen, auch wenn es sich nicht für die
Nachrichten interessiert.

### message send

`message send signature$, text$` sendet eine Nachricht an ein anderes
RenkuBASIC-Programm, das sie als `_Scripting:text$` empfängt. Es gibt bei Erfolg
0 zurück, oder 1, wenn das Programm nicht gefunden wurde, 2, wenn seine
Warteschlange voll ist, 3 bei einer Zeitüberschreitung und 4 bei anderen Fehlern.

```basic
r = message send "application/x-vnd.myapp", "hello"
print "result: ", r
```
Die Signatur eines Programms ist `application/x-vnd.renkubasic-app`, außer ein
Kommentar nahe dem Dateianfang (das erste Kilobyte) setzt eine andere. Der
Kommentar muss mit `#` als erstem Zeichen der Zeile beginnen, oder mit `//`, und
das Wort `mimetype` wird unabhängig von der Schreibung gefunden:

```basic
#mimetype "application/x-vnd.Pong.yab"
// mimetype "application/x-vnd.myapp"
```
Zwei Anwendungen können keine Signatur teilen, daher kann jeweils nur ein
Programm mit der Standardsignatur laufen. Geben Sie jedem Programm eine eigene
Signatur, sobald es neben einem anderen laufen muss: Das klassische Paar der
Demoprogramme Ping und Pong tut das, indem `Pong.yab` die Signatur
`application/x-vnd.Pong.yab` bekommt und `Ping.yab` dorthin sendet.

```basic
#mimetype "application/x-vnd.Pong.yab"
window open 400, 100 to 600, 300, "Pong", "Pong"
while (not quitting)
    m$ = message$
    if (instr(m$, "_Scripting")) print "got ", m$
    if (instr(m$, "Quit")) quitting = true
wend
window close "Pong"
```
## Maus [mouse]

### ismousein()

`ismousein(view$)` gibt 1 zurück, solange der Mauszeiger über der genannten View
steht, auch wenn ihr Fenster nicht aktiv ist.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
print ismousein("Main")
```
### mouse message$()

`mouse message$(view$)` gibt `"x:y:left:middle:right"` zurück, mit Koordinaten
relativ zur View und 1 oder 0 für jede Taste.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
dim p$(5)
token(mouse message$("Main"), p$(), ":")
print "mouse at ", p$(1), ",", p$(2)
```
### mouse message$

`mouse message$` ohne View gibt dieselbe Information zurück, davor den Namen der
View, über der der Zeiger steht: `"view:x:y:left:middle:right"`.

```basic
print mouse message$
```
### mouse set

`mouse set option$` ändert den Zeiger. `"Hide"` versteckt ihn, `"Show"` holt ihn
zurück, `"Obscure"` versteckt ihn bis zur nächsten Bewegung, und die Optionen
`"CROSSHAIR"`, `"CROSSHAIR2"`, `"FACE"`, `"CLOCK1"` bis `"CLOCK6"` und `"WAIT"`
ändern seine Form.

```basic
mouse set "Hide"
sleep 2
mouse set "Show"
```
## Tastatur

### keyboard message$()

`keyboard message$(view$)` gibt die Taste zurück, die gedrückt wurde, während die
View den Fokus hatte, oder `""`. Gewöhnliche Tasten geben sich selbst zurück,
Funktionstasten geben `f1` bis `f24` zurück, und die Sondertasten geben `enter`,
`backspace`, `del`, `esc`, `pageup`, `pagedown` und `tab` zurück. Geben Sie der
View zuerst den Fokus, damit Textwidgets nicht gestört werden.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
option set "Main", "Focus", true
print keyboard message$("Main")
```
### shortcut [shortcut]

`shortcut view$, keys$, message$` sendet eine Nachricht, wenn eine
Tastenkombination gedrückt wird, während die View den Fokus hat. Der letzte
Buchstabe ist die Taste; `S`, `C` und `O` davor fügen Shift, Control und Option
hinzu. Die Befehlstaste (Alt, oder Control, wenn der Benutzer sie getauscht hat)
ist immer dabei. `"B"` ist Alt-B, `"SQ"` ist Shift-Alt-Q.

```basic
window open 100, 100 to 300, 200, "Main", "Main"
shortcut "Main", "B", "About"
option set "Main", "Focus", true
if (instr(message$, "About")) alert "About this program", "Ok", "info"
```
Alt-X, Alt-C, Alt-V und Alt-A sind die eigenen Ausschneiden-, Kopieren-,
Einfügen- und Alles-auswählen-Tastenkürzel des Systems, und Alt-W und Alt-Q
schließen das Fenster und beenden das Programm. Geben Sie diesen Kombinationen
keine andere Bedeutung: `shortcut` ist für Tasten, die das System nicht schon
verwendet. Für die Standardoperationen verwenden Sie Menüeinträge mit den
üblichen Kürzeln (siehe
[Kapitel 14](14-Menues.html#shortcuts-and-localization)), weil der Benutzer sie
sehen kann.

---------------------------------------------------------------

[Zurück zum Inhalt](./index.html)


