# 2\. Números

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](./index.html)

---------------------------------------------------------------


RenkuBASIC tiene un solo tipo de variable numérica: un valor de coma flotante de
doble precisión (lo que eso significa puede consultarlo en un manual de C.
Digamos simplemente que es más que suficiente para nuestros propósitos). La
aritmética de enteros, las fracciones, la trigonometría y las operaciones de bits
trabajan todos sobre los mismos valores; las funciones que necesitan un entero
(las funciones de bits, por ejemplo) convierten su argumento en silencio.

La consecuencia es que apenas tiene sentido forzar sus números al formato entero:
su programa no ahorrará memoria ni se ejecutará más rápido. Si está acostumbrado a
indicar variables enteras con el símbolo %, puede hacerlo, pero solo será un
pequeño recordatorio para usted mismo. Una división inesperada puede quitar el
entero de su variable y dejar el % en su sitio.

## Operadores aritméticos


|Operador|Significado          |Ejemplo        |
|---|---|
|`\+`    |suma                 |`print 2 + 3`  |
|`\-`    |resta, negación      |`print 5 - 2, -7`|
|`*`     |multiplicación       |`print 3 * 4`  |
|`/`     |división             |`print 7 / 2`  |
|`^` o `**`|potencia           |`print 2 ^ 10` |

`/` siempre produce una fracción: `7/2` es 3.5, no 3. Use `int()` o `floor()` para
obtener un número entero.

```basic
print 2 + 3, 10 - 4, 6 * 7, 7 / 2, 2 ^ 8
```
El resultado es `5 6 42 3.5 256`.

La potenciación solo produce un resultado cuando ese resultado es un número real:
la potencia de un número negativo con un exponente fraccionario no se calcula. Los
exponentes fraccionarios son una forma de sacar raíces, así que `x ^ 0.5` es la
raíz cuadrada de `x`:

```basic
print 9 ^ 0.5, 27 ^ (1/3)
```
Se aplica la precedencia habitual: primero la potenciación, luego la negación,
luego `*` y `/`, luego `\+` y `\-`; los paréntesis la anulan.

```basic
print 2 + 3 * 4, (2 + 3) * 4
```
## Operadores de comparación

Las comparaciones producen 1 cuando son verdaderas y 0 cuando son falsas, y pueden
usarse en cualquier lugar donde se pueda usar un número.


|Operador    |Significado                                                    |
|---|---|
|`=`         |igual (en una expresión; `=` al inicio de una sentencia asigna)|
|`<>`        |distinto                                                       |
|`<`, `>`, `<=`, `>=`|menor, mayor, menor o igual, mayor o igual               |

```basic
print 2 = 2, 2 <> 2, 3 < 4, 3 >= 4
```
Esto imprime `1 0 1 0`.

## Operadores lógicos

`and`, `or` y `not` trabajan sobre condiciones. `and` y `or` usan atajos lógicos: la
evaluación se detiene en cuanto se conoce la respuesta.

```basic
a = 0
if (a <> 0 and 10 / a > 2) print "impossible"
print "no division by zero happened"
```
RenkuBASIC reconoce la antigua palabra clave `let`: `a = 0` y `let a = 0` son
idénticos en funcionamiento. Pero hoy en día eso parece terriblemente anticuado.

Por otra parte, a todos nos gusta el código limpio y ordenado, pero a RenkuBASIC no
le importa si hay espacios alrededor del signo =. Los programadores de Bash
simplemente lanzan un enorme suspiro de alivio.

**Constantes**

### pi

La constante 3.14159265359. Es una constante, no una función: escriba `pi`, no
`pi()`, y no le asigne ningún valor.

```basic
print "The sine of 30 degrees is ", sin(30 * pi / 180)
```
### euler

La constante 2.71828182864, la base del logaritmo natural.

```basic
print euler
```
## Redondeo y números enteros

### abs()

`y = abs(x)` devuelve el valor absoluto de `x`.

```basic
print abs(-2), abs(2)
```
Imprime `2 2`.

### sig()

`y = sig(x)` devuelve 1, -1 o 0 según el signo de `x`.

```basic
print sig(-3), sig(0), sig(3)
```
### int()

`y = int(x)` devuelve la parte entera de `x`, descartando la fracción y redondeando
hacia cero, así que `int(-2.5)` es -2.

```basic
print int(2.5), int(-2.3)
```
### frac()

`y = frac(x)` devuelve la parte fraccionaria de `x`, es decir, `x - int(x)`.

```basic
for a = 1 to 3
    print frac(sqr(a))
next a
```
### floor()

`y = floor(x)` devuelve el mayor entero que no sea mayor que `x`. Para números
negativos difiere de `int()`: `floor(-1.5)` es -2.

```basic
print int(-1.5), floor(-1.5)
```
Imprime `\-1 -2`.

### ceil()

`y = ceil(x)` devuelve el menor entero que no sea menor que `x`.

