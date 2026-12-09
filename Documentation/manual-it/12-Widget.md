# 12\. Widget

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](./indice.html)

---------------------------------------------------------------


I widget sono i controlli dentro una finestra: pulsanti, caselle di controllo,
cursori e così via. Ogni widget si crea con le sue coordinate, un id e l'id della
vista su cui vive, e ognuno invia messaggi che portano il suo id.

## Come i widget parlano con il programma

Un widget segnala che è stato usato inviando un messaggio con il suo id, e il
ciclo dei messaggi (vedi il [capitolo 10](10-Finestre.html#messaggi)) lo prende:

```basic
window open 100, 100 to 300, 200, "Main", "Main"
button 20, 40 to 180, 60, "MyButton", "Hello", "Main"
while (not quitting)
    m$ = message$
    if (m$ = "MyButton|") alert "You pressed the button", "Ok", "info"
    if (instr(m$, "_QuitRequested")) quitting = true
wend
window close "Main"
```
I messaggi finiscono con `|` e ne possono arrivare più insieme, quindi il ciclo
consigliato divide la stringa con `token()` (vedi il
[capitolo 10](10-Finestre.html#messaggi)). Il messaggio esatto di ogni widget è
dato con il widget qui sotto.

I widget non si possono mettere su un canvas, solo su finestre e viste.

## Pulsanti

### button

`button x1, y1 to x2, y2, id$, label$, view$` crea un pulsante che invia il suo id
quando viene premuto.

```basic
window open 100, 100 to 300, 200, "Main", "Main"
button 20, 40 to 180, 60, "Ok", "OK", "Main"
```
### ![button](../manual-images/12.0.png)

**button image**

Nonostante il nome, questo widget non mostra davvero un pulsante. Mostra
un'immagine e la rende cliccabile. Se volete che sembri un pulsante, dovete
disegnare l'immagine così.

`button image x, y, id$, pressed$, normal$, disabled$, view$` crea un pulsante le
cui facce sono file immagine. La dimensione della prima immagine viene usata per il
pulsante. `disabled$` può essere `""`. I percorsi relativi possono fallire quando
il programma parte dal Tracker, quindi preferite i percorsi assoluti.

```basic
button image 10, 10, "IconButton", "/boot/home/pressed.png", "/boot/home/normal.png", "", "Main"
```
## Caselle di controllo

### checkbox

`checkbox x, y, id$, label$, selected, view$` crea una casella di controllo che
invia `id$:ON` e `id$:OFF`.

```basic
window open 100, 100 to 400, 200, "Main", "Main"
checkbox 10, 10, "Check", "Select me", false, "Main"
if (message$ = "Check:ON|") print "selected"
```
### ![checkbox](../manual-images/12.1.png)

**checkbox image**

`checkbox image x, y, id$, on$, off$, disabledOn$, disabledOff$, selected, view$`
usa immagini invece di una casella e di un'etichetta. Le ultime due possono essere
`""`.

```basic
checkbox image 10, 10, "Check", "on.png", "off.png", "", "", false, "Main"
```
### checkbox set

`checkbox set id$, selected` seleziona o deseleziona una casella di controllo dal
codice.

```basic
checkbox set "Check", true
```
## Pulsanti di opzione

### radiobutton

`radiobutton x, y, id$, label$, activated, view$` crea un pulsante di opzione.
Tutti i pulsanti di opzione di una vista formano un gruppo, di cui l'utente può
selezionare uno solo. Ognuno invia il proprio id.

```basic
window open 100, 100 to 200, 200, "Main", "Main"
radiobutton 10, 10, "Radio1", "Classic", true, "Main"
radiobutton 10, 30, "Radio2", "Jazz", false, "Main"
```
### ![radiobutton](../manual-images/12.3.png)

**radiobutton set**

`radiobutton set id$, activated` seleziona o deseleziona un pulsante di opzione
dal codice. Il codice può selezionarne più di uno insieme, cosa che serve di rado.

```basic
radiobutton set "Radio2", true
```
## Cursori

### slider

`slider x1, y1 to x2, y2, id$, label$, min, max, view$` crea un cursore
orizzontale; una stringa di opzione `"block, vertical"` o `"triangle, horizontal"`
(e così via) cambia forma e direzione.

```basic
window open 100, 100 to 300, 160, "Main", "Main"
slider 10, 10 to 190, 60, "Level", "Volume", 0, 10, "Main"
```
![slider](../manual-images/12.4.png)

Tenete l'etichetta corta: un'etichetta lunga fa allargare il cursore per contenerla.

### slider get

`slider get id$` restituisce il valore attuale.

```basic
print slider get "Level"
```
### slider set

`slider set id$, value` sposta il cursore. `slider set id$, location$, count`
aggiunge tacche, dove location è `"none"`, `"bottom"`, `"top"` o `"both"`
(`"left"`, `"right"` per i cursori verticali).

```basic
slider set "Level", 5
slider set "Level", "both", 5
```
### slider label

`slider label id$, start$, end$` etichetta le due estremità del cursore.

```basic
slider label "Level", "quiet", "loud"
```
### slider color

`slider color id$, part$, r, g, b` colora il `"barcolor"` (la parte piena) o il
`"fillcolor"` (il resto).

```basic
slider color "Level", "barcolor", 0, 128, 255
```
## Controlli numerici

### spincontrol

`spincontrol x, y, id$, label$, min, max, step, view$` crea un campo numerico con
frecce su e giù.

```basic
window open 100, 100 to 300, 160, "Main", "Main"
spincontrol 10, 10, "Spin", "Count", 0, 100, 5, "Main"
```
### ![spin control](../manual-images/12.5.png)

**spincontrol get e spincontrol set**

`spincontrol get id$` restituisce il valore attuale; `spincontrol set id$, value`
lo imposta.

```basic
spincontrol set "Spin", 25
print spincontrol get "Spin"
```
## Barre di stato

### statusbar

`statusbar x1, y1 to x2, y2, id$, left$, right$, view$` crea una barra di
avanzamento con un'etichetta a ogni estremità.

```basic
window open 100, 100 to 300, 150, "Main", "Main"
statusbar 10, 10 to 190, 40, "Bar", "Start", "End", "Main"
statusbar set "Bar", "Start", "End", 40
```
### ![status bar](../manual-images/12.6.png)

**statusbar set**

`statusbar set id$, left$, right$, value` riempie la barra fino a `value`, che va
da 0 a 100. `statusbar set id$, r, g, b` la colora.

```basic
statusbar set "Bar", "half way", "done", 50
statusbar set "Bar", 0, 160, 0
```
## Testo statico

### text

`text x, y, id$, text$, view$` mette un'etichetta di testo. Con una seconda coppia
di coordinate l'etichetta si può allineare dentro quell'area. A differenza di
`draw text`, `text` non sfarfalla mai, può cambiare il suo contenuto, e la sua
coordinata y è la cima del testo, non la linea di base.

```basic
window open 100, 100 to 300, 160, "Main", "Main"
text 10, 10, "Label", "Hello World", "Main"
```
### ![text](../manual-images/12.7.png)

**text set**

`text set id$, alignment$` allinea un'etichetta dentro l'area data quando è stata
creata: `"Align-Left"`, `"Align-Center"` o `"Align-Right"`.

```basic
text 10, 20 to 190, 40, "Label", "Centred", "Main"
text set "Label", "Align-Center"
```
## Controlli di testo

### textcontrol

`textcontrol x1, y1 to x2, y2, id$, label$, text$, view$` crea un campo di
inserimento di testo su una riga. Invia `id$:text` quando l'utente preme Invio.

```basic
window open 100, 100 to 400, 160, "Main", "Main"
textcontrol 10, 10 to 190, 35, "Name", "Name:", "", "Main"
if (instr(message$, "Name")) print textcontrol get$ "Name"
```
### ![textcontrol](../manual-images/12.8.png)

**textcontrol get$**

`textcontrol get$ id$` restituisce il testo, anche se Invio non è stato premuto.

```basic
print textcontrol get$ "Name"
```
### textcontrol clear

`textcontrol clear id$` svuota il campo.

```basic
textcontrol clear "Name"
```
### textcontrol set

`textcontrol set id$, block$` nasconde la digitazione con `*` (`true`) o la mostra
(`false`). `textcontrol set id$, text$` sostituisce il testo.
`textcontrol set id$, option$, value$` imposta `"align"` (`left`, `center`,
`right`), `"exclude"` o `"include"` (caratteri ammessi), `"length"` (numero massimo
di caratteri), `"type"` (`"number"` ammette cifre e un punto, `"alphanumeric"`
tutto), `"focus"` (`true`/`false`) e `"cursor"` (una posizione, che dà anche il
fuoco al campo).

```basic
textcontrol set "Name", true
textcontrol set "Name", "length", "20"
textcontrol set "Name", "type", "number"
```
## Editor di testo

### textedit

`textedit x1, y1 to x2, y2, id$, scrollbarType, view$` crea un editor a più righe.
Il tipo di barra di scorrimento 0 è nessuna, 1 verticale, 2 orizzontale, 3
entrambe. Segue tutti i lati nella disposizione standard.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
textedit 10, 10 to 290, 190, "Edit", 3, "Main"
textedit add "Edit", "first line"
```
### ![textedit](../manual-images/12.9.png)

**textedit add**

`textedit add id$, text$` aggiunge testo. `textedit clear id$` toglie tutto il
testo. Entrambi funzionano anche quando l'editor non è modificabile.

```basic
textedit add "Edit", "another line"
```
### textedit get$ e textedit get

`textedit get$ id$` restituisce tutto il testo; `textedit get$ id$, line`
restituisce una riga. `textedit get id$, option$` restituisce numeri:
`"countlines"`, `"countphysicallines"`, `"currentline"`, `"textlength"`,
`"cursor-position"`, `"vertical-scrollbar"`, `"horizontal-scrollbar"` e
`"hasChanged"`. Le opzioni `"Line-Width"` e `"Line-Height"` prendono un numero di
riga.

`textedit get id$, "Find", text$` (o `"Case-Sensitive-Find"`) restituisce il
numero della riga che contiene il testo, o 0.

```basic
print textedit get$ "Edit"
print textedit get "Edit", "countlines"
```
### textedit set

Con due argomenti, `textedit set` esegue comandi di modifica: `"cut"`, `"copy"`,
`"paste"`, `"clear"`, `"select-all"` e `"undo"`.

Con un valore vero/falso imposta `"editable"`, `"wordwrap"`, `"autoindent"`,
`"changed"` (azzeratelo dopo aver salvato), `"has-autocompletion"`,
`"color-case-sensitive"` e `"focus"`.

Con un numero imposta `"autocomplete-start"` (caratteri prima che parta il
completamento), `"Cursor"` (offset), `"gotoline"`, `"select"` (riga), `"tabwidth"`
e `"textwidth"` (entrambi in pixel).

Con una stringa imposta `"font"` (come in `draw set`), `"autocomplete"` (aggiunge
una parola), `"align"` (`left`, `center`, `right`), oppure `"plain"`, `"fixed"` e
`"bold"` con una dimensione in punti come stringa.

```basic
textedit set "Edit", "editable", false
textedit set "Edit", "font", "system-fixed"
textedit set "Edit", "gotoline", 1
```
### textedit color

`textedit color id$, part$, r, g, b` imposta `"bgcolor"`, `"textcolor"`, da
`"color1"` a `"color4"` o `"char-color"`. `textedit color id$, part$, command$`
aggiunge una parola alla colorazione della sintassi; `"char-color"` colora solo il
suo primo carattere.

```basic
textedit color "Edit", "color1", 0, 0, 200
textedit color "Edit", "color1", "print"
```
## Collegamenti ipertestuali

### texturl

`texturl x, y, id$, label$, address$, view$` mette un collegamento cliccabile che
avvia il gestore del sistema per l'indirizzo (web, posta elettronica o FTP) e
offre un menu contestuale e il trascinamento.

```basic
window open 100, 100 to 400, 160, "Main", "Main"
texturl 10, 10, "Link", "RenkuOS wiki", "https://wayofrenkuos.miraheze.org", "Main"
```
![hyperlink](../manual-images/12.10.png)

**texturl color**

`texturl color id$, part$, r, g, b` imposta il colore `"Label"`, `"Click"` o
`"Mouse-over"`.

```basic
texturl color "Link", "Label", 0, 0, 200
```
## Selettore di colore

### colorcontrol

`colorcontrol x, y, id$, view$` crea il selettore di colore standard, di 276 per
54 pixel. Non invia messaggi; leggetelo con `colorcontrol get` e impostatelo con
`colorcontrol set`.

```basic
window open 100, 100 to 426, 176, "Main", "Main"
colorcontrol 10, 10, "Picker", "Main"
colorcontrol set "Picker", 255, 255, 255
print colorcontrol get "Picker", "red"
```
![colorcontrol](../manual-images/12.11.png)

`colorcontrol get id$, part$` restituisce `"red"`, `"green"` o `"blue"`, ognuno da
0 a 255.

## Calendario

### calendar

`calendar x, y, id$, format$, date$, view$` crea un campo data con un calendario a
comparsa. Il formato è `"DDMMYYYY"` o `"MMDDYYYY"` seguito da `.`, `/` o `\-`, per
esempio `"DDMMYYYY."`. Una data vuota vuol dire oggi. Il calendario non invia
messaggi.

```basic
window open 100, 100 to 300, 200, "Main", "Main"
calendar 10, 10, "Cal", "DDMMYYYY.", "", "Main"
```
### ![calendar](../manual-images/12.12.png)

**calendar get$ e calendar set**

`calendar get$ id$` restituisce la data scelta nel formato del calendario stesso;
`calendar set id$, date$` la imposta usando lo stesso formato.

```basic
calendar set "Cal", "07.12.2026"
print calendar get$ "Cal"
```
## Opzioni e suggerimenti

### option set

`option set id$, option$` e `option set id$, option$, value` regolano un controllo:


|Opzione       |Valore      |Effetto                                                |
|---|---|---|
|`"Auto-Resize"`|`\-`         |ridimensiona la vista alla sua dimensione preferita                 |
|`"Focus"`    |vero/falso |dà o toglie il fuoco della tastiera                     |
|`"Enabled"`  |vero/falso |abilita o disabilita un controllo                           |
|`"Label"`    |testo       |cambia l'etichetta di un controllo                              |
|`"Visible"`  |vero/falso |mostra o nasconde un controllo                                |
|`"Bgcolor"`  |nome di colore| cambia lo sfondo, per esempio `"B_PANEL_BACKGROUND_COLOR"`|

I controlli qui sono caselle di controllo, pulsanti di opzione, cursori, controlli
di testo, pulsanti, selettori di colore, controlli numerici e calendari.

```basic
option set "Ok", "Enabled", false
option set "Ok", "Label", "Not now"
option set "Name", "Focus", true
```
### option color

`option color view$, "BGColor", r, g, b` imposta lo sfondo di una vista qualsiasi.
A differenza di `draw set`, cambia la vista stessa e resiste al disegno.

```basic
option color "Main", "BGColor", 240, 240, 240
```
### tooltip

`tooltip id$, text$` mostra un suggerimento di una riga quando il mouse si ferma
su una vista o un widget; un testo vuoto toglie il suggerimento.

```basic
tooltip "Ok", "Save the file and close the window"
```
### tooltip color

`tooltip color "bgcolor"|"textcolor", r, g, b` cambia i colori di tutti i
suggerimenti del programma.

```basic
tooltip color "bgcolor", 0, 0, 0
tooltip color "textcolor", 255, 255, 255
```
---------------------------------------------------------------
[Ritorno all'indice](./indice.html)

