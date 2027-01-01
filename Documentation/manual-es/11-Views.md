# 11\. Vistas y dibujo

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](./index.html)

---------------------------------------------------------------

Las vistas dividen una ventana en áreas. Cada vista tiene un id, su propio sistema
de coordenadas que empieza en 0,0 en su esquina superior izquierda, y puede contener
dibujos, widgets y más vistas. La ventana misma es una vista, y muchos programas
sencillos se arreglan dibujando widgets directamente en la ventana. Pero hay
ventajas en usar vistas como estructura intermedia. Puede destruir una vista, con
todos sus widgets, cuando ya no la necesita.

## view

`view x1, y1 to x2, y2, id$, parent$` crea una vista simple dentro de `parent$`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
view 10, 10 to 190, 180, "Area", "Main"
draw set "bgcolor", 220, 220, 255, "Area"
```
Este es el tipo más básico de vista: no da ninguna indicación visual de que existe.

**view get**

`view get id$, option$` devuelve una propiedad: `"Position-X"`, `"Position-Y"`,
`"Width"`, `"Height"`, `"Exists"` o `"Focused"`. Las dos últimas devuelven 1 o 0.

```basic
print view get "Area", "Width"
print view get "Area", "Focused"
```
### view remove

`view remove id$` borra una vista y todo lo que hay en ella. La ventana misma no se
puede quitar así; use `window close`. Quitar vistas mientras existen menús o
desplegables en otros lugares puede vaciar su información interna, y una vista que
lleva un atajo de menú nunca debe quitarse. A diferencia de un id$ de ventana, un
id$ de vista se puede volver a usar después de quitarla.

```basic
view 10, 10 to 100, 100, "Temp", "Main"
view remove "Temp"
```
### view dropzone

`view dropzone id$` hace que una vista acepte archivos soltados sobre ella. Las
rutas soltadas llegan como un mensaje, en orden inverso cuando se sueltan varios
archivos.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
view 10, 10 to 190, 190, "Drop", "Main"
view dropzone "Drop"
if (instr(message$, "Drop")) print "a file was dropped on Drop"
```
### view scale

`view scale id$, option$, factor` escala una vista y todo lo dibujado en ella. El
factor 1.0 es el tamaño normal.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
view 10, 10 to 190, 180, "Area", "Main"
draw rect 0, 0 to 100, 100, "Area"
view scale "Area", "Scale", 0.5
```
### view replicant

`view replicant id$` convierte la vista `id$` en un contenedor de replicantes. Un
replicante se puede arrastrar entonces a la vista. El replicante permanece dentro
de los límites de la vista. La vista debe existir ya.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
view 10, 10 to 190, 190, "Shelf", "Main"
view replicant "Shelf"
```



## boxview

`boxview x1, y1 to x2, y2, id$, label$, lineType, parent$` crea una vista con un
borde etiquetado. El tipo de línea 0 es sin borde, 1 una línea simple y 2 una línea
decorada. Si la etiqueta está vacía, no se muestra ninguna. El área utilizable de
la boxview empieza un poco dentro de su marco para que el dibujo no cubra el borde,
y los hijos usan coordenadas relativas a esa área interior.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
boxview 10, 10 to 190, 190, "Box", "Options", 0, "Main"
```
### boxview set

`boxview set id$, option$, value$` cambia la `"Label"` o el tipo `"Line"`.

```basic
boxview set "Box", "Label", "Settings"
boxview set "Box", "Line", "1"
```
![boxview](../manual-images/11.0.png)

Una boxview se quita con `view remove`.

## canvas

`canvas x1, y1 to x2, y2, id$, parent$` es una vista que dibuja en un mapa de bits,
así que nunca parpadea y no necesita `draw flush`. Tiene un tamaño fijo, no se puede
redimensionar, y empieza blanca, con negro como color de dibujo predeterminado.
`draw flush` no puede limpiar un canvas: el dibujo va directo al mapa de bits, así
que no hay cola que limpiar.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
canvas 10, 10 to 190, 190, "Pad", "Main"
draw circle 90, 90, 60, "Pad"
```
![canvas](../manual-images/11.14.png)

