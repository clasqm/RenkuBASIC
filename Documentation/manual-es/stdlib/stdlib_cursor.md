# Subrutinas relacionadas con el cursor

**Manipulan el cursor.**

Estas subrutinas necesitan la utilidad *tput*. Es parte del paquete `ncurses` y
debería estar ya presente en una instalación predeterminada de RenkuOS.

Claro que puede hacerlo con PRINT AT. Esto es más fácil. Tenga en cuenta que
`tput` empieza a contar en 0,0 en la esquina superior izquierda.

Para usar esta biblioteca, ponga el siguiente comando al principio de su código:

`import stdlib_cursor`

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](../index.html)

---------------------------------------------------------------

## CursorBottom()

Mueve el cursor a la parte inferior izquierda

**Uso**: `CursorBottom()`

## CursorDown()

Mueve el cursor hacia abajo x filas

**Uso**: `CursorDown(rows)`
## CursorDownOne()

Mueve el cursor hacia abajo 1 fila

**Uso**: `CursorDownOne()`

## CursorHide()

Oculta el cursor

**Uso**: `CursorHide()`

## CursorHome()

Mueve el cursor a la parte superior izquierda (0,0)

**Uso**: `CursorHome()`

## CursorLeft()

Mueve el cursor a la izquierda x columnas

**Uso**: `CursorLeft(columns)`

## CursorLeftOne()

Mueve el cursor a la izquierda 1 columna

**Uso**: `CursorLeftOne()`

## CursorRestore()

Restaura la posición del cursor. Solo es útil después de un `CursorSave()`.

Tenga en cuenta que esto se guarda en UN solo lugar, así que si hay programas
compitiendo que usan esto, los resultados son impredecibles.

**Uso**: `CursorRestore()`

## CursorRight()

Mueve el cursor a la derecha x columnas

**Uso**: `CursorRight(columns)`

## CursorRightOne()

Mueve el cursor a la derecha 1 columna

**Uso**: `CursorRightOne()`

## CursorSave()

Guarda la posición del cursor. Después, use `CursorRestore` para devolverlo.

Tenga en cuenta que esto se guarda en UN solo lugar, así que si hay programas
compitiendo que usan esto, los resultados son impredecibles.

**Uso**: `CursorSave()`

## CursorShow()

Muestra el cursor.

**Uso**: `CursorShow()`

## CursorToColZero()

Mueve el cursor a la columna cero (extremo izquierdo)

**Uso:** `CursorToColZero()`

## CursorToLineZero()

Mueve el cursor a la línea cero (extremo superior)

**Uso:** `CursorToLineZero()`

## CursorToMiddle()

Mueve el cursor al centro de la Terminal

**Uso**: `CursorToMiddle()`

## CursorTop()

Un sinónimo de `CursorHome()`.

Mueve el cursor a la parte superior izquierda (0,0)

**Uso**: `CursorTop()`

## CursorToXY()

Mueve el cursor a la posición x, y (col, fila)

Tenga en cuenta que esta es la secuencia correcta, por mucho que otros BASIC, e
incluso tput mismo, insistan en (fila, col).

**Uso**: `CursorToXY(col, row)`

## CursorUp()

Mueve el cursor hacia arriba x filas

**Uso**: `CursorUp(rows)`
## CursorUpOne()

Mueve el cursor hacia arriba 1 fila

**Uso**: `CursorUpOne()`


---------------------------------------------------------------

[Volver al índice](../index.html)

