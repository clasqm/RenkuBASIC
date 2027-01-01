# 1\. Introducción

- - -
**Tabla de contenido**

{{TOC}}

[Volver al índice](./index.html)

- - -
## Qué es RenkuBASIC

RenkuBASIC es un intérprete de BASIC tradicional con una interfaz gráfica moderna.
Entiende las construcciones clásicas de BASIC - números de línea, `goto`,
`gosub`, `read`/`data`, variables de cadena que terminan en `$` \- y añade
subrutinas y funciones adecuadas, bibliotecas, matrices, bucles estructurados y
acceso directo a la interfaz de usuario de RenkuOS.

Se basa en [yab](https://github.com/lorglas/yab), que a su vez se basa en
[yabasic](https://github.com/marcIhm/yabasic). Los programas escritos para yab
suelen ejecutarse sin cambios. Los programas de yabasic se ejecutarán siempre que
no invoquen la "ventana gráfica". RenkuBASIC es la edición para RenkuOS de esta
tradición de programación: los comandos gráficos hablan la API de RenkuOS, el
intérprete se registra como aplicación de RenkuOS y un pequeño stub de lanzador
da a cada programa su propia entrada en el Deskbar y en "Aplicaciones recientes"
(vea el [apéndice D](Appendix-D.html)).

RenkuBASIC se compone del ejecutable `renkubasic` y la biblioteca
`librenkubasic.so`. Eso es todo lo que realmente necesita. Hay un intérprete para
programas de consola y programas con interfaz gráfica. Un programa que no abre
ninguna ventana se comporta como cualquier BASIC de terminal; uno que abre una
ventana obtiene una aplicación de RenkuOS, sin importar qué tradición use.
RenkuBASIC puede ejecutar este código de línea de comandos de hace 50 años:

![Hammurabi](../manual-images/1.2.png)

y puede crear un programa GUI moderno cargado de widgets plenamente funcionales:

![AllInOne](../manual-images/1.3.png)

y cualquier cosa intermedia.

### Ejecutar un programa

Escriba su programa en un editor de texto y guárdelo con la extensión `.yab`, por
ejemplo `Hello.yab`. Luego ejecútelo desde una Terminal:

```sh
renkubasic Hello.yab
```
También puede iniciar un programa desde el Tracker si hace que `renkubasic` sea el
programa que abre archivos `.yab`, o si crea un stub de lanzador para él (vea el
[apéndice D](Appendix-D.html)).

El intérprete lee el archivo, lo compila y lo ejecuta. Los errores se informan con
el número de línea y el texto que los causa; nada se ejecuta hasta que todo el
programa se ha analizado y compilado, así que cualquier error de sintaxis impide
que el programa se inicie.

Un entorno de desarrollo integrado (IDE) es un editor de texto más sofisticado, en
el que puede ejecutar su programa con solo pulsar un botón. RenkuBASIC no incluye
un IDE. Eso no significa que nunca lo haya, solo que cualquier IDE que
desarrollemos para el lenguaje se distribuirá en paquetes separados.

## Un primer programa

Guarde esto como `Hello.yab` (o `test.bas`, o lo que quiera, realmente), y
ejecútelo:

```basic
print "Hello, world!"
name$ = "RenkuBASIC"
print "This is " + name$
```
![¡Nuestro primer programa!](../manual-images/1.0.png)

`print` escribe en la ventana de Terminal (vea el
[capítulo 7](07-Console_printing.html)). La segunda línea asigna una cadena a la
variable `name$`; el `$` marca una variable de cadena, y una variable sin `$`
contiene un número.

Cada programa de RenkuBASIC es una aplicación de RenkuOS, así que tiene una firma
MIME: `application/x-vnd.renkubasic-app`, salvo que el programa nombre la suya en
un comentario cerca del inicio del archivo.

```basic
#mimetype "application/x-vnd.Pong.yab"
print "Hello, world!"
name$ = "RenkuBASIC"
print "This is " + name$
```
Otros programas usan la firma para enviar un mensaje a este (vea `message send`
en el [capítulo 10](10-Windows.html#message-send)). Dos aplicaciones no pueden
compartir una firma, así que un programa que debe ejecutarse junto a otro necesita
su propia firma. El intérprete no lleva recurso de firma, así que nunca avisa de
una discrepancia.

## Modo directo

Iniciado sin un nombre de archivo, RenkuBASIC lee un programa del teclado y lo
ejecuta en cuanto pulsa Retorno dos veces:

```sh
renkubasic
```
![modo directo](../manual-images/1.1.png)

Esto es para experimentos rápidos: el programa no se puede guardar, así que use un
editor para cualquier cosa que quiera conservar.

## Opciones de la línea de comandos


|Opción            |Significado                                                                       |
|---|---|
|`\-help`          |ayuda breve; `\-help-usage` y `\-help-license` imprimen el uso y la licencia       |
|`\-version`       |imprime la versión y sale                                                          |
|`\-execute COMMANDS`|ejecuta los comandos dados como una sola cadena, p. ej. `renkubasic -execute "print 2+2"`|
|`\-check`         |solo compila e informa de posibles problemas de compatibilidad                    |
|`\-docu NAME`     |imprime la documentación incorporada de un programa o biblioteca (vea `doc`)      |
|`\--fallbacks`    |imprime los programas preferidos y alternativos de los comandos de documento y sale|
|`\-librarypath DIR`|busca bibliotecas en DIR antes del directorio de bibliotecas predeterminado        |
|`\-infolevel LEVEL`|cuánta salida de diagnóstico mostrar: `debug`, `note`, `warning` (predeterminado), `error` o `fatal`|
|`\-enter`         |espera Retorno después de que el programa termine                                 |
|`\--`             |todo lo que sigue pertenece al programa, no al intérprete                         |

Las opciones se pueden abreviar. La forma corta elige la primera opción de la
propia lista del intérprete a la que se ajusta, así que `\-e` significa `\-enter`,
no `\-execute`; escriba `\-ex` o `\-execute` para esta última.

## Estructura del programa

Un programa es una secuencia de líneas. No hay números de línea obligatorios, pero
puede usarlos, y `goto` y `gosub` aceptan un número de línea o una etiqueta. Una
línea puede contener varias sentencias separadas por dos puntos:

```basic
a = 1
b = 2
print a + b
```
y

```basic
a = 1 : b = 2 : print a + b
```
son exactamente el mismo código. Se permite un dos puntos al final de una línea.
También se permite una línea que solo contenga dos puntos.

RenkuBASIC no tiene continuación de línea: mantenga cada sentencia en una línea, o
separe varias sentencias con dos puntos.

### Etiquetas

Una etiqueta es un nombre solo en su línea; `goto` y `gosub` saltan a ella:

```basic
goto skip
print "never printed"
label skip
print "jumped here"
```
**Mencionamos esto solo por completitud histórica. RenkuBASIC es capaz de
programación estructurada moderna que hace innecesarios los números de línea y la
programación con GOTO. Habríamos eliminado las etiquetas por completo si
pudiéramos averiguar cómo usar el comando restore de otra manera.**

### Comentarios

Existen cuatro formas de comentario:

- `rem` (seguido de un espacio) comenta el resto de la línea, dondequiera que
  aparezca;
- `//` hace lo mismo;
- `\#` también, pero solo como primer carácter de una línea: en cualquier otro
  lugar, `\#` es un número de archivo;
- `'` funciona como `\#` y también es solo un comentario como primer carácter de
  una línea.

`doc` (también `docu` o `documentation`) marca una línea como documentación
incorporada en lugar de un comentario (vea `doc` en el
[capítulo 8](08-System_interactions.html)).

```basic
rem This whole line is a comment
// This one too
' and this
# and this
print "comments do not run" // trailing comment
print "they are for your eyes only" rem trailing comment
```
![comentarios](../manual-images/1.5.png)

**Variables**

Un nombre de variable puede contener letras, dígitos, puntos y guiones bajos, y
distingue mayúsculas y minúsculas. `myvariable`, `MyVariable` y `MYVARIABLE` son
tres variables diferentes. Aquí, permítame demostrárselo.

```basic
myvariable = 1: MyVariable = 2 : MYVARIABLE = 3
print myvariable, MyVariable , MYVARIABLE
```
![sensibilidad a mayúsculas](../manual-images/1.4.png)

Las palabras clave como `print`, en cambio, no distinguen mayúsculas y minúsculas.
Puede usar `PRINT` o `Print` si lo prefiere. Podemos abordar esta anomalía en
versiones posteriores de RenkuBASIC.

En RenkuBASIC existen dos tipos de variables:

- variables numéricas, por ejemplo `count` o `total.price`, que contienen un número
  de coma flotante de doble precisión y empiezan en 0 hasta que se les asigna otro
  valor. No hay una variable entera separada. Los enteros son solo números sin
  nada después del punto, y los enteros grandes pierden precisión como cualquier
  double.
- variables de cadena, cuyo nombre termina en `$`, por ejemplo `name$` o `line$`,
  que contienen texto y empiezan vacías.
- en la mayor parte de este manual usaremos nombres de variable de un carácter como
  a y a$. Pero puede usar nombres mucho más largos, como verá abajo. Cuidado: si
  son demasiado largos, empezará a cometer errores de ortografía al escribirlos.

```basic
count = 3
count = count + 1
name$ = "Renku"
print name$, " ", count
```
No hay declaración para variables ordinarias: asignar a una la crea. Las matrices
son la excepción y deben dimensionarse con `dim` (vea el
[capítulo 5](05-Arrays.html)). Las cadenas y los números nunca se mezclan de forma
implícita: use `str$()` y `val()` para convertir entre ellos (vea el
[capítulo 3](03-Strings.html)).

Dicho esto, declarar explícitamente las variables cuando empieza a usarlas es una
buena práctica de programación.

## Expresiones y condiciones

No hay diferencia entre una expresión y una condición: una comparación simplemente
produce 1 para verdadero y 0 para falso. Eso significa que puede guardar una
condición en una variable y usar cualquier número en un `if`:

```basic
a = 5
ok = a > 3 and a < 10
if (ok) print "in range"
```
`and` y `or` dejan de evaluar en cuanto se conoce el resultado, así que
`if (a <> 0 and 10/a > 2)` es seguro incluso cuando `a` es cero. `not` invierte una
condición. Vea el [capítulo 4](04-Loops_and-conditions.html) para el conjunto
completo de estructuras de control.

## Literales numéricos y de cadena

Los números se escriben en decimal (`42`, `\-1.5`), en hexadecimal con `0x`
(`0xFF`) o en binario con `0b` (`0b1010`). Las cadenas se encierran entre comillas
dobles. La barra invertida introduce secuencias de escape dentro de las cadenas:

```basic
print "a tab:\there"
print "a quote: \" and a backslash: \\"
print 0xFF, 0b1010
```
La lista completa de secuencias de escape está en el
[capítulo 16](16-Miscellaneous.html#escape-sequences).

## Errores

Un error de tiempo de ejecución imprime un mensaje y detiene el programa. Puede
provocar uno usted mismo con `error` (vea el
[capítulo 8](08-System_interactions.html)); `exit` termina el programa normalmente,
opcionalmente con un código de salida:

```basic
print "before"
error "something went wrong"
print "never reached"
```
## Terminar un programa

`exit n` sale con n. Use `exit 0` para un final normal.

Un error no capturado — un error de sintaxis, un archivo ausente, un error de
tiempo de ejecución como dividir por cero — imprime el mensaje y sale con un código
distinto de cero; los errores propios del intérprete nombran la sentencia o la cosa
ausente en lugar de dar un fallo genérico.

**A dónde ir después**

El [capítulo 2](02-Numbers.html) cubre números y aritmética, el
[capítulo 3](03-Strings.html) cadenas, el [capítulo 4](04-Loops_and-conditions.html)
estructuras de control y subrutinas. Los capítulos gráficos empiezan en el
[capítulo 9](09-Alerts_and_filepanels.html).

--------------------

[Volver al índice](./index.html)
