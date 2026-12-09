# 13\. Widget di elenco

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](./indice.html)

---------------------------------------------------------------

Quattro widget mostrano molte voci: la listbox (testo semplice), la dropbox (un
campo di scelta), la columnbox (una tabella con icone facoltative) e la treebox
(voci annidate).

## Caselle di elenco

### listbox

`listbox x1, y1 to x2, y2, id$, scrollbarType, view$` crea un elenco. Il tipo di
barra di scorrimento 0 è nessuna, 1 verticale, 2 orizzontale, 3 entrambe. Le
posizioni contano da 1.

L'elenco invia `id$:_Select:n` quando si sceglie una voce e `id$:_Invoke:n` quando
si fa doppio clic o si conferma con Invio.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
listbox 10, 10 to 290, 200, "List", 1, "Main"
listbox add "List", "Apple"
listbox add "List", "Banana"
if (instr(message$, "_Select")) print listbox get$ "List", listbox get "List"
```
### ![listbox](../manual-images/13.0.png)

**listbox add**

`listbox add id$, item$` aggiunge una voce in fondo; `listbox add id$, position,
item$` la inserisce a una posizione.

```basic
listbox add "List", "Cherry"
listbox add "List", 1, "Apricot"
```
### listbox get e listbox get$

`listbox get id$` restituisce il numero della voce scelta, o 0.
`listbox get$ id$, position` restituisce il testo di una voce.

```basic
listbox select "List", 2
print listbox get$ "List", 2
```
### listbox count, remove, clear e sort

`listbox count id$` restituisce il numero di voci. `listbox remove id$, position`
ne cancella una, `listbox clear id$` le cancella tutte, e `listbox sort id$` le
ordina alfabeticamente (quindi `"10"` viene prima di `"2"`). L'ordinamento toglie
la selezione.

```basic
listbox sort "List"
print listbox count "List"
```
### listbox select

`listbox select id$, position` sceglie una voce; 0 toglie la selezione. Questo
invia anche il messaggio di selezione.

```basic
listbox select "List", 1
```
## Caselle a comparsa

### dropbox

`dropbox x1, y1 to x2, y2, id$, label$, view$` crea un campo di menu: un'etichetta
e un pulsante che apre un elenco di scelte. Scegliere una voce invia il testo della
voce come messaggio.

```basic
window open 100, 100 to 400, 200, "Main", "Main"
dropbox 10, 10 to 190, 30, "Category", "Category:", "Main"
dropbox add "Category", "Audio"
dropbox add "Category", "Video"
if (instr(message$, "Category")) print dropbox get$ "Category", dropbox get "Category"
```
### ![dropbox](../manual-images/13.1.png)

**dropbox add, remove, clear e count**

`dropbox add id$, item$` aggiunge una voce in fondo; `item$` uguale a `"--"`
aggiunge un separatore. `dropbox remove id$, position` cancella una voce,
`dropbox clear id$` le cancella tutte e `dropbox count id$` ne restituisce il
numero. Le posizioni contano da **0**.

```basic
dropbox add "Category", "--"
dropbox add "Category", "Graphics"
print dropbox count "Category"
```
### dropbox get e get$

`dropbox get id$` restituisce la posizione della voce scelta, `dropbox get$ id$,
position` il suo testo. Una voce scelta viene segnalata nei messaggi con il suo
testo, non con il suo numero.

```basic
print dropbox get$ "Category", 0
```
### dropbox select

`dropbox select id$, position` sceglie una voce. Le posizioni contano da 0.

```basic
dropbox select "Category", 1
```
Notate che togliere la voce scelta seleziona quella vicina, e su questo cambiamento
non viene inviato nessun messaggio.

## Caselle a colonne

Una columnbox è una tabella: righe e colonne numerate, con testo, immagini o icone
nelle celle. Il programma non può ordinare righe e colonne; l'utente può ordinare
cliccando il titolo di una colonna, a meno che sia stato dato `"no-sorting"`.

### columnbox

`columnbox x1, y1 to x2, y2, id$, hasHScrollbar, options$, view$` crea la tabella.
Una columnbox ha sempre una barra di scorrimento verticale. Le opzioni, che si
possono combinare con virgole, sono `"movable"`, `"resizable"`, `"popup"`,
`"removable"`, `"no-sorting"` e `"no-border"`. Se le colonne si possono togliere,
ammettete `"popup"` così si possono riportare.

I messaggi sono `id$:_Select:row` e `id$:_Invoke:row`.

```basic
window open 100, 100 to 400, 400, "Main", "Main"
columnbox 10, 10 to 290, 290, "Table", true, "movable, resizable", "Main"
columnbox column "Table", "Name", 1, 140, 60, 120, "align-left"
columnbox column "Table", "Age", 2, 100, 40, 80, "align-right"
columnbox add "Table", 1, 1, 16, "Ada"
columnbox add "Table", 2, 1, 16, "36"
```
### ![columnbox](../manual-images/13.2.png)

**columnbox column**

`columnbox column id$, name$, number, maxWidth, minWidth, width, alignment$`
aggiunge una colonna. L'allineamento è `"align-left"`, `"align-center"` o
`"align-right"`. Le colonne devono esistere prima che si aggiungano elementi.

```basic
columnbox column "Table", "City", 3, 160, 60, 140, "align-left"
```
### columnbox add

`columnbox add id$, column, row, height, item$` mette un elemento in una cella,
creando la riga se serve; `height` è l'altezza della riga in pixel (14 o 16 per il
testo, 18 per le icone piccole). Un elemento già presente viene sovrascritto.

Un elemento può anche essere un'icona:

- `"__Icon__=file$"` mostra un file immagine;
- `"__Path__=file$"` mostra l'icona grande del Tracker di un file;
- `"__Mime__=signature$"` mostra l'icona piccola di un tipo MIME.

Questi identificatori distinguono le maiuscole dalle minuscole.

```basic
columnbox add "Table", 1, 2, 16, "Grace"
columnbox add "Table", 1, 3, 18, "__Mime__=application/x-person"
```
### columnbox get e get$

`columnbox get id$` restituisce il numero della riga scelta o 0.
`columnbox get$ id$, column, row` restituisce il testo di una cella
(l'identificatore e il file per le icone).

```basic
row = columnbox get "Table"
print columnbox get$ "Table", 1, row
```
### columnbox count e count column

`columnbox count id$` restituisce il numero di righe; `columnbox count column id$`
il numero di colonne.

```basic
print columnbox count "Table", columnbox count column "Table"
```
### columnbox remove e remove column

`columnbox remove id$, row` cancella una riga; `columnbox remove column id$,
number` cancella una colonna.

```basic
columnbox remove "Table", 2
```
### columnbox clear e select

`columnbox clear id$` toglie tutte le righe. `columnbox select id$, row` sceglie
una riga; 0 toglie la selezione.

```basic
columnbox select "Table", 1
```
### columnbox color

`columnbox color id$, part$, r, g, b` colora una parte: `"text"`, `"selection"`,
`"selection-text"`, `"non-focus-selection"`, `"row-divider"` o `"background"`.

```basic
columnbox color "Table", "selection", 200, 200, 255
```
## Caselle ad albero

### treebox

`treebox x1, y1 to x2, y2, id$, scrollbarType, view$` crea un elenco che può
mostrare elementi annidati.

```basic
window open 100, 100 to 400, 400, "Main", "Main"
treebox 10, 10 to 290, 290, "Tree", 1, "Main"
treebox add "Tree", "Fruit"
treebox add "Tree", "Fruit", "Apple", true
```
### ![treebox](../manual-images/13.3.png)

**treebox add**

`treebox add id$, item$` aggiunge un elemento di primo livello;
`treebox add id$, head$, item$, expanded` aggiunge un elemento sotto `head$`,
aperto o chiuso.

```basic
treebox add "Tree", "Fruit", "Banana", false
```
### treebox remove

`treebox remove id$, position` toglie una voce di primo livello;
`treebox remove id$, head$, item$` ne toglie una annidata.

```basic
treebox remove "Tree", "Fruit", "Banana"
```
### treebox get$, count, select e sort

`treebox get$ id$, position` restituisce una voce; `treebox count id$` il numero
di voci; `treebox select id$, position` ne sceglie una; `treebox sort id$` le
ordina alfabeticamente.

```basic
treebox sort "Tree"
print treebox get$ "Tree", 1
```
### treebox expand e collapse

`treebox expand id$, head$` apre un ramo, `treebox collapse id$, head$` lo chiude.

```basic
treebox collapse "Tree", "Fruit"
treebox expand "Tree", "Fruit"
```
### treebox clear

`treebox clear id$` toglie tutto l'albero.

```basic
treebox clear "Tree"
```
---------------------------------------------------------------
[Ritorno all'indice](./indice.html)