**layout**

`layout layout$, view$` fija el comportamiento de redimensionado de los widgets
creados después de este comando en la ventana de la vista; los dibujos no se ven
afectados.

- `"Standard"`: los widgets siguen los bordes inferior y derecho, excepto los
  cuadros de lista y las ediciones de texto, que siguen todos los lados;
- `"All"`: siguen todos los lados y se redimensionan;
- `"None"`: siguen los bordes superior e izquierdo;
- una combinación de una parte horizontal y una vertical, en ese orden: `"Left"`,
  `"Right"`, `"Left, Right"`, `"H-Center"`, y `"Top"`, `"Bottom"`,
  `"Top, Bottom"`, `"V-Center"`, p. ej. `"Right, Top"`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
layout "All", "Main"
button 10, 10 to 100, 40, "Ok", "Ok", "Main"
```
## Barras de desplazamiento

`scrollbar id$, type, view$` hace que una vista se pueda desplazar. `scrollbar get`
devuelve la posición, y `scrollbar set` cambia borde, posición, rango y tamaños de
paso.

```basic
window open 100, 100 to 300, 300, "MainWindow", "Main"
view 0,0 to 185,200, "Main", "MainWindow"
scrollbar "Box", 1, "Main"
print scrollbar get "Box", "Vertical"
```
![Una vista con una barra de desplazamiento](../manual-images/11.1.png)

Como puede ver en el ejemplo de arriba, su vista necesita dejar algo de espacio
(unos 15 píxeles) para la barra de desplazamiento: está pegada al lado (o al fondo)
en lugar de ser parte de la vista misma.

`scrollbar set` acepta una opción de borde (`"no-border"`, `"plain-border"`,
`"fancy-border"`) o una de las opciones `"Vertical Position"`, `"Horizontal
Position"`, `"Vertical Range"` con un mínimo y un máximo, `"Horizontal Range"`,
`"Vertical Steps"` y `"Horizontal Steps"` con pasos pequeños y grandes. Los valores
predeterminados son posición 0, rango 1000 y pasos 1 y 10.

```basic
scrollbar set "Box", "plain-border"
scrollbar set "Box", "Vertical Range", 0, 500
scrollbar set "Box", "Vertical Steps", 5, 50
```
Aunque una ventana es un tipo de vista, no puede añadir una barra de desplazamiento
directamente a una ventana.

Piense bien si realmente quiere desplazar su vista. Es algo difícil de hacer bien y
puede acabar con una barra de desplazamiento en medio de una ventana después de que
el usuario la redimensione. Si su ventana no es lo bastante grande para todos sus
widgets, tal vez debería dividirla en una vista con pestañas (vea abajo). Muchos
widgets también tienen sus propias barras de desplazamiento.

## Vistas divididas

`splitview x1, y1 to x2, y2, id$, vertical, normalStyle, parent$` crea dos vistas,
`id$1` e `id$2`, separadas por un divisor arrastrable. `vertical` elige un divisor
vertical (lado a lado), `normalStyle` un divisor grueso.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
splitview 10, 10 to 390, 290, "Split", true, true, "Main"
draw set "bgcolor", 220, 220, 255, "Split1"
draw set "bgcolor", 255, 240, 220, "Split2"
```
![splitview](../manual-images/11.2.png)

`splitview get id$, "Divider"` devuelve la posición del divisor;
`splitview set id$, "Divider", position` lo mueve, y
`splitview set id$, "MinimumSizes", a, b` limita cuánto puede moverse.

```basic
splitview set "Split", "Divider", 100
print splitview get "Split", "Divider"
```
## Vistas apiladas

`stackview x1, y1 to x2, y2, id$, count, parent$` crea `count` vistas una encima de
otra, llamadas `id$1`, `id$2`, etc. Solo una es visible.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
stackview 10, 10 to 390, 290, "Stack", 3, "Main"
draw set "bgcolor", 255, 200, 200, "Stack1"
draw text 20, 40, "first", "Stack1"
```
![stackview](../manual-images/11.3.png)

