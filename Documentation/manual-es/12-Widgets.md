# 12\. Widgets

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](./index.html)

---------------------------------------------------------------


Los widgets son los controles dentro de una ventana: botones, casillas de
verificación, deslizadores, etc. Cada widget se crea con sus coordenadas, un id y el
id de la vista en la que vive, y cada uno envía mensajes que llevan su id.

## Cómo se comunican los widgets con su programa

Un widget informa de su uso enviando un mensaje que contiene su id, y el bucle de
mensajes (vea el [capítulo 10](10-Windows.html#messages)) lo recoge:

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
Los mensajes terminan con `|` y varios pueden llegar juntos, así que el bucle
recomendado divide la cadena con `token()` (vea el
[capítulo 10](10-Windows.html#messages)). El mensaje exacto de cada widget se da con
el widget más abajo.

Los widgets no se pueden colocar en un canvas, solo en ventanas y vistas.

## Botones

### button

`button x1, y1 to x2, y2, id$, label$, view$` crea un botón de pulsación que envía
su id cuando se pulsa.

```basic
window open 100, 100 to 300, 200, "Main", "Main"
button 20, 40 to 180, 60, "Ok", "OK", "Main"
```
![button](../manual-images/12.0.png)

**button image**

A pesar del nombre, este widget no muestra realmente un botón. Muestra una imagen y
la hace clicable. Si quiere que parezca un botón, debe diseñar la imagen así.

`button image x, y, id$, pressed$, normal$, disabled$, view$` crea un botón cuyas
caras son archivos de imagen. Se usa el tamaño de la primera imagen para el botón.
`disabled$` puede ser `""`. Las rutas relativas pueden fallar cuando el programa se
inicia desde Tracker, así que prefiera rutas absolutas.

```basic
button image 10, 10, "IconButton", "/boot/home/pressed.png", "/boot/home/normal.png", "", "Main"
```
## Casillas de verificación

### checkbox

`checkbox x, y, id$, label$, selected, view$` crea una casilla de verificación que
envía `id$:ON` e `id$:OFF`.

```basic
window open 100, 100 to 400, 200, "Main", "Main"
checkbox 10, 10, "Check", "Select me", false, "Main"
if (message$ = "Check:ON|") print "selected"
```
![checkbox](../manual-images/12.1.png)

**checkbox image**

`checkbox image x, y, id$, on$, off$, disabledOn$, disabledOff$, selected, view$`
usa imágenes en lugar de una caja y una etiqueta. Las dos últimas pueden ser `""`.

```basic
checkbox image 10, 10, "Check", "on.png", "off.png", "", "", false, "Main"
```
### checkbox set

`checkbox set id$, selected` selecciona o deselecciona una casilla de verificación
desde el código.

```basic
checkbox set "Check", true
```
## Botones de opción

### radiobutton

`radiobutton x, y, id$, label$, activated, view$` crea un botón de opción. Todos los
botones de opción de una vista forman un grupo, del que el usuario solo puede
seleccionar uno. Cada uno envía su propio id.

```basic
window open 100, 100 to 200, 200, "Main", "Main"
radiobutton 10, 10, "Radio1", "Classic", true, "Main"
radiobutton 10, 30, "Radio2", "Jazz", false, "Main"
```
![radiobutton](../manual-images/12.3.png)

**radiobutton set**

`radiobutton set id$, activated` selecciona o deselecciona un botón de opción desde
el código. El código puede seleccionar varios a la vez, lo que rara vez es útil.

```basic
radiobutton set "Radio2", true
```
## Deslizadores

### slider

`slider x1, y1 to x2, y2, id$, label$, min, max, view$` crea un deslizador
horizontal; una cadena de opción `"block, vertical"` o `"triangle, horizontal"` (y
así sucesivamente) cambia su forma y dirección.

```basic
window open 100, 100 to 300, 160, "Main", "Main"
slider 10, 10 to 190, 60, "Level", "Volume", 0, 10, "Main"
```
![slider](../manual-images/12.4.png)

Mantenga la etiqueta corta: una etiqueta larga hace que el deslizador se ensanche
para que quepa.

### slider get

`slider get id$` devuelve el valor actual.

```basic
print slider get "Level"
```
### slider set

`slider set id$, value` mueve el deslizador.
`slider set id$, location$, count` añade marcas de graduación, donde location es
`"none"`, `"bottom"`, `"top"` o `"both"` (`"left"`, `"right"` para deslizadores
verticales).

```basic
slider set "Level", 5
slider set "Level", "both", 5
```
### slider label

`slider label id$, start$, end$` etiqueta los dos extremos del deslizador.

```basic
slider label "Level", "quiet", "loud"
```
### slider color

`slider color id$, part$, r, g, b` colorea el `"barcolor"` (la parte llena) o el
`"fillcolor"` (el resto).

```basic
slider color "Level", "barcolor", 0, 128, 255
```
## Controles de incremento

### spincontrol

`spincontrol x, y, id$, label$, min, max, step, view$` crea un campo de número con
flechas arriba y abajo.

```basic
window open 100, 100 to 300, 160, "Main", "Main"
spincontrol 10, 10, "Spin", "Count", 0, 100, 5, "Main"
```
![Controles de incremento](../manual-images/12.5.png)

**spincontrol get y spincontrol set**

`spincontrol get id$` devuelve el valor actual; `spincontrol set id$, value` lo fija.

```basic
spincontrol set "Spin", 25
print spincontrol get "Spin"
```
## Barras de estado

### statusbar

`statusbar x1, y1 to x2, y2, id$, left$, right$, view$` crea una barra de progreso
con una etiqueta en cada extremo.

```basic
window open 100, 100 to 300, 150, "Main", "Main"
statusbar 10, 10 to 190, 40, "Bar", "Start", "End", "Main"
statusbar set "Bar", "Start", "End", 40
```
![Barra de estado](../manual-images/12.6.png)

**statusbar set**

`statusbar set id$, left$, right$, value` llena la barra hasta `value`, que va de 0
a 100. `statusbar set id$, r, g, b` la colorea.

```basic
statusbar set "Bar", "half way", "done", 50
statusbar set "Bar", 0, 160, 0
```
## Texto estático

### text

`text x, y, id$, text$, view$` coloca una etiqueta de texto. Con un segundo par de
coordenadas la etiqueta se puede alinear dentro de esa área. A diferencia de
`draw text`, `text` nunca parpadea, puede cambiar su contenido, y su coordenada y es
la parte superior del texto, no la línea base.

```basic
window open 100, 100 to 300, 160, "Main", "Main"
text 10, 10, "Label", "Hello World", "Main"
```
![text](../manual-images/12.7.png)

**text set**

`text set id$, alignment$` alinea una etiqueta dentro del área dada cuando se creó:
`"Align-Left"`, `"Align-Center"` o `"Align-Right"`.

```basic
text 10, 20 to 190, 40, "Label", "Centred", "Main"
text set "Label", "Align-Center"
```
## Controles de texto

### textcontrol

`textcontrol x1, y1 to x2, y2, id$, label$, text$, view$` crea un campo de entrada de
texto de una línea. Envía `id$:text` cuando el usuario pulsa Retorno.

```basic
window open 100, 100 to 400, 160, "Main", "Main"
textcontrol 10, 10 to 190, 35, "Name", "Name:", "", "Main"
if (instr(message$, "Name")) print textcontrol get$ "Name"
```
![textcontrol](../manual-images/12.8.png)

**textcontrol get$**

`textcontrol get$ id$` devuelve el texto, aunque no se haya pulsado Retorno.

```basic
print textcontrol get$ "Name"
```
### textcontrol clear

`textcontrol clear id$` vacía el campo.

```basic
textcontrol clear "Name"
```
### textcontrol set

`textcontrol set id$, block$` oculta lo que se escribe con `*` (`true`) o lo muestra
(`false`). `textcontrol set id$, text$` reemplaza el texto.
`textcontrol set id$, option$, value$` fija `"align"` (`left`, `center`, `right`),
`"exclude"` o `"include"` (caracteres permitidos), `"length"` (número máximo de
caracteres), `"type"` (`"number"` permite dígitos y un punto, `"alphanumeric"` todo),
`"focus"` (`true`/`false`) y `"cursor"` (una posición, que también da el foco al
campo).

```basic
textcontrol set "Name", true
textcontrol set "Name", "length", "20"
textcontrol set "Name", "type", "number"
```
## Editores de texto

### textedit

`textedit x1, y1 to x2, y2, id$, scrollbarType, view$` crea un editor de varias
líneas. El tipo de barra de desplazamiento 0 es ninguna, 1 vertical, 2 horizontal, 3
ambas. Sigue todos los lados en el diseño estándar.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
textedit 10, 10 to 290, 190, "Edit", 3, "Main"
textedit add "Edit", "first line"
```
![textedit](../manual-images/12.9.png)

**textedit add**

`textedit add id$, text$` añade texto. `textedit clear id$` quita todo el texto.
Ambos funcionan cuando el editor no es editable.

```basic
textedit add "Edit", "another line"
```
### textedit get$ y textedit get

`textedit get$ id$` devuelve todo el texto; `textedit get$ id$, line` devuelve una
línea. `textedit get id$, option$` devuelve números: `"countlines"`,
`"countphysicallines"`, `"currentline"`, `"textlength"`, `"cursor-position"`,
`"vertical-scrollbar"`, `"horizontal-scrollbar"` y `"hasChanged"`. Las opciones
`"Line-Width"` y `"Line-Height"` toman un número de línea.

`textedit get id$, "Find", text$` (o `"Case-Sensitive-Find"`) devuelve el número de
la línea que contiene el texto, o 0.

```basic
print textedit get$ "Edit"
print textedit get "Edit", "countlines"
```
### textedit set

Con dos argumentos, `textedit set` realiza comandos de edición: `"cut"`, `"copy"`,
`"paste"`, `"clear"`, `"select-all"` y `"undo"`.

Con un valor true/false fija `"editable"`, `"wordwrap"`, `"autoindent"`, `"changed"`
(reinícielo después de guardar), `"has-autocompletion"`, `"color-case-sensitive"` y
`"focus"`.

Con un número fija `"autocomplete-start"` (caracteres antes de que empiece la
autocompletación), `"Cursor"` (desplazamiento), `"gotoline"`, `"select"` (línea),
`"tabwidth"` y `"textwidth"` (ambos en píxeles).

Con una cadena fija `"font"` (como en `draw set`), `"autocomplete"` (añadir una
palabra), `"align"` (`left`, `center`, `right`), o `"plain"`, `"fixed"` y `"bold"`
con un tamaño en puntos como cadena.

```basic
textedit set "Edit", "editable", false
textedit set "Edit", "font", "system-fixed"
textedit set "Edit", "gotoline", 1
```
### textedit color

`textedit color id$, part$, r, g, b` fija `"bgcolor"`, `"textcolor"`, `"color1"` a
`"color4"` o `"char-color"`. `textedit color id$, part$, command$` añade una palabra
al resaltado de sintaxis; `"char-color"` resalta solo su primer carácter.

```basic
textedit color "Edit", "color1", 0, 0, 200
textedit color "Edit", "color1", "print"
```
## Hipervínculos

### texturl

`texturl x, y, id$, label$, address$, view$` coloca un enlace clicable que lanza el
manejador del sistema para la dirección (web, correo electrónico o FTP) y ofrece un
menú contextual y arrastre.

```basic
window open 100, 100 to 400, 160, "Main", "Main"
texturl 10, 10, "Link", "RenkuOS wiki", "https://wayofrenkuos.miraheze.org", "Main"
```
![hipervínculo](../manual-images/12.10.png)

**texturl color**

`texturl color id$, part$, r, g, b` fija el color `"Label"`, `"Click"` o
`"Mouse-over"`.

```basic
texturl color "Link", "Label", 0, 0, 200
```
## Selector de color

### colorcontrol

`colorcontrol x, y, id$, view$` crea el selector de color estándar, de 276 por 54
píxeles. No envía ningún mensaje; léalo con `colorcontrol get` y fíjelo con
`colorcontrol set`.

```basic
window open 100, 100 to 426, 176, "Main", "Main"
colorcontrol 10, 10, "Picker", "Main"
colorcontrol set "Picker", 255, 255, 255
print colorcontrol get "Picker", "red"
```
![colorcontrol](../manual-images/12.11.png)

`colorcontrol get id$, part$` devuelve `"red"`, `"green"` o `"blue"`, cada uno de 0 a
255.

## Calendario

### calendar

`calendar x, y, id$, format$, date$, view$` crea un campo de fecha con un calendario
desplegable. El formato es `"DDMMYYYY"` o `"MMDDYYYY"` seguido de `.`, `/` o `\\-`,
por ejemplo `"DDMMYYYY."`. Una fecha vacía significa hoy. El calendario no envía
mensajes.

```basic
window open 100, 100 to 300, 200, "Main", "Main"
calendar 10, 10, "Cal", "DDMMYYYY.", "", "Main"
```
![calendar](../manual-images/12.12.png)

**calendar get$ y calendar set**

`calendar get$ id$` devuelve la fecha seleccionada en el formato propio del
calendario; `calendar set id$, date$` la fija usando el mismo formato.

```basic
calendar set "Cal", "07.12.2026"
print calendar get$ "Cal"
```
## Opciones y ayudas emergentes

### option set

`option set id$, option$` y `option set id$, option$, value` ajustan un control:


|Opción         |Valor      |Efecto                                                |
|---|---|---|
|`"Auto-Resize"`|`\-`       |redimensionar la vista a su tamaño preferido           |
|`"Focus"`      |true/false |dar o quitar el foco del teclado                       |
|`"Enabled"`    |true/false |activar o desactivar un control                        |
|`"Label"`      |texto      |cambiar la etiqueta de un control                      |
|`"Visible"`    |true/false |mostrar u ocultar un control                           |
|`"Bgcolor"`    |nombre de color|cambiar el fondo, p. ej. `"B_PANEL_BACKGROUND_COLOR"`|

Los controles aquí son casillas de verificación, botones de opción, deslizadores,
controles de texto, botones, selectores de color, controles de incremento y
calendarios.

```basic
option set "Ok", "Enabled", false
option set "Ok", "Label", "Not now"
option set "Name", "Focus", true
```
### option color

`option color view$, "BGColor", r, g, b` fija el fondo de cualquier vista. A
diferencia de `draw set`, cambia la vista misma y sobrevive al dibujo.

```basic
option color "Main", "BGColor", 240, 240, 240
```
### tooltip

`tooltip id$, text$` muestra una pista de una línea cuando el ratón se detiene sobre
una vista o widget; un texto vacío quita la ayuda emergente.

```basic
tooltip "Ok", "Save the file and close the window"
```
### tooltip color

`tooltip color "bgcolor"|"textcolor", r, g, b` cambia los colores de todas las
ayudas emergentes del programa.

```basic
tooltip color "bgcolor", 0, 0, 0
tooltip color "textcolor", 255, 255, 255
```
---------------------------------------------------------------

[Volver al índice](./index.html)
