# 14\. Menu

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](./indice.html)

---------------------------------------------------------------

Una finestra può avere una barra dei menu. I menu si costruiscono voce per voce: la
prima chiamata a `menu` crea la barra, le successive aggiungono voci allo stesso
menu o a uno nuovo, e ogni voce invia un messaggio quando viene scelta.

## menu

`menu head$, item$, shortcut$, view$` aggiunge `item$` al menu `head$` su `view$`.
Una voce `"--"` è una linea separatrice. La scorciatoia è una lettera, preceduta
facoltativamente da `S` (Shift), `C` (Control) o `O` (Option); il tasto comando (di
solito Alt) ne fa sempre parte. `"Q"` è Alt-Q e `"SQ"` è Shift-Alt-Q. Le
combinazioni `"SO"`, `"SC"` e `"SCO"` non sono supportate.

Una voce scelta invia `view$:head$:item$`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
menu "File", "About...", "", "Main"
menu "File", "--", "", "Main"
menu "File", "Quit", "Q", "Main"
if (message$ = "Main:File:Quit|") print "quit chosen"
```
![menu](../manual-images/14.0.png)

Questo davvero non è il posto per reinventare la ruota. Usate le teste di menu
convenzionali (`File`, `Edit`, `View`, `Help`) e le scorciatoie usuali: Alt-N
nuovo, Alt-O apri, Alt-S salva, Alt-W chiudi, Alt-Q esci, Alt-Z annulla, Alt-X
taglia, Alt-C copia, Alt-V incolla, Alt-A seleziona tutto, Alt-F trova, Alt-G trova
ancora, Alt-H aiuto e Alt-P stampa. Una voce che apre una finestra di dialogo
finisce con tre punti; una voce che agisce subito no. Il resto del programma può
essere innovativo e d'avanguardia quanto volete, ma lasciate all'utente il suo
sistema di menu convenzionale.

## menu set

`menu set head$, radio, view$` mette un intero menu in modalità radio, in cui resta
segnata una sola voce. `menu set head$, item$, option$, view$` cambia una voce:
`"Disable"`, `"Enable"`, `"Mark"` o `"Plain"`.

```basic
menu "Tools", "Grid", "", "Main"
menu "Tools", "Rulers", "", "Main"
menu set "Tools", "Grid", "mark", "Main"
menu set "Tools", "Rulers", "disable", "Main"
```
In modalità radio dovete segnare voi la prima voce; poi le scelte dell'utente
sostituiscono il segno.

```basic
menu set "Tools", true, "Main"
```
## submenu

`submenu head$, item$, subitem$, shortcut$, view$` aggiunge `subitem$` sotto
`item$` nel menu `head$`, creando ogni livello mancante. `"--"` crea un separatore.
Una sotto-voce scelta invia `view$:head$:item$:subitem$`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
submenu "File", "Alerts", "Info...", "", "Main"
submenu "File", "Alerts", "Warning...", "", "Main"
if (message$ = "Main:File:Alerts:Info...|") print "info chosen"
```
## ![submenu](../manual-images/14.1.png)

**submenu set**

`submenu set head$, item$, radio, view$` rende il sottomenu un gruppo radio;
`submenu set head$, item$, subitem$, option$, view$` disabilita, abilita, segna o
toglie il segno a una voce.

```basic
submenu set "File", "Alerts", true, "Main"
submenu set "File", "Alerts", "Warning...", "disable", "Main"
```
## subsubmenu

`subsubmenu head$, item$, subitem$, subsubitem$, shortcut$, view$` aggiunge un
terzo livello. Una voce scelta invia
`view$:head$:item$:subitem$:subsubitem$`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
subsubmenu "File", "Alerts", "Types", "Info...", "", "Main"
if (message$ = "Main:File:Alerts:Types:Info...|") print "info chosen"
```
## ![subsubmenu](../manual-images/14.2.png)

Subsubmenu è un membro abbastanza recente della famiglia. Conviene usarlo con
parsimonia.

**subsubmenu set**

`subsubmenu set head$, item$, subitem$, radio, view$` mette il terzo livello in
modalità radio; la forma a sei argomenti cambia una voce:

```basic
subsubmenu set "File", "Alerts", "Types", true, "Main"
subsubmenu set "File", "Alerts", "Types", "Info...", "mark", "Main"
```
## Scorciatoie e localizzazione

Le scorciatoie mostrate nei menu sono quelle scopribili: l'utente le vede e non
deve ricordarle. `shortcut` (vedi il [capitolo 10](10-Finestre.html#shortcut))
serve per le combinazioni di tasti senza una voce di menu.

Quando `localize` è attivo (vedi il
[capitolo 8](08-Interazioni_con_il_sistema.html#localizzazione)), i messaggi dei
menu arrivano tradotti. Confrontateli con `translate$()` così il programma funziona
in ogni lingua:

```basic
localize
window open 100, 100 to 300, 200, "Main", "Main"
menu "File", "Quit", "Q", "Main"
if (message$ = translate$("Main:File:Quit") + "|") print "quit"
```
Le scorciatoie non scopribili possono essere un incubo per l'interfaccia. Se
dovete usarle, abbiate cura extra a scrivere una buona documentazione.

**popupmenu**

`popupmenu x, y, items$, view$` apre un menu a una posizione e aspetta una scelta.
Gli elementi sono separati da `|`, e `\--` crea un separatore. La funzione
restituisce la voce scelta o `""` se l'utente ha cliccato altrove. In un menu a
comparsa non ci sono sottomenu, modalità radio e segni.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
button 10, 10 to 100, 30, "Popup", "Popup", "Main"
do
    if (instr(message$, "Popup")) chosen$ = popupmenu 10, 31, "About...|--|Quit", "Main"
    print chosen$
loop
```
Date all'utente un indizio che esiste un menu a comparsa, per esempio una piccola
freccia sul pulsante che lo apre o, come in questo esempio, un pulsante vero.

![popup](../manual-images/14.3.png)

---------------------------------------------------------------
[Ritorno all'indice](./indice.html)

