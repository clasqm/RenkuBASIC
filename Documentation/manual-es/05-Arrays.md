# 5\. Matrices y datos

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](./index.html)

---------------------------------------------------------------


Una matriz guarda muchos valores bajo un nombre. Las matrices numéricas se
escriben `a(...)`, las matrices de cadenas `a$(...)`.

## dim

`dim` crea una matriz, o agranda una existente. Sus argumentos son el índice más
alto de cada dimensión, y los índices empiezan en 0, así que `dim a(5)` le deja los
elementos `a(0)` a `a(5)`, seis en total. Los elementos empiezan como 0 o `""`.

```basic
dim a(5)
for i = 1 to 5
    a(i) = i * i
next i
print a(1), a(5)
```
Se pueden crear varias matrices en una línea, y las matrices pueden tener hasta
diez dimensiones:

```basic
dim a(10, 20), names$(5)
a(3, 4) = 12
names$(0) = "zero"
print a(3, 4), names$(0)
```
No recomendamos usar demasiadas dimensiones. Las computadoras no tienen problema
con muchas dimensiones, pero los seres humanos sí.

Esto representa una matriz de una dimensión: `dim a(12)`

![Una matriz de una sola dimensión](../manual-images/5.0.png)

Nuestro viejo amigo la hoja de cálculo ilustra la matriz de dos dimensiones:
`dim a(1000, 3000)`

![Matriz de 2 dimensiones](../manual-images/5.1.png)

Incluso tres dimensiones podemos manejar: `dim a(6,10,5)`

![Una hoja de cálculo de tres dimensiones](../manual-images/5.2.png)

Pero después de eso, ¿cómo se ven las cosas? Si no puede visualizarlo, no puede
programarlo. Y desde luego no puede depurarlo. Así que aunque RenkuBASIC pueda
manejar matrices de diez dimensiones, créanos, usted no puede.

`dim` solo puede agrandar. Llamarlo de nuevo con un tamaño mayor conserva los
valores antiguos y llena los elementos nuevos con 0 o `""`; llamarlo con un tamaño
menor no hace nada. El número de dimensiones de una matriz existente no se puede
cambiar. `redim` es un sinónimo exacto de `dim`.

```basic
dim a(5)
a(3) = 99
dim a(8)
print a(3), a(8)
```
Imprime `99 0`.

Dentro de una subrutina, `local a(5)` o `static a(5)` crea una matriz local sin
`dim` (vea el [capítulo 4](04-Loops_and-conditions.html#subroutines)).

## Referencias a matrices

`a()` con paréntesis vacíos se refiere a la matriz completa. Pase una referencia a
matriz a una subrutina y la subrutina trabaja sobre la matriz del llamador, no
sobre una copia, así que puede cambiar los elementos. Esta es también la única
forma en que una subrutina puede devolver varios valores.

```basic
dim n(5)
fill(n())
print n(1), n(5)

sub fill(arr())
    local i
    for i = 1 to 5 : arr(i) = i : next i
end sub
```
## arraydim()

`n = arraydim(a())` devuelve el número de dimensiones de una matriz: 1 para un
vector, 2 para una matriz y así sucesivamente.

```basic
dim a(10, 10), b(10)
print arraydim(a()), arraydim(b())
```
Imprime `2 1`.

## arraysize()

`n = arraysize(a(), d)` devuelve el índice más alto en la dimensión `d` de la
matriz. Para `dim a(10, 20)`, `arraysize(a(), 1)` es 10 y `arraysize(a(), 2)` es
20, coincidiendo con los números dados a `dim`.

```basic
dim a(10, 20)
for i = 1 to arraysize(a(), 1)
    for j = 1 to arraysize(a(), 2)
        a(i, j) = i * j
    next j
next i
print a(10, 20)
```
## arrayerase()

`arrayerase(a())` borra una matriz completa, liberando su memoria. Informa
`array 'a()' is Deleted` en la salida estándar.

```basic
dim a(5)
a(1) = 1
arrayerase(a())
print "array removed"
```
Solo se pueden borrar así matrices completas; los elementos individuales no se
pueden quitar. Ponga un elemento en 0 o `""` para vaciarlo.

## Datos almacenados: data y read

`data` guarda valores literales en el programa; `read` los recupera, una variable
cada vez, en el orden en que aparecen. Números y cadenas se pueden mezclar en una
sentencia `data`, y un programa puede contener tantas sentencias `data` como
quiera.

```basic
read name$, age
print name$, " is ", age

data "Ada", 36
```
`read` también puede llenar elementos de matrices. Esta es la forma clásica de
cargar una tabla en una matriz:

```basic
dim prime(5)
for i = 1 to 5 : read prime(i) : next i
print prime(5)

data 2, 3, 5, 7, 11
```
`read` y `data` deben coincidir en tipo: leer un número en una variable de cadena o
al revés es un error. Cuando los datos se agotan, `read` produce un aviso o un
error y la variable queda en 0 o `""`.

¿Cómo puede ser útil esto? Considere el formato
[Netpbm](https://en.wikipedia.org/wiki/Netpbm). RenkuOS tiene traductores que
escriben archivos .pbm y .ppm, archivos gráficos codificados por completo en
ASCII. Se pueden guardar como sentencias data, leer y restaurar según sea
necesario, y luego usar como gráficos. De esta forma, distribuye un solo archivo
en lugar de un montón de pequeños archivos gráficos que podrían corromperse o
perderse. Si quiere verlo en acción, vea el editor de texto Trope en los
ejemplos.

## restore

`restore` mueve el puntero de datos al principio, así que el siguiente `read`
empieza de nuevo en la primera sentencia `data`. Con una etiqueta, la lectura
empieza en la primera sentencia `data` después de esa etiqueta, lo que permite
varios conjuntos de datos independientes en un programa.

```basic
for pass = 1 to 2
    restore
    read a, b
    print a, b
next pass

data 1, 2
```
Con etiquetas:

```basic
restore german
read one, one$
print one, one$
end

label german
data 1, "eins"
```
El elemento 0 de una matriz es un elemento normal. Las funciones de cadena
`token()` y `split()` (vea `token()` en el [capítulo 3](03-Strings.html#token))
cambian el tamaño de la matriz que reciben y dejan el elemento 0 sin usar, así que
los bucles sobre sus resultados empiezan en 1.

Lo que no es posible (y lo hemos intentado muchísimas veces) es definir `label1`,
`label2`, `label3`, etc., y luego calcular cuál usar: algo como
`restore "label" + chr$(choice)` simplemente no funciona.

Lo mejor que puede hacer es algo más parecido a

```basic
if choice = 1 then
    restore label1
elsif choice=2 then
    restore label2
else
    restore label3
end if
```
Sí, es torpe. Pero eso es solo una restricción de nuestro lenguaje elegido.

---------------------------------------------------------------

[Volver al índice](./index.html)