```basic
print ceil(1.5), ceil(2)
```
Imprime `2 2`.

### round()

`y = round(x)` devuelve el entero más cercano, con las mitades redondeadas lejos de
cero, así que `round(2.5)` es 3 y `round(-2.5)` es -3.

```basic
print round(2.3), round(2.5), round(-2.5)
```
## Potencias y raíces

### sqr()

`y = sqr(x)` devuelve el cuadrado de `x`, igual que `x ^ 2`.

```basic
for a = 1 to 3
    print a, sqr(a)
next a
```
### sqrt()

`y = sqrt(x)` devuelve la raíz cuadrada de `x`, igual que `x ^ 0.5`.

```basic
for a = 1 to 3
    print a, sqrt(a)
next a
```
## Trigonometría

Todas las funciones trigonométricas reciben y devuelven radianes, no grados.
Multiplique por `pi / 180` para convertir grados a radianes.

### sin() y cos()

`y = sin(angle)` y `y = cos(angle)` devuelven el seno y el coseno de un ángulo en
radianes.

```basic
for d = 0 to 90 step 30
    print d, sin(d * pi / 180), cos(d * pi / 180)
next d
```
### tan()

`y = tan(angle)` devuelve la tangente de un ángulo en radianes.

```basic
print tan(45 * pi / 180)
```
### asin(), acos() y atan()

Estas son las funciones inversas: devuelven el ángulo (en radianes) cuyo seno,
coseno o tangente es el argumento.

`atan()` tiene una forma de dos argumentos. `atan(y, x)` devuelve el ángulo del
punto `(x, y)`, en el rango `\-pi` a `pi`, mientras que `atan(y/x)` está limitado
de `\-pi/2` a `pi/2`.

```basic
print asin(0.5), acos(0.5), atan(1)
print atan(-0, -1), atan(-0, 1)
```
### exp() y log()

`exp(x)` devuelve `e` elevado a la potencia `x`; `log(x)` devuelve el logaritmo
natural, y `log(x, base)` el logaritmo en otra base.

```basic
print exp(1), log(euler), log(8, 2)
```
Imprime `2.71828 1 3`.

## Máximo, mínimo y resto

### max() y min()

`max(a, b)` y `min(a, b)` devuelven el mayor y el menor de sus dos argumentos.

```basic
print max(3, 7), min(3, 7)
```
### mod()

`mod(a, b)` devuelve el resto de la división `a / b`. Para números positivos es
igual que `a - b * int(a / b)`.

```basic
for a = 1 to 6
    print a, mod(a, 3)
next a
```
## Números aleatorios

### ran()

`ran()` devuelve un número aleatorio desde 0 hasta 1, sin incluir 1. `ran(n)`
devuelve uno desde 0 hasta `n`, sin incluir `n`.

```basic
for a = 1 to 3
    print ran(), int(ran(100))
next a
```
La secuencia se siembra con el reloj cuando empieza el programa, así que cada
ejecución es diferente.

## Operaciones de bits

Las funciones de bits convierten sus argumentos en enteros de 32 bits y trabajan
sobre su representación binaria.

### and(), or(), xor() y eor()

```basic
print and(6, 3), or(6, 3), xor(7, 4)
```
Imprime `2 7 3`. `eor()` es otro nombre para `xor()`.

### bitnot()

`bitnot(x)` invierte todos los bits de `x`.

```basic
print bin$(bitnot(17))
```
### shl() y shr()

`shl(x, n)` desplaza `x` `n` bits a la izquierda, rellenando con ceros, lo que es
multiplicar por 2^n. `shr(x, n)` desplaza a la derecha, descartando los bits que
caen.

```basic
for i = 0 to 5
    print shl(1, i), shr(32, i)
next i
```
## Conversión de números

### bin$()

`bin$(n)` devuelve la representación binaria de un número como cadena. Los números
negativos llevan un `\-` delante.

```basic
for a = 1 to 5
    print a, bin$(a)
next a
```
### hex$()

`hex$(n)` devuelve la representación hexadecimal de un número.

```basic
print hex$(255), hex$(4095)
```
### dec()

`dec(s$)` convierte una cadena hexadecimal en un número, y `dec(s$, 2)` una cadena
binaria. Solo se admiten las bases 2 y 16.

```basic
print dec("ff"), dec("1010", 2)
```
Imprime `255 10`.

### str$() y val()

`str$(n)` convierte un número en una cadena y `val(s$)` convierte el número
inicial de una cadena en un número. Se describen con las otras funciones de
cadena en el [capítulo 3](03-Strings.html).

## Imprimir números

`print` imprime un número sin ceros finales y con tantos dígitos como necesite el
valor; los valores muy grandes y muy pequeños pasan a notación exponencial. Para
controlar el formato, use `print using` (vea el
[capítulo 7](07-Console_printing.html#print-using)).

```basic
print 1/3, 1e20, 1e-20
```

---------------------------------------------------------------

[Volver al índice](./index.html)
