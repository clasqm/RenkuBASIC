# 14\. Menüs

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](./index.html)

---------------------------------------------------------------

Ein Fenster kann eine Menüleiste tragen. Menüs werden Eintrag für Eintrag
gebaut: Der erste `menu`-Aufruf erzeugt die Leiste, weitere Aufrufe fügen
Einträge zum selben oder einem neuen Menü hinzu, und jeder Eintrag sendet beim
Wählen eine Nachricht.

## menu

`menu head$, item$, shortcut$, view$` fügt `item$` zum Menü `head$` auf `view$`
hinzu. Ein Eintrag `"--"` ist eine Trennlinie. Das Kürzel ist ein Buchstabe,
wahlweise mit `S` (Shift), `C` (Control) oder `O` (Option) davor; die
Befehlstaste (meist Alt) ist immer dabei. `"Q"` ist Alt-Q und `"SQ"` ist
Shift-Alt-Q. Die Kombinationen `"SO"`, `"SC"` und `"SCO"` werden nicht
unterstützt.

Ein gewählter Eintrag sendet `view$:head$:item$`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
menu "File", "About...", "", "Main"
menu "File", "--", "", "Main"
menu "File", "Quit", "Q", "Main"
if (message$ = "Main:File:Quit|") print "quit chosen"
```
![menu](../manual-images/14.0.png)

Das ist wirklich, wirklich nicht der Ort, das Rad neu zu erfinden. Verwenden Sie
die üblichen Menütitel (`File`, `Edit`, `View`, `Help`) und die gewohnten
Kürzel: Alt-N neu, Alt-O öffnen, Alt-S speichern, Alt-W schließen, Alt-Q
beenden, Alt-Z rückgängig, Alt-X ausschneiden, Alt-C kopieren, Alt-V einfügen,
Alt-A alles auswählen, Alt-F suchen, Alt-G weitersuchen, Alt-H Hilfe und Alt-P
drucken. Ein Eintrag, der einen Dialog öffnet, endet mit drei Punkten; ein
Eintrag, der sofort wirkt, nicht. Der Rest Ihres Programms darf so bahnbrechend
und avantgardistisch sein, wie Sie wollen, aber lassen Sie dem Benutzer sein
gewohntes Menüsystem.

## menu set

`menu set head$, radio, view$` bringt ein ganzes Menü in den Radio-Modus, in dem
nur ein Eintrag markiert bleibt. `menu set head$, item$, option$, view$` ändert
einen Eintrag: `"Disable"`, `"Enable"`, `"Mark"` oder `"Plain"`.

```basic
menu "Tools", "Grid", "", "Main"
menu "Tools", "Rulers", "", "Main"
menu set "Tools", "Grid", "mark", "Main"
menu set "Tools", "Rulers", "disable", "Main"
```
Im Radio-Modus müssen Sie den ersten Eintrag selbst markieren; die Wahl des
Benutzers ersetzt dann die Markierung.

```basic
menu set "Tools", true, "Main"
```
## submenu

`submenu head$, item$, subitem$, shortcut$, view$` fügt `subitem$` unter `item$`
im Menü `head$` hinzu und erzeugt jede fehlende Ebene. `"--"` erzeugt eine
Trennlinie. Ein gewähltes Untermenüelement sendet `view$:head$:item$:subitem$`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
submenu "File", "Alerts", "Info...", "", "Main"
submenu "File", "Alerts", "Warning...", "", "Main"
if (message$ = "Main:File:Alerts:Info...|") print "info chosen"
```
## ![submenu](../manual-images/14.1.png)

**submenu set**

`submenu set head$, item$, radio, view$` macht das Untermenü zu einer
Radiogruppe; `submenu set head$, item$, subitem$, option$, view$` deaktiviert,
aktiviert, markiert oder entmarkiert einen Eintrag.

```basic
submenu set "File", "Alerts", true, "Main"
submenu set "File", "Alerts", "Warning...", "disable", "Main"
```
## subsubmenu

`subsubmenu head$, item$, subitem$, subsubitem$, shortcut$, view$` fügt eine
dritte Ebene hinzu. Ein gewählter Eintrag sendet
`view$:head$:item$:subitem$:subsubitem$`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
subsubmenu "File", "Alerts", "Types", "Info...", "", "Main"
if (message$ = "Main:File:Alerts:Types:Info...|") print "info chosen"
```
## ![subsubmenu](../manual-images/14.2.png)

Subsubmenu ist ein verhältnismäßig junges Mitglied der Familie. Verwenden Sie es
vielleicht sparsam.

**subsubmenu set**

`subsubmenu set head$, item$, subitem$, radio, view$` bringt die dritte Ebene in
den Radio-Modus; die Form mit sechs Argumenten ändert einen Eintrag:

```basic
subsubmenu set "File", "Alerts", "Types", true, "Main"
subsubmenu set "File", "Alerts", "Types", "Info...", "mark", "Main"
```
## Kürzel und Lokalisierung [shortcuts-and-localization]

In Menüs gezeigte Kürzel sind die auffindbare Art: Der Benutzer sieht sie und
muss sie sich nicht merken. `shortcut` (siehe
[Kapitel 10](10-Fenster.html#shortcut)) ist für Tastenkombinationen ohne
Menüeintrag.

Wenn `localize` aktiv ist (siehe
[Kapitel 8](08-Systeminteraktionen.html#lokalisierung)), kommen Menünachrichten
übersetzt an. Vergleichen Sie sie mit `translate$()`, damit das Programm in jeder
Sprache funktioniert:

```basic
localize
window open 100, 100 to 300, 200, "Main", "Main"
menu "File", "Quit", "Q", "Main"
if (message$ = translate$("Main:File:Quit") + "|") print "quit"
```
Nicht auffindbare Kürzel können ein Albtraum für die Bedienung sein. Wenn Sie sie
verwenden müssen, geben Sie sich besondere Mühe mit guter Dokumentation.

**popupmenu**

`popupmenu x, y, items$, view$` öffnet ein Menü an einer Position und wartet auf
eine Wahl. Die Einträge sind durch `|` getrennt, und `\--` erzeugt eine
Trennlinie. Die Funktion gibt den gewählten Eintrag zurück, oder `""`, wenn der
Benutzer woanders geklickt hat. Untermenüs, Radio-Modus und Markierungen gibt es
in einem Popup-Menü nicht.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
button 10, 10 to 100, 30, "Popup", "Popup", "Main"
do
    if (instr(message$, "Popup")) chosen$ = popupmenu 10, 31, "About...|--|Quit", "Main"
    print chosen$
loop
```
Geben Sie dem Benutzer einen Hinweis, dass es ein Popup-Menü gibt, zum Beispiel
einen kleinen Pfeil auf der Schaltfläche, die es öffnet, oder, wie in diesem
Beispiel, eine echte Schaltfläche.

![popup](../manual-images/14.3.png)

---------------------------------------------------------------
[Zurück zum Inhalt](./index.html)


