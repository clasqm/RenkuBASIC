# 7\. Impresión y entrada en consola

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](./index.html)

---------------------------------------------------------------


Todo lo de este capítulo ocurre en la ventana de Terminal en la que se inició el
programa. Los comandos de pantalla al final del capítulo necesitan una compilación
con soporte de ncurses, que el paquete de RenkuBASIC tiene.

## print

`print` escribe sus argumentos en la pantalla y luego empieza una nueva línea.
Los elementos separados por comas se escriben con un tabulador entre ellos; los
elementos pueden ser números o cadenas.

```basic
name$ = "Renku"
print "Hello, ", name$, " version ", 1.8
```
Un punto y coma final suprime el salto de línea, así que el siguiente `print`
continúa en la misma línea:

```basic
print "Hello ";
print "world!"
```
Una coma final deja la salida en un tabulador en su lugar:

```basic
print 1, 2,
print 3
```
`print` sin argumentos escribe una línea vacía. La misma sentencia escribe en un
archivo cuando la sigue un número de archivo con `\#`, como se muestra en el
[capítulo 6](06-File_handling.html), que cubre `print #`.

## print using

`print value using format$` imprime un número en un formato descrito en el
[capítulo 3](03-Strings.html#str). `using` es exactamente equivalente a formatear
el número con `str$()`:

```basic
for i = 1 to 3
    print sqrt(i) using "##.###"
next i
```
Un segundo argumento sustituye el punto decimal y el separador de miles, para
idiomas que escriben `3,141.59` como `3.141,59`:

```basic
print 3141.59 using("##,###.##", ".,")
```
## input

`input` pide un valor al usuario. Su primer argumento puede ser una cadena de
pregunta; el valor se guarda en la variable que sigue. Sin pregunta, se imprime un
`?`.

```basic
input "Your name: ", name$
print "Hello, ", name$
```
`input` divide lo que se escribe en los espacios en blanco, así que leer dos
variables toma dos palabras de una línea:

```basic
input "Two numbers: ", a, b
print a + b
```
Leer de un archivo funciona igual con un número de archivo después de `\#`; vea el
[capítulo 6](06-File_handling.html), que cubre `input #`.

## line input

`line input` lee una línea completa, espacios incluidos, y quita el salto de
línea final. Este es el comando adecuado para nombres, frases y líneas de archivo.

```basic
line input "Say something: ", text$
print len(text$), " characters"
```
## La pantalla: clear screen

Los comandos avanzados de pantalla necesitan primero una pantalla limpia.
`clear screen` borra la terminal y pone RenkuBASIC en modo de pantalla completa,
en el que el cursor se puede colocar en cualquier lugar. `cls` es un sinónimo de
`clear screen`. Piense en él como el equivalente de `tput init` en un script de
bash: ambos sirven para activar `ncurses`.

```basic
clear screen
print "The screen is now ours."
```
Después de un programa que ha limpiado la pantalla, el intérprete imprime
`\---Program done, press RETURN---` y espera, para que se pueda leer la salida
(vea `end` en el [capítulo 4](04-Loops_and-conditions.html#ending-the-program)).

## print at

`print at(x, y)` imprime en una posición de la pantalla limpia, contando desde 0,
0 en la esquina superior izquierda. `@` puede escribirse por `at`. Las posiciones
más allá de la pantalla se truncan a su borde. `peek("screenwidth")` y
`peek("screenheight")` dan el tamaño de la terminal.

```basic
clear screen
w = peek("screenwidth") - 1
h = peek("screenheight") - 1
print at(w/2, h/2) "middle"
```
La posición se puede combinar con colores; el orden es `color` primero, luego
`at`.

## print color

`print color(fore$)` o `print color(fore$, back$)` cambia los colores del texto
para esa impresión. Los nombres son `black`, `white`, `red`, `blue`, `green`,
`yellow`, `cyan` y `magenta`, y se pueden abreviar a tres letras. `colour` es una
grafía aceptada. Los colores necesitan `clear screen`.

```basic
clear screen
print color("red") "red text"
print color("black", "yellow") "black on yellow"
```
## print reverse

`print reverse` intercambia el color de primer plano y el de fondo para esa
impresión, lo que hace que el texto destaque. Necesita `clear screen`.

```basic
clear screen
print "normal, "
print reverse "reversed"
```
## inkey$

`inkey$` espera una pulsación de tecla y devuelve la tecla como cadena. Con un
argumento espera como máximo ese número de segundos y devuelve `""` si no se pulsó
nada. `inkey$` necesita `clear screen`.

Las teclas normales se devuelven a sí mismas; las teclas de función devuelven `f1`
a `f24`, y las teclas especiales devuelven `enter`, `backspace`, `del`, `esc`,
`tab`, `up`, `down`, `left`, `right`, `home`, `end`, `ins`, `scrnup` y `scrndown`.
La entrada del ratón en una ventana gráfica se describe en el
[capítulo 10](10-Windows.html#mouse).

```basic
clear screen
print "Press a key, or wait three seconds."
k$ = inkey$(3)
print "You pressed: ", k$
```
## getscreen$() y putscreen

`getscreen$(x1, y1, x2, y2)` copia un rectángulo de la pantalla en una cadena, y
`putscreen s$, x, y` dibuja esa cadena en una posición. Ambos necesitan
`clear screen`.

```basic
clear screen
print "Hello"
s$ = getscreen$(0, 0, 5, 1)
putscreen s$, 10, 5
```
## peek y la terminal

`peek("screenwidth")` y `peek("screenheight")` devuelven el tamaño de la terminal
en caracteres. Su contrapartida `peek$()` y los otros objetivos de `peek` se
describen en el [capítulo 8](08-System_interactions.html#peek).

---------------------------------------------------------------

[Volver al índice](./index.html)
