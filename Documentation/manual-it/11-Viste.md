# 11\. Viste e disegno

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](./index.html)

---------------------------------------------------------------

Le viste dividono una finestra in aree. Ogni vista ha un id, un proprio sistema di
coordinate che parte da 0,0 nel suo angolo in alto a sinistra, e può contenere
disegni, widget e altre viste. La finestra stessa è una vista, e molti programmi
semplici si accontentano di disegnare i widget direttamente sulla finestra, ma
usare le viste come struttura intermedia ha dei vantaggi. Potete distruggere una
vista, con tutti i suoi widget, quando non vi serve più.

## view

`view x1, y1 to x2, y2, id$, parent$` crea una vista semplice dentro `parent$`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
view 10, 10 to 190, 180, "Area", "Main"
draw set "bgcolor", 220, 220, 255, "Area"
```
Questo è il tipo di vista più elementare: non dà alcuna indicazione visiva della
sua esistenza.

**view get**

`view get id$, option$` restituisce una proprietà: `"Position-X"`, `"Position-Y"`,
`"Width"`, `"Height"`, `"Exists"` o `"Focused"`. Le ultime due restituiscono 1 o 0.

```basic
print view get "Area", "Width"
print view get "Area", "Focused"
```
### view remove

`view remove id$` cancella una vista e tutto quello che contiene. La finestra
stessa non si può togliere così; usate `window close`. Togliere viste mentre
esistono menu o dropbox altrove può cancellare le loro informazioni interne, e una
vista che porta una scorciatoia di menu non va mai tolta. A differenza di un id$ di
finestra, un id$ di vista si può riusare dopo la rimozione.

```basic
view 10, 10 to 100, 100, "Temp", "Main"
view remove "Temp"
```
### view dropzone

`view dropzone id$` fa accettare a una vista i file trascinati su di essa. I
percorsi trascinati arrivano come messaggio, in ordine inverso quando si
trascinano più file.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
view 10, 10 to 190, 190, "Drop", "Main"
view dropzone "Drop"
if (instr(message$, "Drop")) print "a file was dropped on Drop"
```
### view scale

`view scale id$, option$, factor` scala una vista e tutto quello che è disegnato
dentro. Il fattore 1.0 è la dimensione normale.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
view 10, 10 to 190, 180, "Area", "Main"
draw rect 0, 0 to 100, 100, "Area"
view scale "Area", "Scale", 0.5
```
### view replicant

`view replicant id$` rende la vista `id$` un contenitore di replicanti. Un
replicante può quindi essere trascinato sulla vista. Il replicante resta nei
limiti della vista. La vista deve già esistere.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
view 10, 10 to 190, 190, "Shelf", "Main"
view replicant "Shelf"
```
## boxview

`boxview x1, y1 to x2, y2, id$, label$, lineType, parent$` crea una vista con un
bordo etichettato. Il tipo di linea 0 è nessun bordo, 1 una linea semplice e 2 una
linea elaborata. Se l'etichetta è vuota, non viene mostrata nessuna etichetta.
L'area utilizzabile della boxview comincia un po' dentro la cornice, così il
disegno non può coprire il bordo, e i figli usano coordinate relative a quella
area interna.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
boxview 10, 10 to 190, 190, "Box", "Options", 0, "Main"
```
### boxview set

`boxview set id$, option$, value$` cambia l'etichetta o il tipo di linea
(`"Label"` o `"Line"`).

```basic
boxview set "Box", "Label", "Settings"
boxview set "Box", "Line", "1"
```
![boxview](../manual-images/11.0.png)

Una boxview si toglie con `view remove`.

## canvas

`canvas x1, y1 to x2, y2, id$, parent$` è una vista che disegna in una bitmap,
quindi non sfarfalla mai e non ha bisogno di `draw flush`. Ha una dimensione
fissa, non si può ridimensionare, e parte bianca, con il nero come colore di
disegno predefinito. `draw flush` non può pulire un canvas: il disegno va diritto
nella bitmap, quindi non c'è coda da svuotare.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
canvas 10, 10 to 190, 190, "Pad", "Main"
draw circle 90, 90, 60, "Pad"
```
![canvas](../manual-images/11.14.png)

