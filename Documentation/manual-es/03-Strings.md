# 3\. Cadenas

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](./index.html)

---------------------------------------------------------------


Una cadena es un trozo de texto. Las variables de cadena terminan en `$`, los
literales de cadena se encierran entre comillas dobles, y las funciones de cadena
terminan en `$` cuando devuelven una cadena.

Una cadena es una secuencia de bytes, sin límite de longitud por debajo de la
memoria disponible. No hay un tipo de carácter separado: una palabra clave como
`len()` cuenta bytes, y la mayoría de las funciones de este capítulo trabajan
sobre bytes, así que un texto UTF-8 se mide en bytes y no en caracteres. Use
`ulen()` cuando necesite el número de caracteres Unicode en un texto UTF-8. Cuando
decimos texto, queremos decir ASCII de 7 bits: las letras y números que puede ver
en un teclado de inglés de EE. UU. Por ahora, RenkuBASIC no se lleva bien con los
caracteres Unicode. Esto es algo que pretendemos corregir en versiones futuras.

## Unir cadenas

El operador `\+` une cadenas:

```basic
name$ = "Renku"
print "Hello, " + name$ + "!"
```
`\+` nunca mezcla un número y una cadena: la conversión se hace con `str$()` y
`val()`.

## Comparar cadenas

Las cadenas se comparan letra por letra. `=`, `<>`, `<`, `>`, `<=` y `>=`
funcionan todos y devuelven 1 o 0:

```basic
if ("apple" < "banana") print "apple comes first"
```
La comparación distingue mayúsculas y minúsculas, porque las mayúsculas se ordenan
antes que las minúsculas; `lower$()` y `upper$()` ayudan cuando el caso no debe
importar.

## Longitud y conversión

### len()

`n = len(s$)` devuelve el número de bytes de `s$`.

```basic
print len("RenkuBASIC"), len("")
```
Imprime `10 0`.

### ulen()

`n = ulen(s$)` devuelve el número de caracteres Unicode de `s$`. La cadena se lee
como texto UTF-8, así que los caracteres fuera de ASCII cuentan como un carácter
cada uno.

```basic
print len("café"), ulen("café")
```
Imprime `5 4`.

### str$()

`s$ = str$(n)` convierte un número en una cadena. Un segundo argumento opcional
es un formato, ya sea al estilo de `printf` de C o como imagen de la salida
deseada con `\#` para los dígitos.

```basic
print str$(42), str$(pi, "%2.3f"), str$(1000*pi, "##,###.##")
```
Imprime `42 3.142 3,141.59`. En las formas de estilo C, `%f` y `%g` con ancho y
precisión se comportan como en C. En las formas de imagen, `\#` representa un
dígito, el punto decimal es un `.` literal y las comas agrupan los dígitos. Un
tercer argumento sustituye la coma y el punto, p. ej. `str$(x, "##,###.##", ".,")`
para idiomas que escriben `3.141,59`.

Si el número no cabe en la imagen — demasiados dígitos antes del punto — la propia
cadena de formato se devuelve sin cambios, así que revise sus formatos.

### val()

`n = val(s$)` devuelve el número al inicio de `s$`. Se permiten espacios
iniciales; si la cadena no empieza por un número, `val()` devuelve 0.

```basic
print val("12.5"), val(" 7 apples"), val("none")
```
Imprime `12.5 7 0`.

### asc()

`n = asc(s$)` devuelve el código del primer carácter de `s$`.

```basic
print asc("A"), asc("a")
```

### uasc() y utf8()

`n = uasc(s$)` devuelve el punto de código Unicode del primer carácter de `s$`.
La cadena se lee como texto UTF-8. `utf8()` es un sinónimo de `uasc()`.

```basic
print uasc("A"), uasc("葉")
```
Imprime `65 33865`.

### chr$()

