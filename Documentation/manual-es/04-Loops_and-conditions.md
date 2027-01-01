# 4\. Bucles, condiciones y subrutinas

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](./index.html)

---------------------------------------------------------------


Este capítulo cubre las sentencias que deciden qué se ejecuta a continuación:
ramas, bucles, saltos y subrutinas.

## Condiciones

Una condición es una expresión corriente. `true` es 1 y `false` es 0, y ambas
palabras se pueden usar en lugar de los números:

```basic
ok = true
if (not ok) print "never"
```
`and`, `or` y `not` combinan condiciones. `!` puede escribirse por `not`, y los
paréntesis hacen clara la agrupación. Tanto `and` como `or` dejan de evaluar en
cuanto se conoce el resultado (vea el
[capítulo 1](01-Introduction.html#expressions-and-conditions)).


|Palabra clave|Significado|
|---|---|
|`true` |1      |
|`false`|0      |
|`not`, `!`|negar |

```basic
a = 5
if (a > 0 and a < 10) print "single digit"
if (not (a > 10)) print "smaller than eleven"
```
## if

Hay dos formas. La forma corta no tiene `then` y termina al final de la línea, así
que solo una línea puede ser condicional:

```basic
if (2 < 3) print "the short form"
```
La forma larga usa `then` y debe cerrarse con `endif` (o `fi`, o `end if`):

```basic
a = 2
if (a = 1) then
    print "one"
elsif (a = 2)
    print "two"
else
    print "something else"
endif
```
`elsif` también puede escribirse `elseif`, y cada `elsif` puede llevar un `then`
opcional. La rama `else` es opcional. Un `else` no puede ir seguido de una
condición; use `elsif` para eso.

### if ... then en una línea

`then` puede ir seguido de sentencias en la misma línea, en cuyo caso `endif`
sigue siendo necesario si la construcción debe abarcar varias líneas. Mantenga
las dos formas separadas y la regla es simple: `then` más salto de línea necesita
`endif`; sin `then` significa solo la línea.

## switch

`switch` compara una expresión con una serie de valores. Cada rama empieza con
`case`, y toda la sentencia termina con `end switch`. A diferencia de algunos
dialectos de BASIC, una rama **no** termina por sí misma: use `break` o el
siguiente caso también se ejecutará.

```basic
n = 3
switch n
    case 1 : print "one" : break
    case 2 : print "two" : break
    default : print "many"
end switch
```
Varias etiquetas `case` pueden compartir una rama. Una rama `default` es opcional
y captura todo lo que no coincidió con ningún `case`.

```basic
switch n
    case 2 : case 3 : print "two or three" : break
    case 4 : print "four" : break
end switch
```
`case` compara números con números y cadenas con cadenas; la expresión del
`switch` decide cuál.

## Bucles

### for ... next

`for` cuenta una variable a través de un rango. `step` fija el incremento, que
puede ser negativo; el predeterminado es 1. `next` puede nombrar la variable o no.

```basic
for a = 1 to 5
    print a
next a
```
Los límites y el paso se evalúan de nuevo en cada vuelta, así que pueden depender
de la variable del bucle.

```basic
for a = 10 to 1 step -3
    print a
next
```
### while ... wend

`while` prueba su condición antes de cada vuelta, así que el cuerpo puede
ejecutarse cero veces. `wend` puede escribirse `end while`.

```basic
a = 1
while (a <= 3)
    print a
    a = a + 1
wend
```
### repeat ... until

`repeat` prueba su condición después de cada vuelta, así que el cuerpo se ejecuta
al menos una vez, y sigue repitiendo **hasta** que la condición se hace verdadera.

```basic
a = 1
repeat
    print a
    a = a + 1
until (a > 3)
```
### do ... loop

`do` y `loop` forman un bucle sin fin; salga con `break` o `goto`.

```basic
a = 1
do
    print a
    a = a + 1
    if (a > 3) break
loop
```
### break y continue

`break` sale del bucle o `switch` más interno. `continue` empieza de inmediato la
siguiente vuelta de un bucle `for`, `while`, `repeat` o `do`; la condición del
bucle se comprueba de nuevo en `for` y `while`, pero no en `repeat` y `do`.

```basic
for a = 1 to 6
    if (mod(a, 2) = 0) continue
    print a
next a
```
Imprime los números impares `1 3 5`.

## Saltos

`goto` continúa en una etiqueta o número de línea; `gosub` también recuerda de
dónde vino, y `return` vuelve allí.

```basic
goto skip
print "never"
label skip
print "here"
print "before"
gosub hello
print "after"
end
label hello
print "inside"
return
```
Las etiquetas son locales al programa o biblioteca donde aparecen, así que dos
bibliotecas pueden usar el mismo nombre de etiqueta. `goto` puede salir de un
bucle pero no debe usarse para salir de una subrutina.

`on goto` y `on gosub` eligen un destino de una lista por número. Un número de 1 o
menos selecciona el primer destino; un número más allá del final selecciona el
último, así que la primera y la última entrada sirven como cómodos respaldos.

```basic
choice = 2
on choice goto first, second, first
label first
print "first"
end
label second
print "second"
```
## Subrutinas

`sub` define una subrutina con un nombre, una lista de parámetros opcional, un
cuerpo y `end sub`. Un nombre terminado en `$` devuelve una cadena; cualquier otro
nombre devuelve un número.

```basic
print twice(21)

sub twice(n)
    return n * 2
end sub
```
Una subrutina puede llamarse antes de que aparezca su definición, puede usar
`return` en cualquier lugar, y `return` sin valor da 0 o la cadena vacía. Los
argumentos que faltan son 0 o `""`.

```basic
print greet$("Renku")

sub greet$(name$)
    return "Hello, " + name$ + "!"
end sub
```
Los parámetros siempre son locales. Las demás variables son globales a menos que se
declare lo contrario:

- `local` hace que una variable sea local a esta llamada, empezando en 0 o `""`
  cada vez;
- `static` hace que una variable sea local a la subrutina pero conserva su valor
  entre llamadas;
- las matrices pueden declararse local o static sin `dim`.

```basic
count()
count()


sub count()
    static calls
    calls = calls + 1
    print calls
end sub
```
`numparams` (también escrito `numparam`) contiene el número de argumentos que
realmente se pasaron, lo que permite que una subrutina sirva para varias formas
de llamada:

```basic
print part$("123456789", 4)
print part$("123456789", 3, 7)

sub part$(a$, startpos, endpos)
    if (numparams = 2) return mid$(a$, startpos)
    return mid$(a$, startpos, endpos - startpos + 1)
end sub
```
`from` y `to` son palabras reservadas (vea el
[capítulo 16](16-Miscellaneous.html#reserved-words)), por eso los parámetros de
arriba se llaman `startpos` y `endpos`.

Una subrutina y una matriz no pueden compartir nombre, porque `name(...)` es
ambiguo entre una llamada y un elemento.

## Bibliotecas e import

Una biblioteca es un archivo `.yab` que define subrutinas y variables. `import`
la carga; el nombre del archivo se da sin `.yab`.

```basic
import mylib

print mylib.square(5)
```
Las subrutinas marcadas con `export` también están disponibles sin el prefijo de
la biblioteca; las no marcadas solo con él:

```basic
export sub square(n)
    return n * n
end sub
```
`import` busca en el directorio actual, luego en `libs` y `subs` bajo él, luego en
el directorio de configuración de RenkuBASIC
(`/boot/home/config/settings/renkubasic`) o en el directorio dado con
`\-librarypath` (vea el [capítulo 1](01-Introduction.html#command-line-options)).

## Terminar el programa

`end` detiene el programa. Si se abrió una ventana o se limpió la pantalla, el
intérprete imprime `\---Program done, press RETURN---` y espera, para que se pueda
leer la salida. `exit` detiene de inmediato y puede llevar un código de salida
(vea `exit` en el [capítulo 8](08-System_interactions.html#exit)).

## Interrupciones

Ctrl-C normalmente detiene el programa con un error. `on interrupt continue` ignora
Ctrl-C hasta que el programa termina o `on interrupt break` restaura el
predeterminado. Usar esto alrededor de una actualización de archivo es una
precaución sensata.

```basic
on interrupt continue
print "critical work"
on interrupt break
```

---------------------------------------------------------------

[Volver al índice](./index.html)