**layout**

`layout layout$, view$` imposta il comportamento al ridimensionamento dei widget
creati dopo questo comando nella finestra della vista; i disegni non ne sono
toccati.

- `"Standard"`: i widget seguono i bordi in basso e a destra, tranne listbox e
  campi di testo, che seguono tutti i lati;
- `"All"`: seguono tutti i lati e si ridimensionano;
- `"None"`: seguono i bordi in alto e a sinistra;
- una combinazione di una parte orizzontale e una verticale, in quest'ordine:
  `"Left"`, `"Right"`, `"Left, Right"`, `"H-Center"`, e `"Top"`, `"Bottom"`,
  `"Top, Bottom"`, `"V-Center"`, per esempio `"Right, Top"`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
layout "All", "Main"
button 10, 10 to 100, 40, "Ok", "Ok", "Main"
```
## Barre di scorrimento

`scrollbar id$, type, view$` rende scorrevole una vista. `scrollbar get`
restituisce la posizione, e `scrollbar set` cambia bordo, posizione, intervallo e
passo.

```basic
window open 100, 100 to 300, 300, "MainWindow", "Main"
view 0,0 to 185,200, "Main", "MainWindow"
scrollbar "Box", 1, "Main"
print scrollbar get "Box", "Vertical"
```
![Una vista con una barra di scorrimento](../manual-images/11.1.png)

Come si vede dall'esempio qui sopra, la vostra vista deve lasciare un po' di spazio
(circa 15 pixel) per la barra di scorrimento: questa sta attaccata al lato (o al
fondo) invece di far parte della vista stessa.

`scrollbar set` accetta un'opzione per il bordo (`"no-border"`, `"plain-border"`,
`"fancy-border"`) oppure una delle opzioni `"Vertical Position"`,
`"Horizontal Position"`, `"Vertical Range"` con un minimo e un massimo,
`"Horizontal Range"`, `"Vertical Steps"` e `"Horizontal Steps"` con un passo
piccolo e uno grande. I valori predefiniti sono posizione 0, intervallo 1000 e
passi 1 e 10.

```basic
scrollbar set "Box", "plain-border"
scrollbar set "Box", "Vertical Range", 0, 500
scrollbar set "Box", "Vertical Steps", 5, 50
```
Anche se una finestra è un tipo di vista, non potete aggiungere una barra di
scorrimento direttamente a una finestra.

Pensate bene se volete davvero far scorrere la vostra vista. È una cosa difficile
da fare bene e potete ritrovarvi con una barra di scorrimento in mezzo alla
finestra dopo che l'utente l'ha ridimensionata. Se la vostra finestra non è
abbastanza grande per tutti i widget, forse dovreste dividerla in una vista a
schede (vedi sotto). Anche molti widget hanno barre di scorrimento proprie.

## Viste divise

`splitview x1, y1 to x2, y2, id$, vertical, normalStyle, parent$` crea due viste,
`id$1` e `id$2`, separate da un divisore trascinabile. `vertical` sceglie un
divisore verticale (affiancate), `normalStyle` un divisore spesso.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
splitview 10, 10 to 390, 290, "Split", true, true, "Main"
draw set "bgcolor", 220, 220, 255, "Split1"
draw set "bgcolor", 255, 240, 220, "Split2"
```
![splitview](../manual-images/11.2.png)

`splitview get id$, "Divider"` restituisce la posizione del divisore;
`splitview set id$, "Divider", position` lo sposta, e
`splitview set id$, "MinimumSizes", a, b` limita quanto può spostarsi.

```basic
splitview set "Split", "Divider", 100
print splitview get "Split", "Divider"
```
## Viste sovrapposte

