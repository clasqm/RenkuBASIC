# 8\. Interacciones con el sistema

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](./index.html)

---------------------------------------------------------------


## Ejecutar otros programas

### system()

`system(command$)` entrega un comando al shell y devuelve su código de salida. La
salida del comando no se muestra; use `system$()` si la quiere. `sys()` es un
sinónimo de `system()`.

```basic
if (system("mkdir " + dir$) <> 0) error "could not create the directory"
```
### system$()

`system$()` ejecuta un comando y devuelve toda su salida como una sola cadena,
incluido el salto de línea final. `shell()`, `sys$()` y `shell$()` son sinónimos
de `system$()`. `chomp$()` elimina el salto de línea (vea
`chomp$()` en el [capítulo 3](03-Strings.html#chomp)).

```basic
print "Today is ", chomp$(system$("date"))
```
Algunos comandos de Posix tienen sus propias opciones que suprimen el salto de
línea.

**launch**

`launch file$` abre un archivo con la aplicación que RenkuOS asocia a su tipo. Una
URL o una dirección de correo electrónico también funciona.

```basic
launch "https://wayofrenkuos.miraheze.org"
```
## Fecha y hora

### date$

`date$` (sin paréntesis) devuelve una cadena de ancho fijo con seis campos
separados por guiones: número del día de la semana (0 = domingo), número del mes,
día del mes, año de cuatro dígitos, nombre abreviado del día de la semana y nombre
abreviado del mes.

```basic
dim f$(6)
n = split(date$, f$(), "-")
print f$(4), "-", f$(2), "-", f$(3)
```
### time$

`time$` (o `time$()`) devuelve cuatro campos separados por guiones: horas, minutos,
segundos y el número de segundos desde que empezó el programa. Los tres primeros
van rellenados con ceros a dos dígitos.

```basic
print "The time is ", left$(time$, 8)
```
### sleep, pause y wait

`sleep n`, `pause n` y `wait n` son tres nombres para el mismo comando: esperar
`n` segundos, donde `n` puede ser fraccionario. Un sleep no se puede interrumpir,
pero `inkey$(n)` espera una tecla como máximo `n` segundos (vea `inkey$` en el
[capítulo 7](07-Console_printing.html#inkey)).

```basic
print "Please wait ..."
sleep 1.5
print "done"
```
## Terminar y fallar

### exit

`exit` detiene el programa de inmediato. `exit n` también devuelve el código de
salida `n` al shell.

```basic
print "leaving now"
exit 1
```
### error

`error message$` imprime un error de RenkuBASIC con el número de línea actual y
detiene el programa. Úselo para rechazar entrada o estados imposibles.

```basic
a = 12
if (a > 10) error "value out of range: " + str$(a)
```
### iscomputeron

`iscomputeron` es 1 mientras la computadora está encendida. Existe para bucles sin
fin que deberían verse raros; en la práctica, use `while (1)` en su lugar.

```basic
while (iscomputeron)
    sleep 1
wend
```
## peek, peek$ y poke

### peek

`peek` lee números del intérprete y del sistema. Su argumento elige qué leer:


|Argumento                      |Devuelve                                           |
|---|---|
|`peek(n)`                      |el siguiente byte del archivo abierto `n`          |
|`"screenwidth"`, `"screenheight"`|tamaño de la terminal en caracteres, después de `clear screen`|
|`"desktopwidth"`, `"desktopheight"`|tamaño del escritorio en píxeles               |
|`"menuheight"`                 |altura de la barra de menú en píxeles              |
|`"scrollbarwidth"`             |ancho de una barra de desplazamiento vertical en píxeles|
|`"tabheight"`                  |altura de una pestaña en una vista de pestañas, en píxeles|
|`"argument"`                   |número de argumentos que quedan para el programa   |
|`"isbound"`                    |siempre 0 en RenkuBASIC, que no tiene programas bound|
|`"version"`                    |el número de versión mayor                        |
|`"loudness"`                   |el volumen actual del sistema                      |
|`"error"`                      |el número del último error de `open`/`seek` (vea abajo)|

```basic
print "Desktop: ", peek("desktopwidth"), "x", peek("desktopheight")
```
### peek$()

`peek$` lee cadenas:


|Argumento            |Devuelve                                 |
|---|---|
|`peek$("os")`        |el nombre del sistema operativo, `RenkuOS`|
|`peek$("version")`   |la cadena de versión completa            |
|`peek$("infolevel")` |`debug`, `note`, `warning`, `error` o `fatal`|
|`peek$("error")`     |una descripción del último error de `open`/`seek`|
|`peek$("library")`   |la biblioteca en la que está esta sentencia|
|`peek$("env", name$)`|el valor de una variable de entorno     |
|`peek$("argument")`  |el siguiente argumento dado al programa  |
|`peek$("refsreceived")`|el archivo con el que se abrió un archivo de datos|
|`peek$("loudness")`  |el volumen como cadena                   |

```basic
while (peek("argument"))
    print peek("argument"), ": ", peek$("argument")
wend
```
Los argumentos son los dados después del archivo del programa: en
`renkubasic app.yab one two`, `peek$("argument")` devuelve `one` y luego `two`, y
`peek("argument")` cuenta hacia atrás desde 2. Use esto para las opciones de la
línea de comandos:

```basic
print "Hello, ", peek$("argument")
```
### poke

`poke` cambia cosas que `peek` puede leer:

- `poke "infolevel", "debug"` cambia cuánto informa el intérprete;
- `poke #n, byte` escribe un byte en el archivo abierto `n`.

```basic
poke "infolevel", "note"
print "notes are now shown"
poke "infolevel", "warning"
```
### peek y poke con archivos

`peek(n)` devuelve el siguiente byte del archivo `n` y avanza la posición; `eof(n)`
le dice cuándo no queda nada. `poke #n, value` escribe un byte. Así se copia un
archivo byte a byte, y así se manejan los archivos binarios abiertos con un modo
`b` (vea el [capítulo 6](06-File_handling.html)).

```basic
open "a.txt" for reading as 1
open "b.txt" for writing as 2
while (not eof(1))
    poke #2, peek(1)
wend
close -2
```
### Errores de open y seek

Cuando `open` o `seek` se usan como condición, un fallo no detiene el programa, y
`peek("error")` (un número) o `peek$("error")` (un mensaje) lo explican.


|Código|Significado                       |
|---|---|
|2     |ese número de archivo ya está en uso|
|3     |no es un modo de archivo válido   |
|4     |no se pudo abrir el archivo       |
|5     |demasiados archivos abiertos      |
|9     |número de flujo no válido         |
|10    |seek no pudo posicionar el archivo|
|11    |seek en un archivo que no está abierto|
|12    |el modo de seek no es `begin`, `end` ni `here`|

```basic
if (open(1, "missing.txt") = 0) print peek$("error")
```
## El portapapeles

### clipboard copy y clipboard paste$

`clipboard copy text$` pone una cadena en el portapapeles del sistema,
reemplazando lo que había. `clipboard paste$` devuelve el contenido del
portapapeles como cadena.

```basic
clipboard copy "written by RenkuBASIC"
print clipboard paste$
```
## Archivos y directorios

Estas funciones trabajan con archivos por nombre en lugar de mediante flujos
numerados, y complementan los comandos del [capítulo 6](06-File_handling.html).
Todas devuelven cadenas.

### Constantes de directorio y currentdir$

RenkuBASIC fija estas constantes de cadena de solo lectura cuando arranca. El
programa no puede cambiarlas. Cada ruta viene sin barra final y sin salto de línea
final.

|Constante|Valor|
|---|---|
|`programdir$`|el directorio que contiene el programa actual, por ejemplo `/boot/home/Desktop`; vacío en modo directo|
|`startdir$`|el directorio desde el que se inició el programa; vacío en modo directo|
|`bindir$`|el directorio que contiene el ejecutable `renkubasic`|
|`syslibdir$`|el directorio que contiene la biblioteca `librenkubasic.so`|
|`userlibdir$`|el directorio que contiene las bibliotecas de RenkuBASIC, como las bibliotecas estándar|
|`desktopdir$`|el directorio del escritorio (`B_DESKTOP_DIRECTORY`)|
|`trashdir$`|el directorio de la papelera del sistema (`B_TRASH_DIRECTORY`)|
|`tempdir$`|el directorio temporal del sistema (`B_SYSTEM_TEMP_DIRECTORY`)|

El modo directo es ejecutar RenkuBASIC sin un archivo de programa. `currentdir$` es
una variable de cadena, no una constante. Contiene el directorio activo, como
`chomp$(system$("pwd"))`, y se vuelve a leer cada vez que se usa. Si un programa le
asigna un valor, el siguiente uso sigue devolviendo el directorio activo. Todos
estos nombres distinguen mayúsculas y minúsculas.

```basic
print "program: ", programdir$
print "started in: ", startdir$
print "now in: ", currentdir$
print "temp: ", tempdir$
```


|Función                           |Devuelve                                                     |
|---|---|
|`BFILE_SIZE$(file$)`               |el tamaño de un archivo, p. ej. `12.5 KB`                    |
|`BDIR_SIZE$(path$)`                |el tamaño total de un directorio                             |
|`BFILE_COPY$(source$, destination$)`|`3:File copied` si tuvo éxito; si no, un código de error y un mensaje|
|`BFILE_LINK$(target$, link$)`      |`3:Symlink created: ...`; si no, un código de error y un mensaje|
|`BFILE_DIR_EXISTS$(path$)`         |`1` si el archivo o directorio existe, `0` si no             |
|`BFILE_DELETE$(path$)`             |`1` si el archivo o directorio vacío se borró, `0` si no     |

### BFILE\_SIZE$()

```basic
print "size: ", BFILE_SIZE$("/boot/system/bin/renkubasic")
```
### BDIR\_SIZE$()

```basic
print "home directory: ", BDIR_SIZE$("/boot/home")
```
### BFILE\_COPY$()

```basic
print BFILE_COPY$("a.txt", "b.txt")
```
### BFILE\_LINK$()

```basic
print BFILE_LINK$("/boot/home/a.txt", "/boot/home/b.txt")
```
### BFILE\_DIR\_EXISTS$()

```basic
if (BFILE_DIR_EXISTS$("/boot/home") = "1") print "home exists"
```
### BFILE\_DELETE$()

```basic
print BFILE_DELETE$("/boot/home/old.txt")
```
## Atributos de archivo

RenkuOS guarda atributos junto al contenido de un archivo. Los comandos
`attribute` los leen y escriben; el nombre del atributo puede contener un espacio
de nombres como `Media:Width`.

### attribute set

`attribute set type$, name$, value$, file$` fija un atributo, reemplazándolo si
existe. El tipo es uno de `String`, `Int`, `i8`, `u8`, `i16`, `u16`, `i32`, `u32`,
`i64`, `u64`, `Double`, `Float`, `Mime`, `Bool` o `Time`.

```basic
attribute set "String", "MyApp:Comment", "written by RenkuBASIC", "notes.txt"
```
### attribute get$

`value$ = attribute get$ name$, file$` devuelve un atributo como cadena. Un nombre
vacío devuelve una lista de todos los atributos y sus tipos; nombre vacío y nombre
de archivo vacío devuelven el directorio del programa.

```basic
print attribute get$ "", "notes.txt"
```
### attribute get

`value = attribute get name$, file$` devuelve el valor numérico de un atributo, que
es 1 o 0 para los atributos `Bool`.

```basic
if (attribute get "BEOS:PREF_APP", "notes.txt") print "has a preferred app"
```
### attribute clear

`attribute clear name$, file$` borra un atributo.

```basic
attribute clear "MyApp:Comment", "notes.txt"
```
## Hilos

### thread get

`id = thread get option$, program$` encuentra un programa en ejecución. Con
`"teamid"` el programa es una línea de comandos completa; con `"threadid"` es un
nombre de programa. La función devuelve -1 si nada coincide.

```basic
print thread get "teamid", "/boot/system/bin/renkubasic"
```
### thread remove

`thread remove option$, id` mata un team o un hilo y devuelve 1 si tuvo éxito.
Esto puede colgar su sistema: úselo solo cuando sepa lo que está haciendo.

```basic
id = thread get "teamid", "/boot/home/kamikaze.yab"
print thread remove "teamid", id
```
## Localización

Estos comandos traducen las cadenas de su programa al idioma del usuario usando
archivos de catálogo.

### localize

`localize` activa la traducción automática para las cadenas de ventanas, widgets y
menús; `localize catalog$` nombra el catálogo que se usará, por ejemplo
`x-vnd.myprogram`.

```basic
localize "x-vnd.myprogram"
window open 100,100 to 300,200, "Win", "Win"
window close "Win"
```
Los catálogos viven en `/boot/system/data/locale/catalogs` (instalados) o en
`/boot/home/config/non-packaged/data/locale/catalogs` (durante el desarrollo), en
un directorio nombrado como el catálogo, con un archivo por idioma, como
`en.catalog` y `de.catalog`. Cada línea de un catálogo tiene la cadena original y
su traducción, ambas entre comillas:

```
# English        German
"File"           "Datei"
"Quit"           "Beenden"
```
### localize stop

`localize stop` desactiva la traducción automática de nuevo. Los widgets pueden no
funcionar correctamente hasta que se reactive la localización, así que use esto
solo por una buena razón.

```basic
localize stop
print "untranslated from here on"
```
### translate$()

`translate$(text$)` traduce una cadena usando el catálogo activo. Úselo para
mensajes que le llegan ya traducidos, como los mensajes de menú.

```basic
print translate$("File")
```
### language$

`language$` devuelve el idioma actual del sistema como un código de dos letras,
por ejemplo `en`, `de` o `fr`. Úselo para elegir mensajes o archivos traducidos.

```basic
a$ = language$
if (a$ = "de") print "Hallo"
```
### LANGUAGE_AVAILABLE$()

`LANGUAGE_AVAILABLE$(option$)` lista los idiomas instalados. `"code"` da códigos
como `en-EN`, `"realname"` da nombres como `English (Europe)`, y `"CD_with_index"`
o `"RN_with_index"` ponen un número delante de cada entrada.

```basic
print LANGUAGE_AVAILABLE$("code")
```
### TIMEZONES_AVAILABLE$ y DEFAULTTIMEZONE

`TIMEZONES_AVAILABLE$` lista las zonas horarias que conoce el sistema.
`DEFAULTTIMEZONE` devuelve la zona horaria actual como número.

```basic
print DEFAULTTIMEZONE
```
## Documentación incorporada

### doc

`doc` inicia un comentario que se recoge en lugar de ignorarse: el texto acaba en
la matriz `docu$()`, y `renkubasic -doc program.yab` lo imprime. `docu` y
`documentation` también se aceptan.

```basic
doc  This program adds two numbers.
doc  It is an example of embedded documentation.
input "First: ", a
input "Second: ", b
print a + b
```
### docu$()

`docu$()` contiene la documentación recogida, una línea por entrada, empezando en
el índice 1. `arraysize(docu$(), 1)` da el número de líneas.

```basic
for i = 1 to arraysize(docu$(), 1)
    print docu$(i)
next i

docu  A line of documentation.
```

---------------------------------------------------------------

[Volver al índice](./index.html)