`stackview set id$, n` muestra la vista `n`; `stackview get id$` devuelve el número
de la vista visible, contando desde 1.

```basic
stackview set "Stack", 2
print stackview get "Stack"
```
## Vistas con pestañas

`tabview x1, y1 to x2, y2, id$, position$, parent$` crea una vista con pestañas; las
pestañas pueden estar en `"top"`, `"bottom"`, `"left"` o `"right"`. Añada pestañas
con `tabview add id$, tabName$`, que también crea las vistas `id$1`, `id$2`, ... para
el contenido de cada pestaña.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
tabview 10, 10 to 390, 290, "Tabs", "top", "Main"
tabview add "Tabs", "First"
tabview add "Tabs", "Second"
draw text 20, 40, "content", "Tabs1"
```
![tabview](../manual-images/11.4.png)

`tabview set id$, n` selecciona una pestaña, `tabview get id$` devuelve la actual.

```basic
tabview set "Tabs", 2
print tabview get "Tabs"
```
## Dibujo

Todos los comandos de dibujo llevan un destino al final: una vista, un canvas o un
mapa de bits. Las coordenadas son relativas al destino.

### draw set

`draw set` cambia colores, transparencia, el estilo de relleno y la fuente.

Los colores son `"bgcolor"`, `"lowcolor"` y `"highcolor"`, cada uno seguido de
valores de rojo, verde y azul de 0 a 255:

```basic
window open 100, 100 to 300, 300, "Main", "Main"
draw set "bgcolor", 0, 0, 100, "Main"
draw set "highcolor", 255, 255, 0, "Main"
draw text 20, 80, "yellow on blue", "Main"
```
`draw set alpha, n` (0 transparente a 255 opaco) afecta a las primitivas de dibujo,
no a las imágenes; el dibujo transparente no se imprime correctamente.

`draw set stroke, pattern$, target$` elige contorno (`true`) o relleno (`false`) y
uno de los patrones `"HighSolidFill"`, `"LowSolidFill"`, `"CheckeredFill"`, o un
patrón personalizado de 8×8 con ocho caracteres ASCII.

`draw set font$, target$` fija la fuente de dibujo, ya sea
`"Family, Style, Size, Option, Rotation, Shear"` (option uno de `bold`, `italic`,
`outlined`, `underscore`, `strikeout`, `regular`; rotación en grados; shear de 45 a
135) o un atajo de fuente del sistema:

- `"system-plain"`, `"system-bold"`, `"system-fixed"`
- `"system-italic"`, `"system-underline"`, `"system-strikeout"`
- `"system-plain-double"`, `"system-bold-double"`, `"system-fixed-double"`
- `"system-italic-double"`, `"system-underline-double"`,
  `"system-strikeout-double"`

Los atajos de italic, underline y strikeout usan la fuente simple del sistema con
ese estilo. Los atajos `-double` usan el doble del tamaño de su fuente base. Los
mismos atajos también funcionan con `textedit set` para la fuente de una edición de
texto.

```basic
draw set "bgcolor", 0, 0, 100, "Main"
draw set "lowcolor", 0, 0, 100, "Main"
draw set "highcolor", 255, 255, 0, "Main"
draw set "Zurich, Roman, 25", "Main"
draw text 20, 80, "RenkuBASIC", "Main"
```
### draw dot

`draw dot x, y, target$` dibuja un píxel.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
for i = 0 to 280
    draw dot i, 100 + 50 * sin(i / 20), "Main"
next i
```
![draw dot](../manual-images/11.5.png)

### draw line

`draw line x1, y1 to x2, y2, target$` dibuja una línea recta.

```
window open 100, 100 to 400, 300, "Main", "Main"
draw line 10, 10 to 280, 180, "Main"
```
![draw line](../manual-images/11.6.png)

### draw rect y draw roundrect

