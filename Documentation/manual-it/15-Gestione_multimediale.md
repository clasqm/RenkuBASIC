# 15\. Gestione multimediale

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](./indice.html)

---------------------------------------------------------------


## Bitmap

Una bitmap è una figura in memoria. Ci potete disegnare sopra con i comandi
`draw` e mostrarla in una vista con `draw bitmap`.

### bitmap

`bitmap width, height, id$` crea una bitmap di quella dimensione, riempita di
bianco trasparente.

```basic
bitmap 100, 100, "Tile"
draw set true, "HighSolidFill", "Tile"
draw circle 50, 50, 40, "Tile"
```
### bitmap color

`bitmap color x, y, id$, part$` restituisce il valore di rosso, verde o blu di un
pixel.

```basic
print bitmap color 50, 50, "Tile", "red"
```
### bitmap get

`bitmap get x1, y1 to x2, y2, target$, source$` copia un rettangolo da una bitmap
o da un canvas in una nuova bitmap.

`bitmap get size, bitmap$, file$` copia l'icona del Tracker di un file alla
dimensione quadrata data, per esempio 40 per 40×40 pixel.

`bitmap get bitmap$, option$, path$` copia un'icona: con `"Path"` l'icona grande di
un file (32×32), con `"Mime"` o `"Mime16"` l'icona 16×16 di un tipo MIME e con
`"Mime32"` l'icona 32×32.

`bitmap get bitmap$, "Width"` e `"Height"` restituiscono le dimensioni.

```basic
bitmap get "Icon", "mime32", "application/x-vnd.Be-MAIL"
print bitmap get "Icon", "width"
```
### bitmap image

`bitmap image file$, bitmap$` carica un file immagine in una nuova bitmap e
restituisce 0, o un valore diverso da zero se il file non si è potuto caricare.

```basic
err = bitmap image "/boot/home/picture.png", "Photo"
```
### bitmap save

`bitmap save bitmap$, file$, format$` scrive una bitmap su disco, sostituendo un
file esistente. Il formato è `"png"`, `"tiff"`, `"ppm"`, `"bmp"`, `"jpeg"` o
`"tga"`. Restituisce 0 se riesce.

```basic
bitmap 20, 20, "Sq"
draw rect 0, 0 to 19, 19, "Sq"
print bitmap save "Sq", "/boot/home/square.png", "png"
```
### bitmap remove

`bitmap remove bitmap$` libera una bitmap.

```basic
bitmap remove "Sq"
```
### screenshot

`screenshot x1, y1 to x2, y2, bitmap$` copia una parte del desktop in una nuova
bitmap.

```basic
screenshot 0, 0 to 200, 100, "Shot"
bitmap save "Shot", "/boot/home/shot.png", "png"
```
## Suono

### sound play, sound stop e sound wait

`sound play file$, loop` avvia un file audio e restituisce un id; `loop` uguale a 1
lo ripete. `sound stop id` lo ferma, `sound wait id` si blocca finché non è finito.
I formati supportati dal sistema, come WAV e MP3, funzionano tutti.

```basic
id = sound play "/boot/home/ding.wav", 0
sound wait id
```
### mediasound play e mediasound stop

`mediasound play file$` riproduce uno stream e restituisce un id, e
`mediasound stop id` lo ferma. Date al sistema un momento prima di fermare uno
stream:

```basic
id = mediasound play "/boot/home/tune.mp3"
sleep 3
mediasound stop id
```
### beep e bell

`beep` e `bell` fanno suonare una volta il campanello del sistema. Sono sinonimi.

```basic
beep
print "that was the bell"
```
Nota: la maggior parte dei computer di oggi non reagisce più a questa istruzione,
che poi è il carattere ASCII chr$(7). Al massimo la potete riconoscere come il
suono che il computer fa quando si avvia, anche se pure quello sembra sparire.
Resta in RenkuBASIC per compatibilità con il passato.

### loudness set

`loudness set n` imposta il volume del sistema. `peek("loudness")` lo rilegge.

```basic
loudness set -20
print peek("loudness")
```
### Progettare il suono

Il suono deve sostenere l'interfaccia, non decorarla: non tutti possono sentirlo
(può essere disattivato, o l'utente può essere sordo), quindi non mettete mai
informazioni essenziali solo nel suono, e non fate suonare il campanello a ogni
clic.

## Stampa

### printer

`printer job$, setup$, view$` manda una vista alla coda della stampante con il nome
`job$`. Un `setup$` vuoto chiede prima la configurazione della stampante; altrimenti
si usa il file salvato da `printer setup`. Usate nomi di lavoro brevi e senza barre.

Restituisce 0 se riesce, 1 se la configurazione della pagina è fallita, 2 se il
caricamento della configurazione è fallito, 3 se la vista non è stata trovata, 4 se
il lavoro non ha pagine e 5 se la stampa è stata annullata o è fallita.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
view 10, 10 to 190, 160, "Page", "Main"
draw set "bgcolor", 255, 255, 255, "Page"
draw text 20, 40, "Printed page", "Page"
print printer "My job", "", "Page"
```
Una vista bianca si stampa meglio, e i disegni trasparenti (`draw set alpha`) non
si stampano correttamente. Anche le immagini di `button image` e
`checkbox image` possono non stampare; usate `draw image` invece.

### printer setup

`printer setup file$` apre la configurazione della stampante e la salva in `file$`;
se l'utente annulla non viene scritto nulla. Deve essere aperta almeno una
finestra.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
printer setup "/boot/home/printer.conf"
```
---------------------------------------------------------------
[Ritorno all'indice](./indice.html)

