# 15\. Manejo de medios

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](./index.html)

---------------------------------------------------------------


## Mapas de bits

Un mapa de bits es una imagen en memoria. Puede dibujar en él con los comandos
`draw` y mostrarlo en una vista con `draw bitmap`.

### bitmap

`bitmap width, height, id$` crea un mapa de bits de ese tamaño, lleno de blanco
transparente.

```basic
bitmap 100, 100, "Tile"
draw set true, "HighSolidFill", "Tile"
draw circle 50, 50, 40, "Tile"
```
### bitmap color

`bitmap color x, y, id$, part$` devuelve el valor de rojo, verde o azul de un píxel.

```basic
print bitmap color 50, 50, "Tile", "red"
```
### bitmap get

`bitmap get x1, y1 to x2, y2, target$, source$` copia un rectángulo de un mapa de
bits o canvas a un nuevo mapa de bits.

`bitmap get size, bitmap$, file$` copia el icono de Tracker de un archivo en el
tamaño cuadrado dado, p. ej. 40 para 40×40 píxeles.

`bitmap get bitmap$, option$, path$` copia un icono: con `"Path"` el icono grande de
un archivo (32×32), con `"Mime"` o `"Mime16"` el icono de 16×16 de un tipo MIME y
con `"Mime32"` el icono de 32×32.

`bitmap get bitmap$, "Width"` y `"Height"` devuelven las dimensiones.

```basic
bitmap get "Icon", "mime32", "application/x-vnd.Be-MAIL"
print bitmap get "Icon", "width"
```
### bitmap image

`bitmap image file$, bitmap$` carga un archivo de imagen en un nuevo mapa de bits y
devuelve 0, o distinto de cero si el archivo no se pudo cargar.

```basic
err = bitmap image "/boot/home/picture.png", "Photo"
```
### bitmap save

`bitmap save bitmap$, file$, format$` escribe un mapa de bits en disco, reemplazando
un archivo existente. El formato es `"png"`, `"tiff"`, `"ppm"`, `"bmp"`, `"jpeg"` o
`"tga"`. Devuelve 0 si tiene éxito.

```basic
bitmap 20, 20, "Sq"
draw rect 0, 0 to 19, 19, "Sq"
print bitmap save "Sq", "/boot/home/square.png", "png"
```
### bitmap remove

`bitmap remove bitmap$` libera un mapa de bits.

```basic
bitmap remove "Sq"
```
### screenshot

`screenshot x1, y1 to x2, y2, bitmap$` copia parte del escritorio a un nuevo mapa de
bits.

```basic
screenshot 0, 0 to 200, 100, "Shot"
bitmap save "Shot", "/boot/home/shot.png", "png"
```
## Sonido

### sound play, sound stop y sound wait

`sound play file$, loop` inicia un archivo de sonido y devuelve un id; `loop` de 1
lo repite. `sound stop id` lo detiene, `sound wait id` se bloquea hasta que ha
terminado. Los formatos que admite el sistema, como WAV y MP3, funcionan todos.

```basic
id = sound play "/boot/home/ding.wav", 0
sound wait id
```
### mediasound play y mediasound stop

`mediasound play file$` reproduce un flujo y devuelve un id, y `mediasound stop id`
lo detiene. Dé al sistema un momento antes de detener un flujo:

```basic
id = mediasound play "/boot/home/tune.mp3"
sleep 3
mediasound stop id
```
### beep y bell

`beep` y `bell` hacen sonar la campana del sistema una vez. Son sinónimos.

```basic
beep
print "that was the bell"
```
Nota: la mayoría de las computadoras hoy en día ya no reaccionan a esta
instrucción, que es ASCII chr$(7), por cierto. Como mucho, puede reconocerla como
el sonido que hace su computadora al arrancar, aunque incluso eso parece estar
desapareciendo. Permanece en RenkuBASIC por compatibilidad con versiones
anteriores.

### loudness set

`loudness set n` fija el volumen del sistema. `peek("loudness")` lo lee de vuelta.

```basic
loudness set -20
print peek("loudness")
```
### Diseño de sonido

El sonido debe apoyar la interfaz, no decorarla: no todo el mundo puede oírlo
(puede estar silenciado, o el usuario puede ser sordo), así que nunca ponga
información esencial solo en el sonido, y no haga sonar la campana en cada clic.

## Impresión

### printer

`printer job$, setup$, view$` envía una vista a la cola de impresión con el nombre
`job$`. Un `setup$` vacío pide primero la configuración de la impresora; si no, se
usa el archivo guardado por `printer setup`. Use nombres de trabajo cortos sin
barras.

Devuelve 0 si tuvo éxito, 1 si falló la configuración de página, 2 si falló la
carga de la configuración, 3 si no se encontró la vista, 4 si el trabajo no tiene
páginas y 5 si la impresión se canceló o falló.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
view 10, 10 to 190, 160, "Page", "Main"
draw set "bgcolor", 255, 255, 255, "Page"
draw text 20, 40, "Printed page", "Page"
print printer "My job", "", "Page"
```
Una vista blanca se imprime mejor, y los dibujos transparentes
(`draw set alpha`) no se imprimen correctamente. Las imágenes de `button image` y
`checkbox image` también pueden fallar al imprimirse; use `draw image` en su lugar.

### printer setup

`printer setup file$` abre la configuración de la impresora y la guarda en `file$`;
no se escribe nada si el usuario cancela. Debe haber al menos una ventana abierta.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
printer setup "/boot/home/printer.conf"
```
---------------------------------------------------------------

[Volver al índice](./index.html)