`stackview x1, y1 to x2, y2, id$, count, parent$` crea `count` viste una sopra
l'altra, chiamate `id$1`, `id$2` e così via. Solo una è visibile.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
stackview 10, 10 to 390, 290, "Stack", 3, "Main"
draw set "bgcolor", 255, 200, 200, "Stack1"
draw text 20, 40, "first", "Stack1"
```
![stackview](../manual-images/11.3.png)

`stackview set id$, n` mostra la vista `n`; `stackview get id$` restituisce il
numero della vista visibile, contando da 1.

```basic
stackview set "Stack", 2
print stackview get "Stack"
```
## Viste a schede

`tabview x1, y1 to x2, y2, id$, position$, parent$` crea una vista a schede; le
schede possono stare in `"top"`, `"bottom"`, `"left"` o `"right"`. Aggiungete
schede con `tabview add id$, tabName$`, che crea anche una vista `id$1`, `id$2`,
... per il contenuto di ogni scheda.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
tabview 10, 10 to 390, 290, "Tabs", "top", "Main"
tabview add "Tabs", "First"
tabview add "Tabs", "Second"
draw text 20, 40, "content", "Tabs1"
```
![tabview](../manual-images/11.4.png)

`tabview set id$, n` seleziona una scheda, `tabview get id$` restituisce quella
attuale.

```basic
tabview set "Tabs", 2
print tabview get "Tabs"
```
## Disegno

Tutti i comandi di disegno prendono alla fine un obiettivo: una vista, un canvas o
una bitmap. Le coordinate sono relative all'obiettivo.

### draw set

`draw set` cambia colori, trasparenza, stile di riempimento e carattere.

I colori sono `"bgcolor"`, `"lowcolor"` e `"highcolor"`, ognuno seguito dai valori
di rosso, verde e blu da 0 a 255:

```basic
window open 100, 100 to 300, 300, "Main", "Main"
draw set "bgcolor", 0, 0, 100, "Main"
draw set "highcolor", 255, 255, 0, "Main"
draw text 20, 80, "yellow on blue", "Main"
```
`draw set alpha, n` (da 0 trasparente a 255 opaco) riguarda le primitive di
disegno, non le immagini; il disegno trasparente non viene stampato
correttamente.

`draw set stroke, pattern$, target$` sceglie contorno (`true`) o riempimento
(`false`) e uno dei motivi `"HighSolidFill"`, `"LowSolidFill"`, `"CheckeredFill"`,
oppure un motivo personalizzato di 8×8 fatto di otto caratteri ASCII.

`draw set font$, target$` imposta il carattere del disegno, o come
`"Family, Style, Size, Option, Rotation, Shear"` (option è uno tra `bold`,
`italic`, `outlined`, `underscore`, `strikeout`, `regular`; la rotazione è in
gradi; lo shear va da 45 a 135) oppure come scorciatoia per un carattere di
sistema:

- `"system-plain"`, `"system-bold"`, `"system-fixed"`
- `"system-italic"`, `"system-underline"`, `"system-strikeout"`
- `"system-plain-double"`, `"system-bold-double"`, `"system-fixed-double"`
- `"system-italic-double"`, `"system-underline-double"`,
  `"system-strikeout-double"`

Le scorciatoie italic, underline e strikeout usano il carattere semplice di
sistema con quello stile. Le scorciatoie `-double` usano il doppio della
dimensione del carattere di base. Le stesse scorciatoie funzionano anche con
`textedit set` per il carattere di un textedit.

```basic
draw set "bgcolor", 0, 0, 100, "Main"
draw set "lowcolor", 0, 0, 100, "Main"
draw set "highcolor", 255, 255, 0, "Main"
draw set "Zurich, Roman, 25", "Main"
draw text 20, 80, "RenkuBASIC", "Main"
```
### draw dot

`draw dot x, y, target$` disegna un pixel.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
for i = 0 to 280
    draw dot i, 100 + 50 * sin(i / 20), "Main"
next i
```
![draw dot](../manual-images/11.5.png)

### draw line

`draw line x1, y1 to x2, y2, target$` disegna una linea retta.

```
window open 100, 100 to 400, 300, "Main", "Main"
draw line 10, 10 to 280, 180, "Main"
```
![draw line](../manual-images/11.6.png)

### draw rect e draw roundrect

`draw rect x1, y1 to x2, y2, target$` disegna un rettangolo. `draw roundrect x1,
y1 to x2, y2, rx, ry, target$` arrotonda i suoi angoli.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw rect 10, 10 to 100, 60, "Main"
draw roundrect 120, 10 to 220, 60, 10, 10, "Main"
```
![draw rect](../manual-images/11.7.png)

