# 13\. Widgets de lista

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](./index.html)

---------------------------------------------------------------

Cuatro widgets muestran muchas entradas: el listbox (texto simple), el dropbox (un
campo de elección), el columnbox (una tabla con iconos opcionales) y el treebox
(entradas anidadas).

## Cuadros de lista

### listbox

`listbox x1, y1 to x2, y2, id$, scrollbarType, view$` crea una lista. El tipo de
barra de desplazamiento 0 es ninguna, 1 vertical, 2 horizontal, 3 ambas. Las
posiciones cuentan desde 1.

La lista envía `id$:_Select:n` cuando se selecciona una entrada e `id$:_Invoke:n`
cuando se hace doble clic en ella o se confirma con Retorno.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
listbox 10, 10 to 290, 200, "List", 1, "Main"
listbox add "List", "Apple"
listbox add "List", "Banana"
if (instr(message$, "_Select")) print listbox get$ "List", listbox get "List"
```
![listbox](../manual-images/13.0.png)

**listbox add**

`listbox add id$, item$` añade un elemento; `listbox add id$, position, item$` lo
inserta en una posición.

```basic
listbox add "List", "Cherry"
listbox add "List", 1, "Apricot"
```
### listbox get y listbox get$

`listbox get id$` devuelve el número del elemento seleccionado, o 0.
`listbox get$ id$, position` devuelve el texto de un elemento.

```basic
listbox select "List", 2
print listbox get$ "List", 2
```
### listbox count, remove, clear y sort

`listbox count id$` devuelve el número de elementos. `listbox remove id$, position`
borra uno, `listbox clear id$` borra todos, y `listbox sort id$` ordena
alfabéticamente (así que `"10"` va antes que `"2"`). Ordenar quita la selección.

```basic
listbox sort "List"
print listbox count "List"
```
### listbox select

`listbox select id$, position` selecciona un elemento; 0 quita la selección. Esto
también envía el mensaje de selección.

```basic
listbox select "List", 1
```
## Cuadros desplegables

### dropbox

`dropbox x1, y1 to x2, y2, id$, label$, view$` crea un campo de menú: una etiqueta
y un botón que abre una lista de opciones. Elegir una entrada envía el texto de la
entrada como mensaje.

```basic
window open 100, 100 to 400, 200, "Main", "Main"
dropbox 10, 10 to 190, 30, "Category", "Category:", "Main"
dropbox add "Category", "Audio"
dropbox add "Category", "Video"
if (instr(message$, "Category")) print dropbox get$ "Category", dropbox get "Category"
```
![dropbox](../manual-images/13.1.png)

**dropbox add, remove, clear y count**

`dropbox add id$, item$` añade una entrada; un `item$` de `"--"` añade un separador.
`dropbox remove id$, position` borra una entrada, `dropbox clear id$` borra todas y
`dropbox count id$` devuelve su número. Las posiciones cuentan desde **0**.

```basic
dropbox add "Category", "--"
dropbox add "Category", "Graphics"
print dropbox count "Category"
```
### dropbox get y get$

`dropbox get id$` devuelve la posición de la entrada seleccionada,
`dropbox get$ id$, position` su texto. Una entrada seleccionada se informa en los
mensajes por su texto, no por su número.

```basic
print dropbox get$ "Category", 0
```
### dropbox select

`dropbox select id$, position` selecciona una entrada. Las posiciones cuentan
desde 0.

```basic
dropbox select "Category", 1
```
Tenga en cuenta que quitar la entrada seleccionada selecciona su vecina, y no se
envía ningún mensaje sobre ese cambio.

## Cuadros de columnas

Un columnbox es una tabla: filas y columnas numeradas, con texto, imágenes o iconos
en las celdas. El programa no puede ordenar filas y columnas; el usuario puede
ordenar haciendo clic en el título de una columna a menos que se haya dado
`"no-sorting"`.

### columnbox

`columnbox x1, y1 to x2, y2, id$, hasHScrollbar, options$, view$` crea la tabla. Un
columnbox siempre tiene una barra de desplazamiento vertical. Las opciones, que se
pueden combinar con comas, son `"movable"`, `"resizable"`, `"popup"`, `"removable"`,
`"no-sorting"` y `"no-border"`. Si las columnas se pueden quitar, permita `"popup"`
para que se puedan recuperar.

Los mensajes son `id$:_Select:row` e `id$:_Invoke:row`.

```basic
window open 100, 100 to 400, 400, "Main", "Main"
columnbox 10, 10 to 290, 290, "Table", true, "movable, resizable", "Main"
columnbox column "Table", "Name", 1, 140, 60, 120, "align-left"
columnbox column "Table", "Age", 2, 100, 40, 80, "align-right"
columnbox add "Table", 1, 1, 16, "Ada"
columnbox add "Table", 2, 1, 16, "36"
```
![columnbox](../manual-images/13.2.png)

**columnbox column**

`columnbox column id$, name$, number, maxWidth, minWidth, width, alignment$` añade
una columna. La alineación es `"align-left"`, `"align-center"` o `"align-right"`.
Las columnas deben existir antes de añadir elementos.

```basic
columnbox column "Table", "City", 3, 160, 60, 140, "align-left"
```
### columnbox add

`columnbox add id$, column, row, height, item$` coloca un elemento en una celda,
creando la fila si hace falta; `height` es la altura de la fila en píxeles (14 o 16
para texto, 18 para iconos pequeños). Un elemento existente se sobrescribe.

Un elemento también puede ser un icono:

- `"__Icon__=file$"` muestra un archivo de imagen;
- `"__Path__=file$"` muestra el icono grande de Tracker de un archivo;
- `"__Mime__=signature$"` muestra el icono pequeño de un tipo MIME.

Estos identificadores distinguen mayúsculas y minúsculas.

```basic
columnbox add "Table", 1, 2, 16, "Grace"
columnbox add "Table", 1, 3, 18, "__Mime__=application/x-person"
```
### columnbox get y get$

`columnbox get id$` devuelve el número de la fila seleccionada o 0.
`columnbox get$ id$, column, row` devuelve el texto de una celda (el identificador y
el archivo para los iconos).

```basic
row = columnbox get "Table"
print columnbox get$ "Table", 1, row
```
### columnbox count y count column

`columnbox count id$` devuelve el número de filas; `columnbox count column id$` el
número de columnas.

```basic
print columnbox count "Table", columnbox count column "Table"
```
### columnbox remove y remove column

`columnbox remove id$, row` borra una fila; `columnbox remove column id$, number`
borra una columna.

```basic
columnbox remove "Table", 2
```
### columnbox clear y select

`columnbox clear id$` quita todas las filas. `columnbox select id$, row` selecciona
una fila; 0 quita la selección.

```basic
columnbox select "Table", 1
```
### columnbox color

`columnbox color id$, part$, r, g, b` colorea una parte: `"text"`, `"selection"`,
`"selection-text"`, `"non-focus-selection"`, `"row-divider"` o `"background"`.

```basic
columnbox color "Table", "selection", 200, 200, 255
```
## Cuadros de árbol

### treebox

`treebox x1, y1 to x2, y2, id$, scrollbarType, view$` crea una lista que puede
mostrar elementos anidados.

```basic
window open 100, 100 to 400, 400, "Main", "Main"
treebox 10, 10 to 290, 290, "Tree", 1, "Main"
treebox add "Tree", "Fruit"
treebox add "Tree", "Fruit", "Apple", true
```
![treebox](../manual-images/13.3.png)

**treebox add**

`treebox add id$, item$` añade un elemento de nivel superior;
`treebox add id$, head$, item$, expanded` añade un elemento bajo `head$`, expandido
o contraído.

```basic
treebox add "Tree", "Fruit", "Banana", false
```
### treebox remove

`treebox remove id$, position` quita una entrada de nivel superior;
`treebox remove id$, head$, item$` quita una anidada.

```basic
treebox remove "Tree", "Fruit", "Banana"
```
### treebox get$, count, select y sort

`treebox get$ id$, position` devuelve una entrada; `treebox count id$` el número de
entradas; `treebox select id$, position` selecciona una; `treebox sort id$` ordena
alfabéticamente.

```basic
treebox sort "Tree"
print treebox get$ "Tree", 1
```
### treebox expand y collapse

`treebox expand id$, head$` abre una rama, `treebox collapse id$, head$` la cierra.

```basic
treebox collapse "Tree", "Fruit"
treebox expand "Tree", "Fruit"
```
### treebox clear

`treebox clear id$` quita todo el árbol.

```basic
treebox clear "Tree"
```
---------------------------------------------------------------

[Volver al índice](./index.html)
