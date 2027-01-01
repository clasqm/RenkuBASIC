# 10\. Ventanas

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](./index.html)

---------------------------------------------------------------

Un programa de RenkuBASIC con interfaz gráfica abre una o más ventanas, pone
widgets y dibujos en ellas, y luego lee mensajes en un bucle.

## window open

`window open x1, y1 to x2, y2, id$, title$` abre una ventana en las coordenadas de
pantalla `(x1, y1)` con su esquina inferior derecha en `(x2, y2)`. `id$` nombra la
ventana para todos los comandos posteriores; la ventana también es una vista y se
puede dibujar en ella o llenar con widgets. `title$` es el texto de la pestaña y
puede estar vacío.

```basic
window open 100, 100 to 400, 300, "Main", "My first window"
sleep 10
window close "Main"
```
![Mi primera ventana](../manual-images/10.0.png)

No se muestra nada hasta que el programa da a la ventana la oportunidad de
dibujarse. Llamar a `message$` hace eso (vea abajo); un comando `sleep` también
funciona.

Si una ventana tiene mucho que dibujar al arrancar, puede abrirla fuera de la
pantalla con coordenadas negativas, llenarla y luego moverla a su sitio con
`window set ..., "MoveTo", x, y`.

## window close

`window close id$` cierra una ventana y borra todo lo que hay en ella: widgets,
vistas y dibujos. Sus ids dejan de ser válidos después, y usarlos es un error, así
que quítelos también de su registro.

```basic
window open 300, 300 to 500, 420, "Small", "Small"
window close "Small"
```
## window count

`window count` devuelve el número de ventanas abiertas de su aplicación.

```basic
window open 100, 100 to 200, 200, "One", "One"
window open 300, 100 to 400, 200, "Two", "Two"
print window count
```
Imprime `2`.

## window get

`window get id$, option$` devuelve una propiedad de una ventana. Las opciones son:


|Opción                            |Devuelve                                 |
|---|---|
|`"Position-X"`, `"Position-Y"`    |esquina superior izquierda relativa a la pantalla|
|`"Width"`, `"Height"`             |tamaño actual                            |
|`"Minimum-Width"`, `"Minimum-Height"`|tamaño mínimo permitido               |
|`"Maximum-Width"`, `"Maximum-Height"`|tamaño máximo permitido               |
|`"Exists"`                        |1 si la ventana existe, 0 si no          |
|`"Minimized-To-Deskbar"`          |1 si la ventana está minimizada          |

```basic
window open 100, 100 to 300, 300, "Main", "Main"
print window get "Main", "Width"
print window get "Main", "Exists"
```
## window set

`window set id$, option$`, con números opcionales o un valor, cambia cómo se ve y
se comporta una ventana.

Opciones sin argumentos:


|Opción                               |Efecto                                       |
|---|---|
|`"Activate"`, `"Deactivate"`         |traer la ventana al frente o enviarla atrás  |
|`"Minimize"`                         |minimizar, o restaurar una ventana minimizada|
|`"Maximize"`                         |zoom de la ventana                           |
|`"Enable-Updates"`, `"Disable-Updates"`|activar o desactivar la actualización del dibujo|

Opciones con `x, y`: `"ResizeTo"`, `"MoveTo"`, `"MinimumTo"`, `"MaximumTo"`.

```basic
window set "Main", "MinimumTo", 200, 150
window set "Main", "MoveTo", 50, 50
```
Opciones con un valor de cadena:

- `"Look"`: `"Document"`, `"Titled"` (predeterminado), `"Floating"`, `"Modal"`,
  `"Bordered"`, `"No-Border"`;
- `"Feel"`: `"Normal"` (predeterminado), `"Modal-App"`, `"Modal-All"`,
  `"Floating-App"`, `"Floating-All"`;
- `"Flags"`: cualquier combinación de `"Not-Closable"`, `"Not-Zoomable"`,
  `"Not-Minimizable"`, `"Not-H-Resizable"`, `"Not-V-Resizable"`,
  `"Not-Resizable"`, `"Accept-First-Click"`, o `"Reset"`;