`s$ = chr$(n)` devuelve el carácter con código `n`. Los caracteres de control
también se pueden escribir con secuencias de escape dentro de un literal (vea el
[capítulo 16](16-Miscellaneous.html#escape-sequences)).

**Tabla de códigos de caracteres:**

```
    0 NUL    16 DLE    32      48 0    64 @    80 P    96 `   112 p 
    1 SOH    17 DC1    33 !    49 1    65 A    81 Q    97 a   113 q 
    2 STX    18 DC2    34 "    50 2    66 B    82 R    98 b   114 r 
    3 ETX    19 DC3    35 #    51 3    67 C    83 S    99 c   115 s 
    4 EOT    20 DC4    36 $    52 4    68 D    84 T   100 d   116 t 
    5 ENQ    21 NAK    37 %    53 5    69 E    85 U   101 e   117 u 
    6 ACK    22 SYN    38 &    54 6    70 F    86 V   102 f   118 v 
    7 BEL    23 ETB    39 '    55 7    71 G    87 W   103 g   119 w 
    8 BS     24 CAN    40 (    56 8    72 H    88 X   104 h   120 x 
    9 HT     25 EM     41 )    57 9    73 I    89 Y   105 i   121 y 
   10 LF     26 SUB    42 *    58 :    74 J    90 Z   106 j   122 z 
   11 VT     27 ESC    43 +    59 ;    75 K    91 [   107 k   123 { 
   12 FF     28 FS     44 ,    60 <    76 L    92 \   108 l   124 | 
   13 CR     29 GS     45 -    61 =    77 M    93 ]   109 m   125 } 
   14 SO     30 RS     46 .    62 >    78 N    94 ^   110 n   126 ~ 
   15 SI     31 US     47 /    63 ?    79 O    95 _   111 o   127 DEL 

print "a", chr$(10), "b"
```
Imprime `a` y `b` en líneas separadas porque el carácter 10 es LF, que significa
Line Feed. De los primeros 32 caracteres, 10 y 27 son los únicos que
probablemente interesen a los programadores de RenkuBASIC.

### uchr$()

`s$ = uchr$(n)` devuelve el carácter UTF-8 con punto de código Unicode `n` en
decimal. Por ejemplo, `uchr$(33865)` devuelve `葉`. Para la tabla de puntos de
código, vea la
[tabla de caracteres UTF-8](https://www.w3schools.com/charsets/ref_html_utf8.asp).

```basic
print uchr$(33865)
```
Imprime `葉`.

## Descomponer cadenas

Las posiciones en las cadenas cuentan desde 1, no desde 0.

### left$()

`s$ = left$(text$, n)` devuelve los primeros `n` caracteres de `text$`. También se
puede asignar a ella, lo que sobrescribe esos caracteres en su lugar:

```basic
a$ = "Heiho World!"
left$(a$, 5) = "Hello"
print a$
```
Imprime `Hello World!`. Asignar nunca cambia la longitud de la cadena.

### right$()

`s$ = right$(text$, n)` devuelve los últimos `n` caracteres, y se le puede asignar
de la misma forma que a `left$`.

```basic
print right$("RenkuBASIC", 5)
```
Imprime `BASIC`.

### mid$()

`s$ = mid$(text$, start, n)` devuelve `n` caracteres a partir de la posición
`start`. Sin el tercer argumento devuelve todo hasta el final de la cadena. También
se puede asignar a `mid$`.

```basic
a$ = "Hello World!"
mid$(a$, 7, 5) = "there"
print a$
```
Imprime `Hello there!`.

### uleft$(), uright$() y umid$()

Estas son las versiones con soporte Unicode de `left$()`, `right$()` y `mid$()`.
Cuentan posiciones y longitudes en caracteres Unicode, no en bytes. Sin el tercer
argumento, `umid$()` devuelve todo desde `start` hasta el final de la cadena.

```basic
print uleft$("café", 3), uright$("café", 2), umid$("café", 2, 2)
```
Imprime `caf fé af`.

### instr()

`p = instr(text$, find$)` devuelve la posición de la primera aparición de `find$`
en `text$`, o 0 si no está. Un tercer argumento fija la posición en la que empieza
la búsqueda.

```basic
print instr("abcabc", "bc"), instr("abcabc", "bc", 3), instr("abc", "z")
```
Imprime `2 5 0`.

### rinstr()

`p = rinstr(text$, find$)` devuelve la posición de la última aparición. Un tercer
argumento fija dónde empieza la búsqueda.

```basic
print rinstr("foofoofoobar", "foo"), instr("foofoofoobar", "foo")
```
Imprime `7 1`.

### token()

`n = token(text$, array$())` divide `text$` en palabras y las guarda en una matriz
de cadenas, cuyo tamaño se ajusta según sea necesario (vea el
[capítulo 5](05-Arrays.html) para las matrices). Sin un tercer argumento, los
espacios y tabuladores separan las palabras; un tercer argumento es un conjunto de
caracteres delimitadores. `token()` nunca produce elementos vacíos y devuelve su
número. El elemento 0 de la matriz no se usa.

```basic
dim w$(8)
n = token("one,two;three", w$(), ",;")
for i = 1 to n : print w$(i) : next i
```
### split()

`n = split(text$, array$())` es como `token()`, pero conserva los elementos
vacíos: cada delimitador produce un nuevo elemento. Devuelve el número de
elementos.

```basic
dim w$(8)
n = split("a,,b", w$(), ",")
print n, " tokens"
```
Imprime `3 tokens`.

## Cambiar el caso y los extremos

### upper$() y lower$()

`upper$(s$)` devuelve la cadena en mayúsculas, `lower$(s$)` en minúsculas.

Solo se cambian las letras ASCII. `ucase$()` y `lcase$()` son sinónimos de
`upper$()` y `lower$()`.

```basic
print upper$("Renku"), lower$("BASIC")
print ucase$("Renku"), lcase$("BASIC")
```

### uupper$(), uucase$(), ulower$() y ulcase$()

Estas son las versiones con soporte Unicode de `upper$()`, `lower$()` y sus
sinónimos. También cambian el caso de letras Unicode fuera de ASCII. `uucase$()`
es un sinónimo de `uupper$()`, y `ulcase$()` es un sinónimo de `ulower$()`.

```basic
print uupper$("café"), ulower$("CAFÉ")
print uucase$("café"), ulcase$("CAFÉ")
```
Imprime `CAFÉ café` en ambas líneas.

### ltrim$(), rtrim$() y trim$()

Estas eliminan espacios en blanco (espacios y tabuladores) del extremo izquierdo,
del extremo derecho o de ambos extremos de una cadena.

```basic
a$ = "  Hello  "
print "[" + trim$(a$) + "]", "[" + ltrim$(a$) + "]", "[" + rtrim$(a$) + "]"
```
### chomp$()

`chomp$(s$)` elimina un salto de línea final, si lo hay. Esto es útil para la
salida de `system$()`, que termina en un salto de línea (vea el
[capítulo 8](08-System_interactions.html)).

```basic
print "Hello " + chomp$("world\n") + "!"
```
## Buscar con patrones

### glob()

`glob(text$, pattern$)` devuelve 1 si todo `text$` coincide con `pattern$`. En un
patrón, `*` coincide con cualquier número de caracteres (incluido ninguno) y `?`
coincide exactamente con uno. La coincidencia distingue mayúsculas y minúsculas.

```basic
print glob("abc", "a*"), glob("abc", "a?"), glob("abc", "A*")
```
Imprime `1 0 0`.

## Reemplazar texto

### htm2utf$()

`s$ = htm2utf$(text$)` convierte cada ficha numérica de carácter HTML de `text$` al
carácter UTF-8 que representa. Las fichas pueden ser decimales (`&#233;`) o
hexadecimales (`&#xE9;`). El resto del texto queda como está.

```basic
print htm2utf$("Caf&#233;")
```
Imprime `Café`.

### utf2htm$()

`s$ = utf2htm$(text$)` convierte cada carácter no ASCII de `text$` en una ficha
decimal de carácter HTML, usando el punto de código Unicode. Los caracteres ASCII
quedan como están.

```basic
print utf2htm$("Café")
```
Imprime `Caf&#233;`.

### str_replace$()

`str_replace$(text$, find$, replace$)` devuelve `text$` con cada aparición de
`find$` reemplazada por `replace$`.

```basic
print str_replace$("one fish, two fish", "fish", "cat")
```
Imprime `one cat, two cat`. La función no cambia sus argumentos; asigne el
resultado a una variable si quiere conservarlo.

## Cadenas que se cambian a sí mismas

`left$()`, `right$()` y `mid$()` son las únicas funciones que pueden aparecer a la
izquierda de una asignación. Nunca cambian la longitud de la cadena: el reemplazo
se escribe sobre los caracteres existentes, y el exceso se descarta (o la cadena
se rellena con espacios si el reemplazo es más corto, en cuyo caso puede ver
espacios finales).

```basic
s$ = "12345678"
mid$(s$, 3, 4) = "abcd"
print s$
```
Imprime `12abcd78`.

Otra forma de hacerlo sería

```basic
s$ = "12345678"
print left$(s$, 2) + "abcd" + mid$(s$, 7)
```
Use la forma que le resulte más cómoda.

## Funciones de cadena con soporte Unicode

Los comandos clásicos de manejo de cadenas probablemente sean más rápidos que los
nuevos de Unicode, pero los comandos con soporte Unicode funcionan igual de bien
en cadenas que son ASCII puro, y el programador no necesita preocuparse si una
cadena Unicode se ha colado de algún modo en los datos. Mientras mantenemos ambos
conjuntos por ahora, parece probable que en una futura versión de RenkuBASIC los
comandos clásicos sigan viviendo solo como sinónimos de los comandos con soporte
Unicode.

---------------------------------------------------------------

[Volver al índice](./index.html)
