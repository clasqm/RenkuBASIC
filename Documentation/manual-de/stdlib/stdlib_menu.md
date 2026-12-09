# Menü-Unterprogramme

**Routinen, die Bildschirmmenüs für Ihr Programm erzeugen.**

Diese Unterprogramme brauchen verschiedene externe Dienstprogramme.
Installationsanweisungen stehen in jedem Abschnitt.

Für diese Bibliothek setzen Sie diesen Befehl früh in Ihren Code:  
`import stdlib_menu`

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](../index.html)

---------------------------------------------------------------

## LotusMenu$()

Erzeugt ein Menü im Stil von Lotus 1-2-3

Für die Jüngeren unter uns: Lotus 1-2-3 war eine Tabellenkalkulation aus der
DOS-Zeit, die ein einzeiliges waagerechtes Menü am unteren Bildschirmrand
verwendete. Dieses Unterprogramm ahmt das nach, aber Sie können es auch oben auf
dem Bildschirm platzieren. Oder wirklich überall.

Dieses Unterprogramm braucht das mitgelieferte Dienstprogramm `stdlib_smenu`, ein
Programm, das Menüs erzeugt. Quellcode und Lizenzbedingungen finden Sie
[hier](https://github.com/p-gen/smenu).

**Verwendung**: `a$ = LotusMenu$(Itemlist$)`

- `Itemlist$`:	Eine Liste von Menüoptionen aus EINEM WORT, getrennt durch Leerzeichen

Bewegen Sie sich mit den Pfeiltasten links und rechts im Menü, drücken Sie ENTER
zum Wählen. Die Mausunterstützung wurde deaktiviert (einfacher Klick
funktionierte, Doppelklick nicht).

Alternativ drücken Sie / und tippen dann den Namen des Eintrags, bis der
richtige der einzige hervorgehobene ist, dann Enter.

Übersteigen die Optionen den verfügbaren waagerechten Platz, scrollt das Menü zum
Ausgleich.

LotusMenu arbeitet immer mit inverser Darstellung, Farbe ist also nichts, worüber
Sie sich Sorgen machen müssen.

![](imgs/menu_lotusmenu2.png)

**Beispiel**:

```
#!  renkubasic
import stdlib_menu: import stdlib_cursor: clear screen
while(instr(a$,"Exit") = 0)
	CursorHome()
	a$ = LotusMenu$("This is just a demo. Select Exit")
wend
a$ = ""
while(instr(a$,"Exit") = 0)
	CursorBottom()
	a$ = LotusMenu$("This is the second demo. Select Exit")
wend: exit
```

![](imgs/menu_lotusmenu.png)

## Pmenu()

Erzeugt ein einfaches Aufklappmenü

Dieses Unterprogramm braucht das mitgelieferte Dienstprogramm `stdlib_pmenu`, ein
Python-Programm, das einfache Aufklappmenüs erzeugt. Quellcode und
Lizenzbedingungen finden Sie [hier](https://github.com/sgtpep/pmenu). Die
Verwendung dieses Dienstprogramms fügt `python3` zu den Abhängigkeiten Ihrer
Anwendung hinzu.

`Pmenu` leert den Bildschirm, während es sein Menü zeigt, seien Sie also bereit,
Ihren Bildschirm neu aufzubauen.

Nach der Erzeugung kann der Benutzer mit den Pfeiltasten durch das Menü gehen
oder einfach die Optionen tippen, bis nur eine übrig ist. ENTER wählt. ESC
beendet und ergibt eine leere Zeichenkette.

**Verwendung**: `a$ = Pmenu$ (Title$, Item$)`

- `Title$:` 	Was über dem Menü steht. Darf aus mehreren Wörtern bestehen.
- `Item$:` 		Eine Liste von Menüeinträgen aus EINEM WORT, getrennt durch Leerzeichen.

**Beispiel**:

```
#!  renkubasic
import stdlib_core: import stdlib_menu: clear screen
print reverse "Press ESC to access the menu": print
for f = 1 to 2: LoremIpsum(): next f
while (m$ <> "esc"): m$ = inkey$ : wend
a$ = Pmenu$( "The Menu!", "File Edit Search View Window Help")
a$ = StripLF$(a$) //get rid of unwanted LF
clear screen: print: print: 
for f = 1 to 2: LoremIpsum(): next f   //recreate screen
Print reverse at (0,0) "   You selected " + a$ + "   "
inkey$: exit
```

![](imgs/menu_pmenu.png)

## PmenuDir()

Erzeugt ein einfaches Aufklappmenü zur Auswahl eines Verzeichnisses

Dieses Unterprogramm braucht das mitgelieferte Dienstprogramm `stdlib_pmenu`, ein
Python-Programm, das einfache Aufklappmenüs erzeugt. Quellcode und
Lizenzbedingungen finden Sie [hier](https://github.com/sgtpep/pmenu). Die
Verwendung dieses Dienstprogramms fügt `python3` zu den Abhängigkeiten Ihrer
Anwendung hinzu.

`Pmenu` leert den Bildschirm, während es sein Menü zeigt, seien Sie also bereit,
Ihren Bildschirm neu aufzubauen.

Nach der Erzeugung kann der Benutzer mit den Pfeiltasten durch das Menü gehen
oder einfach die Optionen tippen, bis nur eine übrig ist. ENTER wählt. ESC
beendet und ergibt eine leere Zeichenkette.

**Verwendung**: `a$ = PmenuDir$ (Title$, InitialDir$)`

- `Title$:` 		Was über dem Menü steht. Darf aus mehreren Wörtern bestehen.
- `InitialDir$:` 	Das wahlweise Verzeichnis, in dem begonnen wird.

**Ergebnis**: Das gewählte Verzeichnis als Zeichenkette

Leider können wir das nur zum Aufbauen von Pfadnamen verwenden, weil wir keinen
Befehl CHDIR haben.

**Beispiel**

```
#!  renkubasic
import stdlib_core: import stdlib_menu: clear screen
print reverse "Press ESC to access the menu": print
while (m$ <> "esc"): m$ = inkey$ : wend
d$ = StripLF$(system$("pwd"))
a$ = PmenuDir$( "Directories in " + d$)
clear screen
Print reverse " You selected " + d$ + "/" + a$ : 
print reverse "Press ESC to access the menu again": inkey$
d$ = "/boot/home/Desktop"
a$ = PmenuDir$( "Directories in " + d$, d$)
clear screen
Print reverse " You selected " + d$ + "/" + a$ 
inkey$: exit
```


---------------------------------------------------------------

[Zurück zum Inhalt](../index.html)

