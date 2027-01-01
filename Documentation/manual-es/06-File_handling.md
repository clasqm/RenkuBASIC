# 6\. Manejo de archivos

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](./index.html)

---------------------------------------------------------------


RenkuBASIC lee y escribe texto a través de archivos numerados. `open` le da un
número, `print #` e `input #` lo usan, y `close` lo devuelve.

Comparado con algunos otros dialectos, las facilidades de manejo de archivos de
RenkuBASIC son fáciles de aprender. Créanos, ¡BaCon es mucho más difícil!

Puede tener un máximo teórico de 124 archivos abiertos simultáneamente. Por favor,
no lo haga.

## open

La forma más simple abre un archivo para lectura:

```basic
open 1, "notes.txt"
line input #1 a$
print a$
close 1
```
El número de archivo puede escribirse con un signo de almohadilla, y el modo puede
darse como una cadena o como una cláusula `for ... as`:

```basic
open "log.txt" for writing as #2
print #2 "a line"
close #2
```

|Modo                        |Significado                                                            |
|----------------------------|-----------------------------------------------------------------------|
|`"r"` o `for reading`       |solo lectura; el archivo debe existir (el predeterminado)              |
|`"r+"`                      |lectura y escritura; se crea si falta, pero `print #` no funciona, solo `poke`|
|`"w"` o `for writing`       |solo escritura; se crea, y un archivo existente se vacía               |
|`"a"` o `for appending`     |añadir al final; se crea si falta                                      |
|con `b`, p. ej. `"rb"`      |modo binario en lugar de modo texto                                    |

`open` también se puede usar como función. Entonces devuelve el número de archivo,
o 0 si el archivo no se pudo abrir, así que funciona en una condición.
`peek$("error")` le dice qué salió mal, y los códigos se listan en
[el capítulo 8](08-System_interactions.html#open-and-seek-errors):

```basic
f = open("missing.txt", "r")
if (f = 0) print "could not open: ", peek$("error")
```
Si omite el número, `open()` elige uno y lo devuelve:

```basic
f = open("notes.txt")
print eof(f)
close f
```
Sin embargo, si deja que open() elija el número, solo examina del 1 al 123, así que
el selector automático llega como máximo a 123 canales; el #124 solo se alcanza
nombrándolo explícitamente.

**close**

`close n` cierra un archivo; `close -2` cierra todos los archivos abiertos. Cerrar
libera el número para reutilizarlo y vacía la salida pendiente.

```basic
open "data.txt" for writing as 1
print #1 "one"
close -2
```
Cerrar los canales que ya no se necesitan lo antes posible es una de las
habilidades más importantes que aprender en RenkuBASIC.

**Escribir: print**

`print #n` escribe en un archivo exactamente como `print` escribe en la pantalla:
una coma separa los elementos con un tabulador, un punto y coma final suprime el
salto de línea, y `using` formatea los números. Vea el
[capítulo 7](07-Console_printing.html#print).

```basic
open "table.txt" for writing as 1
for i = 1 to 3
    print #1 i, i * i
next i
close 1
```
## freefile

`freefile` devuelve el número de archivo más bajo que no está en uso. Úselo cuando
tome un número de archivo usted mismo. El resultado es un número, así que
`handle = freefile` también funciona sin paréntesis.

```basic
handle = freefile : open "file.txt" for writing as #handle
print #handle "written through the first free channel"
close #handle
```
Si todos los canales están en uso, `freefile` devuelve 0.

## kill, rm y del

`kill filename$` borra un archivo por completo. `rm` y `del` son sinónimos de
`kill`. El nombre debe ser un solo archivo: si contiene `*` o `?`, `kill` no borra
nada y devuelve 2. `kill` devuelve:

|Código|Significado|
|---|---|
|0|el archivo se borró|
|1|el archivo no existe|
|2|el nombre contiene `*` o `?`, o no es un solo nombre de archivo|
|4|algún otro fallo, por ejemplo un directorio o falta de permiso|

Tanto `kill "old.txt"` como `x = kill "old.txt"` son válidos.

```basic
x = kill "old.txt"
if (x = 1) print "no such file"
```

## trash

`trash filename$` mueve un archivo a la papelera del sistema. Como `kill`, solo
acepta un nombre de archivo. Los códigos de retorno son los mismos que para `kill`:
0 si tuvo éxito, 1 si el archivo no existe, 2 si el nombre contiene `*` o `?`, y 4
para cualquier otro fallo. `x = trash "old.txt"` es válido.

```basic
x = trash "old.txt"
if (x <> 0) print "could not move the file to the trash: ", x
```

## Leer: input # y line input

`line input #n` lee una línea completa, incluidos los espacios, sin el salto de
línea final. `input #n` lee un elemento cada vez y se detiene en el espacio en
blanco, así que tres variables toman tres palabras de la línea.

```basic
open "table.txt"
line input #1 a$
print a$
close 1
open "words.txt" for writing as 1
print #1 "alpha beta"
close 1
open 1, "words.txt"
input #1 first$, second$
print second$, first$
close 1
```
## eof()

`eof(n)` devuelve 1 cuando no queda nada por leer, 0 en caso contrario. Repita con
`while (not eof(n))` para leer un archivo completo:

```basic
open 1, "notes.txt"
while (not eof(1))
    line input #1 a$
    print a$
wend
close 1
```
## seek y tell

`seek #n, position` mueve la posición de lectura/escritura. El tercer argumento
opcional indica desde qué punto se cuenta la posición: `"begin"` (el
predeterminado), `"end"` o `"here"`.

`tell(#n)` devuelve la posición actual en bytes.

```basic
open 1, "notes.txt"
seek #1, 0, "end"
print "size: ", tell(#1)
close 1
```
Escribir en una posición sobrescribe los bytes que hay allí; no los inserta. Para
averiguar el tamaño de un archivo, la combinación de buscar el final y tell de
arriba es la forma tradicional, y `BFile_Size$()` (vea
`BFile_Size$()` en el [capítulo 8](08-System_interactions.html#bfile_size)) es la
forma directa.

## Leer y escribir bytes individuales

`peek(n)` devuelve el siguiente byte de un archivo abierto como número y avanza la
posición; al final del archivo produce un error, así que compruebe con `eof()`.
`poke #n, byte` escribe un byte. Así se manejan los archivos binarios; ábralos con
un modo `b`.

```basic
open 1, "notes.txt", "rb"
while (not eof(1))
    print peek(1), " "
wend
close 1
```
## Archivos y el resto del manual

`peek` y `poke` se describen en el [capítulo 8](08-System_interactions.html#peek),
junto con las funciones `BFile_*` para copiar, borrar, enlazar y medir archivos, y
los comandos `attribute` para los atributos de archivo de RenkuOS. `filepanel` en
el [capítulo 9](09-Alerts_and_filepanels.html#filepanel) pide al usuario un nombre
de archivo.


---------------------------------------------------------------

[Volver al índice](./index.html)
