# 15\. Gestion des médias

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](./index.html)

---------------------------------------------------------------


## Bitmap

Une bitmap est une image en mémoire. Vous pouvez y dessiner avec les commandes
`draw` et la montrer dans une vue avec `draw bitmap`.

### bitmap

`bitmap width, height, id$` crée une bitmap de cette taille, remplie de blanc
transparent.

```basic
bitmap 100, 100, "Tile"
draw set true, "HighSolidFill", "Tile"
draw circle 50, 50, 40, "Tile"
```
### bitmap color

`bitmap color x, y, id$, part$` renvoie la valeur de rouge, de vert ou de bleu
d'un pixel.

```basic
print bitmap color 50, 50, "Tile", "red"
```
### bitmap get

`bitmap get x1, y1 to x2, y2, target$, source$` copie un rectangle d'une bitmap
ou d'un canvas dans une nouvelle bitmap.

`bitmap get size, bitmap$, file$` copie l'icône du Tracker d'un fichier à la
taille carrée donnée, par exemple 40 pour 40×40 pixels.

`bitmap get bitmap$, option$, path$` copie une icône : avec `"Path"` la grande
icône d'un fichier (32×32), avec `"Mime"` ou `"Mime16"` l'icône 16×16 d'un type
MIME et avec `"Mime32"` l'icône 32×32.

`bitmap get bitmap$, "Width"` et `"Height"` renvoient les dimensions.

```basic
bitmap get "Icon", "mime32", "application/x-vnd.Be-MAIL"
print bitmap get "Icon", "width"
```
### bitmap image

`bitmap image file$, bitmap$` charge un fichier image dans une nouvelle bitmap et
renvoie 0, ou une valeur non nulle si le fichier n'a pas pu être chargé.

```basic
err = bitmap image "/boot/home/picture.png", "Photo"
```
### bitmap save

`bitmap save bitmap$, file$, format$` écrit une bitmap sur le disque, en
remplaçant un fichier existant. Le format est `"png"`, `"tiff"`, `"ppm"`,
`"bmp"`, `"jpeg"` ou `"tga"`. Elle renvoie 0 en cas de succès.

```basic
bitmap 20, 20, "Sq"
draw rect 0, 0 to 19, 19, "Sq"
print bitmap save "Sq", "/boot/home/square.png", "png"
```
### bitmap remove

`bitmap remove bitmap$` libère une bitmap.

```basic
bitmap remove "Sq"
```
### screenshot

`screenshot x1, y1 to x2, y2, bitmap$` copie une partie du bureau dans une
nouvelle bitmap.

```basic
screenshot 0, 0 to 200, 100, "Shot"
bitmap save "Shot", "/boot/home/shot.png", "png"
```
## Son

### sound play, sound stop et sound wait

`sound play file$, loop` lance un fichier son et renvoie un id ; `loop` égal à 1
le répète. `sound stop id` l'arrête, `sound wait id` se bloque jusqu'à la fin. Les
formats pris en charge par le système, comme WAV et MP3, marchent tous.

```basic
id = sound play "/boot/home/ding.wav", 0
sound wait id
```
### mediasound play et mediasound stop

`mediasound play file$` joue un flux et renvoie un id, et `mediasound stop id`
l'arrête. Laissez au système un moment avant d'arrêter un flux :

```basic
id = mediasound play "/boot/home/tune.mp3"
sleep 3
mediasound stop id
```
### beep et bell

`beep` et `bell` font sonner une fois la cloche du système. Ce sont des synonymes.

```basic
beep
print "that was the bell"
```
Note : la plupart des ordinateurs d'aujourd'hui ne réagissent plus à cette
instruction, qui est d'ailleurs le caractère ASCII chr$(7). Au mieux, vous la
reconnaîtrez comme le son que fait votre ordinateur au démarrage, même si cela
aussi semble disparaître. Elle reste en RenkuBASIC pour la compatibilité avec le
passé.

### loudness set

`loudness set n` fixe le volume du système. `peek("loudness")` le relit.

```basic
loudness set -20
print peek("loudness")
```
### Concevoir le son

Le son doit soutenir l'interface, pas la décorer : tout le monde ne peut pas
l'entendre (il peut être coupé, ou l'utilisateur peut être sourd), donc ne mettez
jamais d'information essentielle dans le son seul, et ne faites pas sonner la
cloche à chaque clic.

## Impression

### printer

`printer job$, setup$, view$` envoie une vue à la file de l'imprimante sous le nom
`job$`. Un `setup$` vide demande d'abord la configuration de l'imprimante ; sinon
le fichier enregistré par `printer setup` est utilisé. Utilisez des noms de
travail courts et sans barres obliques.

Elle renvoie 0 en cas de succès, 1 si la configuration de page a échoué, 2 si le
chargement de la configuration a échoué, 3 si la vue n'a pas été trouvée, 4 si le
travail n'a pas de pages et 5 si l'impression a été annulée ou a échoué.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
view 10, 10 to 190, 160, "Page", "Main"
draw set "bgcolor", 255, 255, 255, "Page"
draw text 20, 40, "Printed page", "Page"
print printer "My job", "", "Page"
```
Une vue blanche s'imprime le mieux, et les dessins transparents
(`draw set alpha`) ne s'impriment pas correctement. Les images de `button image`
et de `checkbox image` peuvent aussi ne pas s'imprimer ; utilisez `draw image` à
la place.

### printer setup

`printer setup file$` ouvre la configuration de l'imprimante et l'enregistre dans
`file$` ; rien n'est écrit si l'utilisateur annule. Au moins une fenêtre doit être
ouverte.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
printer setup "/boot/home/printer.conf"
```

---------------------------------------------------------------

[Retour à l'index](./index.html)