`draw rect x1, y1 to x2, y2, target$` dibuja un rectángulo.
`draw roundrect x1, y1 to x2, y2, rx, ry, target$` redondea sus esquinas.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw rect 10, 10 to 100, 60, "Main"
draw roundrect 120, 10 to 220, 60, 10, 10, "Main"
```
![draw rect](../manual-images/11.7.png)

### draw circle y draw ellipse

`draw circle x, y, radius, target$` dibuja un círculo alrededor de `(x, y)`.
`draw ellipse x, y, radiusX, radiusY, target$` dibuja una elipse.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw circle 80, 100, 50, "Main"
draw ellipse 200, 100, 60, 30, "Main"
```
![draw circle](../manual-images/11.8.png)

### **draw arc**

`draw arc x, y, rx, ry, startAngle, span, target$` dibuja parte de una elipse. Los
ángulos están en grados, en sentido contrario a las agujas del reloj, con 0 a la
derecha.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw arc 140, 100, 80, 80, 270, 90, "Main"
```
![draw arc](../manual-images/11.9.png)

### draw curve

`draw curve x1, y1, x2, y2, x3, y3, x4, y4, target$` dibuja una curva Bézier a
través de cuatro puntos de control.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw curve 10, 150, 75, 60, 150, 20, 250, 140, "Main"
```
![draw curve](../manual-images/11.10.png)

### draw triangle y draw polygon

`draw triangle x1, y1, x2, y2, x3, y3, target$` dibuja un triángulo.
`draw polygon x1, y1, x2, y2, x3, y3, x4, y4, target$` dibuja un polígono de hasta
cuatro puntos (los puntos no usados se dan como 0, 0).

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw triangle 40, 60, 80, 20, 120, 60, "Main"
draw polygon 150, 60, 190, 20, 230, 60, 190, 100, "Main"
```
![draw triangle](../manual-images/11.11.png)

### draw text

`draw text x, y, text$, target$` dibuja texto con su línea base izquierda en
`(x, y)`. El texto usa suavizado antialias con el lowcolor, así que fije el lowcolor
al color de fondo para un texto nítido.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw set "bgcolor", 255, 200, 200, "Main"
draw set "lowcolor", 255, 200, 200, "Main"
draw set "highcolor", 0, 0, 0, "Main"
draw text 20, 50, "Drawn text", "Main"
```
![draw text](../manual-images/11.12.png)

### draw get y draw get$

`draw get "Text-Width", text$, target$` devuelve el ancho de una cadena en la fuente
actual; `draw get "Max-Text-Height", target$` la altura máxima de la fuente,
incluida la parte bajo la línea base.

`draw get$ "FontFamily"` devuelve todas las familias de fuentes, separadas por `|`;
`draw get$ family$` devuelve los estilos disponibles para una familia.

```basic
w = draw get "Text-Width", "Hello", "Main"
h = draw get "Max-Text-Height", "Main"
print w, "x", h
```
### draw flush

`draw flush target$` limpia todo lo dibujado en una vista. No funciona en canvas ni
en mapas de bits, y no afecta a los widgets.

```basic
draw line 0, 0 to 100, 100, "Main"
draw flush "Main"
```
### draw image

`draw image x, y, file$, target$` carga un archivo de imagen y lo dibuja a su propio
tamaño; con `to x2, y2` se escala para caber en ese rectángulo. Una coordenada -1
conserva la proporción de aspecto, y -1 en ambas coordenadas significa sin escalado
alguno.

La función devuelve 0 si tuvo éxito, 1 si no se encontró el archivo, 2 si el sistema
no tiene traductor para el formato, 3 si falló la traducción, y 4 si el mapa de
bits no se pudo separar.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
err = draw image 10, 10 to 290,190, "engl_003.jpg", "Main"
if (err) print "could not load the picture: ", err
```
![draw image](../manual-images/11.13.png)

### draw bitmap

`draw bitmap x, y, bitmap$, mode$, target$` dibuja un mapa de bits. `mode$` es
`"Copy"`, que ignora la transparencia, o `"Alpha"`, que la respeta. La forma con
`to x2, y2` escala el mapa de bits, con las mismas reglas de -1 que `draw image`.

```basic
draw bitmap 10, 10, "Picture", "Alpha", "Main"
```
Los mapas de bits mismos se crean y llenan en el
[capítulo 15](15-Media_handling.html#bitmaps).

---------------------------------------------------------------

[Volver al índice](./index.html)