### draw circle e draw ellipse

`draw circle x, y, radius, target$` disegna un cerchio intorno a `(x, y)`.
`draw ellipse x, y, radiusX, radiusY, target$` disegna un'ellisse.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw circle 80, 100, 50, "Main"
draw ellipse 200, 100, 60, 30, "Main"
```
![draw circle](../manual-images/11.8.png)

### **draw arc**

`draw arc x, y, rx, ry, startAngle, span, target$` disegna una parte di
un'ellisse. Gli angoli sono in gradi, in senso antiorario, con 0 a destra.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw arc 140, 100, 80, 80, 270, 90, "Main"
```
![draw arc](../manual-images/11.9.png)

### draw curve

`draw curve x1, y1, x2, y2, x3, y3, x4, y4, target$` disegna una curva di Bézier
attraverso quattro punti di controllo.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw curve 10, 150, 75, 60, 150, 20, 250, 140, "Main"
```
![draw curve](../manual-images/11.10.png)

### draw triangle e draw polygon

`draw triangle x1, y1, x2, y2, x3, y3, target$` disegna un triangolo.
`draw polygon x1, y1, x2, y2, x3, y3, x4, y4, target$` disegna un poligono di al
massimo quattro punti (i punti non usati si danno come 0, 0).

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw triangle 40, 60, 80, 20, 120, 60, "Main"
draw polygon 150, 60, 190, 20, 230, 60, 190, 100, "Main"
```
![draw triangle](../manual-images/11.11.png)

### draw text

`draw text x, y, text$, target$` disegna del testo con la linea di base a sinistra
in `(x, y)`. Il testo è antialiased con il lowcolor, quindi impostate il lowcolor
al colore di sfondo per un testo nitido.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw set "bgcolor", 255, 200, 200, "Main"
draw set "lowcolor", 255, 200, 200, "Main"
draw set "highcolor", 0, 0, 0, "Main"
draw text 20, 50, "Drawn text", "Main"
```
![draw text](../manual-images/11.12.png)

### draw get e draw get$

`draw get "Text-Width", text$, target$` restituisce la larghezza di una stringa
con il carattere attuale; `draw get "Max-Text-Height", target$` l'altezza massima
del carattere, compresa la parte sotto la linea di base.

`draw get$ "FontFamily"` restituisce tutte le famiglie di caratteri, separate da
`|`; `draw get$ family$` restituisce gli stili disponibili per una famiglia.

```basic
w = draw get "Text-Width", "Hello", "Main"
h = draw get "Max-Text-Height", "Main"
print w, "x", h
```
### draw flush

`draw flush target$` pulisce tutto quello che è disegnato in una vista. Non
funziona su canvas o bitmap, e non tocca i widget.

```basic
draw line 0, 0 to 100, 100, "Main"
draw flush "Main"
```
### draw image

`draw image x, y, file$, target$` carica un file immagine e lo disegna alla sua
dimensione; con `to x2, y2` viene scalato per entrare in quel rettangolo. Una
coordinata -1 conserva le proporzioni, e -1 per entrambe le coordinate vuol dire
nessuna scalatura.

La funzione restituisce 0 se riesce, 1 se il file non è stato trovato, 2 se il
sistema non ha un traduttore per il formato, 3 se la traduzione è fallita, e 4 se
la bitmap non si è potuta staccare.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
err = draw image 10, 10 to 290,190, "engl_003.jpg", "Main"
if (err) print "could not load the picture: ", err
```
![draw image](../manual-images/11.13.png)

### draw bitmap

`draw bitmap x, y, bitmap$, mode$, target$` disegna una bitmap. `mode$` è `"Copy"`,
che ignora la trasparenza, o `"Alpha"`, che la rispetta. La forma con `to x2, y2`
scala la bitmap, con le stesse regole di -1 di `draw image`.

```basic
draw bitmap 10, 10, "Picture", "Alpha", "Main"
```
Le bitmap stesse si creano e si riempiono nel
[capitolo 15](15-Gestione_multimediale.html#bitmap).

---------------------------------------------------------------

[Ritorno all'indice](./index.html)

