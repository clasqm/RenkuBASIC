# 10\. Finestre

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](./indice.html)

---------------------------------------------------------------

Un programma RenkuBASIC con un'interfaccia grafica apre una o più finestre, mette
dentro widget e disegni, e poi legge messaggi in un ciclo.

## window open

`window open x1, y1 to x2, y2, id$, title$` apre una finestra alle coordinate
dello schermo `(x1, y1)` con l'angolo in basso a destra in `(x2, y2)`. `id$` dà un
nome alla finestra per tutti i comandi successivi; la finestra è anche una vista e
ci si può disegnare sopra o riempirla di widget. `title$` è il testo nella scheda e
può essere vuoto.

```basic
window open 100, 100 to 400, 300, "Main", "My first window"
sleep 10
window close "Main"
```
![La mia prima finestra](../manual-images/10.0.png)

Non si vede nulla finché il programma non dà alla finestra la possibilità di
disegnarsi. Chiamare `message$` lo fa (vedi sotto); funziona anche un comando
`sleep`.

Se una finestra ha molto da disegnare all'avvio, potete aprirla fuori dallo
schermo con coordinate negative, riempirla, e poi spostarla al suo posto con
`window set ..., "MoveTo", x, y`.

## window close

`window close id$` chiude una finestra e cancella tutto quello che c'è dentro:
widget, viste e disegni. I loro id diventano non validi e usarli è un errore,
quindi toglieteli anche dal vostro elenco.

```basic
window open 300, 300 to 500, 420, "Small", "Small"
window close "Small"
```
## window count

`window count` restituisce il numero di finestre aperte della vostra applicazione.

```basic
window open 100, 100 to 200, 200, "One", "One"
window open 300, 100 to 400, 200, "Two", "Two"
print window count
```
Stampa `2`.

## window get

`window get id$, option$` restituisce una proprietà di una finestra. Le opzioni
sono:


|Opzione                           |Restituisce                                 |
|---|---|
|`"Position-X"`, `"Position-Y"`   |angolo in alto a sinistra rispetto allo schermo|
|`"Width"`, `"Height"`            |dimensione attuale                            |
|`"Minimum-Width"`, `"Minimum-Height"`|dimensione minima consentita                   |
|`"Maximum-Width"`, `"Maximum-Height"`|dimensione massima consentita                    |
|`"Exists"`                       |1 se la finestra esiste, 0 se no        |
|`"Minimized-To-Deskbar"`         |1 se la finestra è ridotta a icona            |

```basic
window open 100, 100 to 300, 300, "Main", "Main"
print window get "Main", "Width"
print window get "Main", "Exists"
```
## window set

`window set id$, option$`, con numeri o un valore facoltativi, cambia l'aspetto e
il comportamento di una finestra.

Opzioni senza argomenti:


|Opzione                             |Effetto                                       |
|---|---|
|`"Activate"`, `"Deactivate"`       |porta la finestra davanti o la manda dietro|
|`"Minimize"`                       |riduce a icona, o ripristina una finestra ridotta      |
|`"Maximize"`                       |ingrandisce la finestra                              |
|`"Enable-Updates"`, `"Disable-Updates"`|attiva o disattiva gli aggiornamenti del disegno               |

Opzioni con `x, y`: `"ResizeTo"`, `"MoveTo"`, `"MinimumTo"`, `"MaximumTo"`.

```basic
window set "Main", "MinimumTo", 200, 150
window set "Main", "MoveTo", 50, 50
```
Opzioni con un valore di stringa:

- `"Look"`: `"Document"`, `"Titled"` (predefinito), `"Floating"`, `"Modal"`,
  `"Bordered"`, `"No-Border"`;
- `"Feel"`: `"Normal"` (predefinito), `"Modal-App"`, `"Modal-All"`,
  `"Floating-App"`, `"Floating-All"`;
- `"Flags"`: una combinazione qualsiasi di `"Not-Closable"`, `"Not-Zoomable"`,
  `"Not-Minimizable"`, `"Not-H-Resizable"`, `"Not-V-Resizable"`,
  `"Not-Resizable"`, `"Accept-First-Click"`, oppure `"Reset"`;