- `"Workspace"`: `"Current"` (predeterminado) o `"All"`;
- `"Title"`: el nuevo título.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
window set "Main", "Look", "Document"
window set "Main", "Flags", "Not-Resizable"
window set "Main", "Title", "Renamed"
```
Una ventana `"Modal-All"` bloquea todo el sistema; evítela a menos que sea
realmente lo que el programa necesita.

## pcworkspaces

`pcworkspaces` devuelve el número de espacios de trabajo para los que está
configurado el sistema.

```basic
print "You have ", pcworkspaces, " workspaces"
```
## Mensajes

### message$

`message$` devuelve los mensajes que han llegado desde la última llamada, como una
sola cadena con las partes separadas por `|`. Nunca se bloquea; cuando no ha pasado
nada devuelve `""`. La llamada vacía la cola, así que un mensaje se ve una sola vez:
guárdelo o divídalo de inmediato.

Mensajes que debe manejar:


|Mensaje                         |Significado                                      |
|---|---|
|`_QuitRequested`                |se pidió a la aplicación que saliera             |
|`id$:_QuitRequested`            |se pulsó el botón de cerrar de la ventana        |
|`id$:_Activated`, `id$:_Deactivated`|la ventana ganó o perdió el foco                |
|id y valor del widget           |se usó un widget (vea los capítulos 12 y 13)     |
|`_Scripting:...`                |un mensaje de otro programa (vea `message send`) |

Este es el bucle recomendado: divida la cadena completa en elementos y trate cada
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
`message$` también da a las ventanas y widgets el tiempo que necesitan para
dibujarse, así que un programa de dibujo debe llamarlo con regularidad aunque no le
importen los mensajes.

### message send

`message send signature$, text$` envía un mensaje a otro programa de RenkuBASIC, que
lo recibe como `_Scripting:text$`. Devuelve 0 si tuvo éxito, 1 si no se encontró el
programa, 2 si su cola está llena, 3 si se agotó el tiempo y 4 para otros errores.

```basic
r = message send "application/x-vnd.myapp", "hello"
print "result: ", r
```
La firma de un programa es `application/x-vnd.renkubasic-app` a menos que un
comentario cerca del inicio del archivo (el primer kilobyte) fije otra. El
comentario debe empezar con `#` como primer carácter de la línea, o con `//`, y la
palabra `mimetype` se encuentra sin importar su caso:

```basic
#mimetype "application/x-vnd.Pong.yab"
// mimetype "application/x-vnd.myapp"
```
Dos aplicaciones no pueden compartir firma, así que solo un programa a la vez puede
ejecutarse con la predeterminada. Dé a cada programa su propia firma en cuanto
tenga que ejecutarse junto a otro: el clásico par de programas de demostración Ping
y Pong lo hace dando a `Pong.yab` la firma `application/x-vnd.Pong.yab` y enviándole
mensajes desde `Ping.yab`.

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
## Ratón

### ismousein()

`ismousein(view$)` devuelve 1 mientras el puntero del ratón está sobre la vista
nombrada, aunque su ventana no esté activa.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
print ismousein("Main")
```
### mouse message$()

`mouse message$(view$)` devuelve `"x:y:left:middle:right"` con coordenadas
relativas a la vista y 1 o 0 para cada botón.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
dim p$(5)
token(mouse message$("Main"), p$(), ":")
print "mouse at ", p$(1), ",", p$(2)
```
### mouse message$

`mouse message$` sin una vista devuelve la misma información precedida por el
nombre de la vista sobre la que está el puntero:
`"view:x:y:left:middle:right"`.

```basic
print mouse message$
```
### mouse set

`mouse set option$` cambia el puntero. `"Hide"` lo oculta, `"Show"` lo trae de
vuelta, `"Obscure"` lo oculta hasta que se mueva, y las opciones `"CROSSHAIR"`,
`"CROSSHAIR2"`, `"FACE"`, `"CLOCK1"` a `"CLOCK6"` y `"WAIT"` cambian su forma.

```basic
mouse set "Hide"
sleep 2
mouse set "Show"
```
## Teclado

### keyboard message$()

`keyboard message$(view$)` devuelve la tecla que se pulsó mientras la vista tenía
el foco, o `""`. Las teclas normales se devuelven a sí mismas, las teclas de función
devuelven `f1` a `f24`, y las teclas especiales devuelven `enter`, `backspace`,
`del`, `esc`, `pageup`, `pagedown` y `tab`. Dé primero el foco a la vista, para que
los widgets de texto no se molesten.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
option set "Main", "Focus", true
print keyboard message$("Main")
```
### shortcut

`shortcut view$, keys$, message$` envía un mensaje siempre que se pulsa una
combinación de teclas mientras la vista tiene el foco. La última letra es la tecla;
`S`, `C` y `O` antes de ella añaden Shift, Control y Option. La tecla de comando
(Alt, o Control si el usuario las intercambió) siempre se incluye. `"B"` es Alt-B,
`"SQ"` es Shift-Alt-Q.

```basic
window open 100, 100 to 300, 200, "Main", "Main"
shortcut "Main", "B", "About"
option set "Main", "Focus", true
if (instr(message$, "About")) alert "About this program", "Ok", "info"
```
Alt-X, Alt-C, Alt-V y Alt-A son los atajos propios del sistema para cortar, copiar,
pegar y seleccionar todo, y Alt-W y Alt-Q cierran la ventana y salen del programa.
No dé a estas combinaciones otro significado: `shortcut` es para teclas que el
sistema no usa ya. Para las operaciones estándar, use elementos de menú con los
atajos convencionales (vea
[el capítulo 14](14-Menus.html#shortcuts-and-localization)), porque el usuario
puede verlos.

---------------------------------------------------------------

[Volver al índice](./index.html)
