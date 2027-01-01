# 14\. Menús

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](./index.html)

---------------------------------------------------------------

Una ventana puede llevar una barra de menú. Los menús se construyen elemento a
elemento: la primera llamada a `menu` crea la barra, las siguientes añaden
elementos al mismo menú o a uno nuevo, y cada elemento envía un mensaje cuando se
elige.

## menu

`menu head$, item$, shortcut$, view$` añade `item$` al menú `head$` en `view$`. Un
elemento `"--"` es una línea separadora. El atajo es una letra, opcionalmente
precedida por `S` (Shift), `C` (Control) u `O` (Option); la tecla de comando
(habitualmente Alt) siempre forma parte de él. `"Q"` es Alt-Q y `"SQ"` es
Shift-Alt-Q. Las combinaciones `"SO"`, `"SC"` y `"SCO"` no se admiten.

Un elemento elegido envía `view$:head$:item$`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
menu "File", "About...", "", "Main"
menu "File", "--", "", "Main"
menu "File", "Quit", "Q", "Main"
if (message$ = "Main:File:Quit|") print "quit chosen"
```
![menu](../manual-images/14.0.png)

Este realmente, realmente no es el lugar para reinventar la rueda. Use los
encabezados de menú convencionales (`File`, `Edit`, `View`, `Help`) y los atajos
habituales: Alt-N nuevo, Alt-O abrir, Alt-S guardar, Alt-W cerrar, Alt-Q salir,
Alt-Z deshacer, Alt-X cortar, Alt-C copiar, Alt-V pegar, Alt-A seleccionar todo,
Alt-F buscar, Alt-G buscar de nuevo, Alt-H ayuda y Alt-P imprimir. Un elemento que
abre un diálogo termina en tres puntos; un elemento que actúa de inmediato no. El
resto de su programa puede ser tan innovador y vanguardista como quiera, pero deje
que el usuario tenga su sistema de menús convencional.

## menu set

`menu set head$, radio, view$` pone un menú completo en modo de opción única, en el
que solo un elemento queda marcado. `menu set head$, item$, option$, view$` cambia
un elemento: `"Disable"`, `"Enable"`, `"Mark"` o `"Plain"`.

```basic
menu "Tools", "Grid", "", "Main"
menu "Tools", "Rulers", "", "Main"
menu set "Tools", "Grid", "mark", "Main"
menu set "Tools", "Rulers", "disable", "Main"
```
En modo de opción única debe marcar usted mismo el primer elemento; las elecciones
del usuario reemplazan entonces la marca.

```basic
menu set "Tools", true, "Main"
```
## submenu

`submenu head$, item$, subitem$, shortcut$, view$` añade `subitem$` bajo `item$` en
el menú `head$`, creando cualquier nivel que falte. `"--"` hace un separador. Un
subelemento elegido envía `view$:head$:item$:subitem$`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
submenu "File", "Alerts", "Info...", "", "Main"
submenu "File", "Alerts", "Warning...", "", "Main"
if (message$ = "Main:File:Alerts:Info...|") print "info chosen"
```
![submenu](../manual-images/14.1.png)

**submenu set**

`submenu set head$, item$, radio, view$` hace del submenú un grupo de opción única;
`submenu set head$, item$, subitem$, option$, view$` desactiva, activa, marca o
desmarca una entrada.

```basic
submenu set "File", "Alerts", true, "Main"
submenu set "File", "Alerts", "Warning...", "disable", "Main"
```
## subsubmenu

`subsubmenu head$, item$, subitem$, subsubitem$, shortcut$, view$` añade un tercer
nivel. Una entrada elegida envía `view$:head$:item$:subitem$:subsubitem$`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
subsubmenu "File", "Alerts", "Types", "Info...", "", "Main"
if (message$ = "Main:File:Alerts:Types:Info...|") print "info chosen"
```
![subsubmenu](../manual-images/14.2.png)

Subsubmenu es un miembro relativamente reciente de la familia. Puede que quiera
usarlo con moderación.

**subsubmenu set**

`subsubmenu set head$, item$, subitem$, radio, view$` pone el tercer nivel en modo
de opción única; la forma de seis argumentos cambia una entrada:

```basic
subsubmenu set "File", "Alerts", "Types", true, "Main"
subsubmenu set "File", "Alerts", "Types", "Info...", "mark", "Main"
```
## Atajos y localización

Los atajos que se muestran en los menús son del tipo descubrible: el usuario los ve
y no tiene que recordarlos. `shortcut` (vea
[el capítulo 10](10-Windows.html#shortcut)) es para combinaciones de teclas sin
elemento de menú.

Cuando `localize` está activo (vea
[el capítulo 8](08-System_interactions.html#localization)), los mensajes de menú
llegan traducidos. Compárelos con `translate$()` para que el programa funcione en
todos los idiomas:

```basic
localize
window open 100, 100 to 300, 200, "Main", "Main"
menu "File", "Quit", "Q", "Main"
if (message$ = translate$("Main:File:Quit") + "|") print "quit"
```
Los atajos que no se descubren pueden ser una pesadilla de interfaz. Si debe
usarlos, tenga especial cuidado en escribir buena documentación.

**popupmenu**

`popupmenu x, y, items$, view$` abre un menú en una posición y espera una elección.
Los elementos están separados por `|`, y `--` hace un separador. La función devuelve
el elemento elegido o `""` si el usuario hizo clic en otro lugar. Los submenús, el
modo de opción única y las marcas no están disponibles en un menú emergente.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
button 10, 10 to 100, 30, "Popup", "Popup", "Main"
do
    if (instr(message$, "Popup")) chosen$ = popupmenu 10, 31, "About...|--|Quit", "Main"
    print chosen$
loop
```
Dé al usuario una pista de que existe un menú emergente, por ejemplo una pequeña
flecha en el botón que lo abre o, como en este ejemplo, un botón de verdad.

![popup](../manual-images/14.3.png)

---------------------------------------------------------------

[Volver al índice](./index.html)