- `"Workspace"`: `"Current"` (predefinito) o `"All"`;
- `"Title"`: il nuovo titolo.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
window set "Main", "Look", "Document"
window set "Main", "Flags", "Not-Resizable"
window set "Main", "Title", "Renamed"
```
Una finestra `"Modal-All"` blocca tutto il sistema; evitatela a meno che il
programma non ne abbia davvero bisogno.

## pcworkspaces

`pcworkspaces` restituisce il numero di spazi di lavoro configurati nel sistema.

```basic
print "You have ", pcworkspaces, " workspaces"
```
## Messaggi

### message$

`message$` restituisce i messaggi arrivati dall'ultima chiamata, come una sola
stringa con le parti separate da `|`. Non si blocca mai; quando non è successo
nulla restituisce `""`. La chiamata svuota la coda, quindi un messaggio si vede una
volta sola - conservatelo o dividetelo subito.

I messaggi che dovreste gestire:


|Messaggio                         |Significato                                          |
|---|---|
|`_QuitRequested`                |è stato chiesto di chiudere l'applicazione                |
|`id$:_QuitRequested`            |è stato premuto il pulsante di chiusura della finestra            |
|`id$:_Activated`, `id$:_Deactivated`|la finestra ha preso o perso il fuoco                  |
|id e valore di un widget             |è stato usato un widget (vedi i capitoli 12 e 13)       |
|`_Scripting:...`                |un messaggio da un altro programma (vedi `message send`)|

Questo è il ciclo consigliato: dividete l'intera stringa in token e gestite ogni
parte.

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
`message$` dà anche a finestre e widget il tempo di cui hanno bisogno per
disegnarsi, quindi un programma grafico dovrebbe chiamarlo con regolarità anche
quando i messaggi non gli interessano.

### message send

`message send signature$, text$` invia un messaggio a un altro programma
RenkuBASIC, che lo riceve come `_Scripting:text$`. Restituisce 0 se riesce, o 1 se
il programma non è stato trovato, 2 se la sua coda è piena, 3 per un timeout e 4
per altri errori.

```basic
r = message send "application/x-vnd.myapp", "hello"
print "result: ", r
```
La firma di un programma è `application/x-vnd.renkubasic-app`, a meno che un
commento vicino all'inizio del file (il primo kilobyte) ne imposti una. Il commento
deve cominciare con `#` come primo carattere della riga, o con `//`, e la parola
`mimetype` si trova in qualsiasi maiuscola o minuscola:

```basic
#mimetype "application/x-vnd.Pong.yab"
// mimetype "application/x-vnd.myapp"
```
Due applicazioni non possono condividere una firma, quindi con quella predefinita
può girare un solo programma alla volta. Date a ogni programma una firma propria
appena deve girare accanto a un altro: la classica coppia di programmi dimostrativi
Ping e Pong lo fa dando a `Pong.yab` la firma `application/x-vnd.Pong.yab` e
inviandogli messaggi da `Ping.yab`.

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
## Mouse

### ismousein()

`ismousein(view$)` restituisce 1 mentre il puntatore del mouse è sopra la vista
indicata, anche se la sua finestra non è attiva.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
print ismousein("Main")
```
### mouse message$()

`mouse message$(view$)` restituisce `"x:y:left:middle:right"` con le coordinate
relative alla vista e 1 o 0 per ogni pulsante.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
dim p$(5)
token(mouse message$("Main"), p$(), ":")
print "mouse at ", p$(1), ",", p$(2)
```
### mouse message$

`mouse message$` senza una vista restituisce le stesse informazioni precedute dal
nome della vista sotto il puntatore: `"view:x:y:left:middle:right"`.

```basic
print mouse message$
```
### mouse set

`mouse set option$` cambia il puntatore. `"Hide"` lo nasconde, `"Show"` lo
riporta, `"Obscure"` lo nasconde finché non viene mosso, e le opzioni
`"CROSSHAIR"`, `"CROSSHAIR2"`, `"FACE"`, da `"CLOCK1"` a `"CLOCK6"` e `"WAIT"`
cambiano la sua forma.

```basic
mouse set "Hide"
sleep 2
mouse set "Show"
```
## Tastiera

### keyboard message$()

`keyboard message$(view$)` restituisce il tasto premuto mentre la vista aveva il
fuoco, o `""`. I tasti normali restituiscono se stessi, i tasti funzione
restituiscono da `f1` a `f24`, e i tasti speciali restituiscono `enter`,
`backspace`, `del`, `esc`, `pageup`, `pagedown` e `tab`. Date prima il fuoco alla
vista, così i widget di testo non vengono disturbati.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
option set "Main", "Focus", true
print keyboard message$("Main")
```
### shortcut

`shortcut view$, keys$, message$` invia un messaggio ogni volta che si preme una
combinazione di tasti mentre la vista ha il fuoco. L'ultima lettera è il tasto; `S`,
`C` e `O` prima di essa aggiungono Shift, Control e Option. Il tasto comando (Alt,
o Control se l'utente li ha scambiati) è sempre compreso. `"B"` è Alt-B, `"SQ"` è
Shift-Alt-Q.

```basic
window open 100, 100 to 300, 200, "Main", "Main"
shortcut "Main", "B", "About"
option set "Main", "Focus", true
if (instr(message$, "About")) alert "About this program", "Ok", "info"
```
Alt-X, Alt-C, Alt-V e Alt-A sono le scorciatoie del sistema per taglia, copia,
incolla e seleziona tutto, e Alt-W e Alt-Q chiudono la finestra e chiudono il
programma. Non date un altro significato a queste combinazioni: `shortcut` serve
per i tasti che il sistema non usa già. Per le operazioni standard, usate le voci
di menu con le scorciatoie convenzionali (vedi il
[capitolo 14](14-Menu.html#scorciatoie-e-localizzazione)), perché l'utente le può
vedere.

---------------------------------------------------------------
[Ritorno all'indice](./indice.html)

