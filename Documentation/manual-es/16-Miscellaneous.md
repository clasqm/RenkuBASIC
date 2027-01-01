# 16\. Varios

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](./index.html)

---------------------------------------------------------------

## Secuencias de escape

Dentro de un literal de cadena, una barra invertida introduce un carácter especial.
Estas secuencias se reemplazan cuando se lee el programa, así que `len("\n")` es 1.


|Secuencia|Carácter                              |
|---|---|
|`\n`   |salto de línea                         |
|`\t`   |tabulador                              |
|`\v`   |tabulador vertical                     |
|`\b`   |retroceso                              |
|`\r`   |retorno de carro                       |
|`\f`   |salto de página                        |
|`\a`   |campana                                |
|`\\`   |barra invertida                        |
|`\'`   |comilla simple                         |
|`\"`   |comilla doble                          |
|`\xHEX`|el carácter con código hexadecimal HEX |

```basic
print "two\nlines"
print "a\ttab"
print "\x41 is A"
```
Como `\` es un carácter de escape, una barra invertida en una ruta debe duplicarse.
Las rutas de RenkuOS usan `/`, así que esto importa sobre todo para texto que no es
una ruta.

La entrada leída con `input` o `line input` no se ve afectada por las secuencias de
escape: solo los literales de cadena.

![escapes](../manual-images/16.0.png)

## Separadores y comentarios

`:` separa sentencias en una línea:

```basic
a = 1 : b = 2 : print a + b
```
Existen cuatro estilos de comentario: `rem` y `//` en cualquier parte de una línea,
y `\#` y `'` solo como primer carácter exacto de una línea. Un `\#` en otro lugar
es un número de archivo o un error de sintaxis, y un `'` en otro lugar hace que la
línea sea un error de sintaxis.

```basic
# a whole-line comment
' and a second one
rem another one
print "code" // and a trailing comment
```
`doc` (también escrito `docu` o `documentation`) es un comentario que el compilador
recoge por separado, para que la documentación pueda vivir dentro del programa; vea
[el capítulo 8](08-System_interactions.html#embedded-documentation).

## Generar código mientras se ejecuta el programa

RenkuBASIC puede compilar y ejecutar código que no estaba en el archivo, lo que es
útil cuando el código viene del usuario.

### compile

`compile(code$)` compila un trozo de código y lo hace parte del programa en
ejecución. Las subrutinas compiladas permanecen el resto de la vida del programa;
no hay forma de quitarlas.

```basic
compile("sub double(n):return n*2:end sub")
print double(21)
```
### execute y execute$

`execute(name$, args...)` llama a una subrutina numérica cuyo nombre está en una
cadena; `execute$()` hace lo mismo para una subrutina de cadena. Esta es la única
forma de llamar a una subrutina cuyo nombre no se conoce cuando se escribió el
programa, por ejemplo una recién creada con `compile()`.

```basic
compile("sub addit(a,b):return a+b:end sub")
print execute("addit", 2, 3)
print execute$("greet$", "Renku")
sub greet$(name$)
    return "Hello, " + name$ + "!"
end sub
```
Casi siempre debería escribir directamente el nombre de la subrutina; use
`execute` cuando el nombre son datos.

## nano

`nano file$` abre `file$` en el editor de texto nano en la ventana de Terminal
actual. Sin argumento, `nano` inicia el editor sin archivo cargado. Si el programa
no tiene ventana de Terminal (un programa GUI), se abre una nueva ventana de
Terminal. `nano` devuelve 0 si tiene éxito y 1 si falla; `x = nano` es válido.

```basic
x = nano "notes.txt"
if (x <> 0) print "nano did not start"
```

## expander

`expander file$` abre `file$` en Expander, la herramienta de archivos de RenkuOS
(`/boot/system/apps/Expander`). Sin argumento abre Expander sin archivo cargado.
`expander` devuelve 0 si tiene éxito y 1 si falla; `x = expander` es válido.

```basic
x = expander "archive.zip"
```

## screenblanker

`screenblanker` activa de inmediato el salvapantallas actual de RenkuOS. Funciona
en toda la pantalla, no solo en una Terminal, y el salvapantallas puede tardar un
momento en devolver el control. `screenblanker` devuelve 0 si tiene éxito y 1 si
falla; `x = screenblanker` es válido.

```basic
x = screenblanker
if (x <> 0) print "could not start the screen saver"
```

## screenshot destination$

`screenshot destination$` toma una captura de pantalla completa y la guarda como
archivo PNG. La palabra clave devuelve 0 si tiene éxito y 1 si falla; tanto
`screenshot destination$` como `x = screenshot destination$` son válidos.

- Si `destination$` es `"clipboard"`, la captura va al portapapeles del sistema en
  formato PNG.
- Si `destination$` es una ruta de archivo, la captura se guarda en ese archivo. El
  formato siempre es PNG: otra extensión se quita y se añade `.png` cuando hace
  falta.
- Si `destination$` está vacío, se abre un panel de archivos. Empieza en el
  directorio del escritorio y sugiere el nombre `screenshot.png`.

```basic
x = screenshot tempdir$ + "/desktop.png"
if (x <> 0) print "screenshot failed"
screenshot "clipboard"
```

El comando `screenshot x1, y1 to x2, y2, bitmap$` del
[capítulo 15](15-Media_handling.html#screenshot) copia parte del escritorio a una
variable de mapa de bits en su lugar.

## stylededit

`stylededit file$` abre `file$` en StyledEdit
(`/boot/system/apps/StyledEdit`). Sin argumento, `stylededit` abre StyledEdit sin
archivo cargado. No se comprueba el tipo de `file$`. StyledEdit se inicia como
programa externo, y el control y el foco vuelven al programa de RenkuBASIC.
`stylededit` devuelve 0 si tiene éxito y 1 si falla; `x = stylededit` es válido.

```basic
x = stylededit "notes.txt"
```

## lpe

`lpe file$` abre `file$` en el editor de texto Pe
(`/boot/system/apps/Pe/Pe`). Sin argumento, `lpe` abre Pe sin archivo cargado. No se
comprueba el tipo de `file$`. Pe se inicia como programa externo, y el control y el
foco vuelven al programa de RenkuBASIC. `lpe` devuelve 0 si tiene éxito y 1 si
falla; `x = lpe` es válido.

```basic
x = lpe "notes.txt"
```

## pdf

`pdf file$` abre `file$` en el visor de PDF predeterminado del sistema. Sin
argumento, `pdf` abre el visor sin archivo cargado. No se comprueba el tipo de
`file$`. El visor se inicia como programa externo, y el control y el foco vuelven
al programa de RenkuBASIC. `pdf` devuelve 0 si tiene éxito y 1 si falla. También
devuelve 1 si no hay una aplicación predeterminada definida para archivos PDF;
`x = pdf` es válido.

```basic
x = pdf "manual.pdf"
```

## html

`html file$` abre `file$` en el visor predeterminado de `text/html` del sistema.
Es la aplicación configurada para abrir archivos HTML, no la aplicación configurada
para abrir URL. Sin argumento, `html` abre el visor sin archivo cargado. No se
comprueba el tipo de `file$`. El visor se inicia como programa externo, y el control
y el foco vuelven al programa de RenkuBASIC. `html` devuelve 0 si tiene éxito y 1
si falla. También devuelve 1 si no hay una aplicación predeterminada definida para
archivos HTML; `x = html` es válido.

```basic
x = html "page.html"
```

Los comandos de documentos de abajo buscan un programa en una lista fija. Usan el
programa preferido si existe. Si no existe, prueban fallback1, luego fallback2, y
así sucesivamente. Ejecute `renkubasic --fallbacks` para imprimir la lista de todos
los comandos de documentos y sus programas preferidos y alternativos.

## docx

`docx file$` abre `file$` en el primer programa de su lista que exista:

1. preferido: `/boot/system/apps/LibreOffice/LibreOffice Writer`
2. fallback1: `/boot/system/apps/Calligra/Words`
3. fallback2: `/boot/system/apps/PureWriter/PureWriter`
4. fallback3: `/boot/system/apps/Ixel`

Sin argumento, `docx` abre el programa sin archivo cargado. No se comprueba el tipo
de `file$`. El programa se inicia como programa externo, y el control y el foco
vuelven al programa de RenkuBASIC. `docx` devuelve 0 si tiene éxito y 1 si falla.
También devuelve 1 si no existe ningún programa de la lista; `x = docx` es válido.

```basic
x = docx "report.docx"
```

## xlsx

`xlsx file$` abre `file$` en el primer programa de su lista que exista:

1. preferido: `/boot/system/apps/LibreOffice/LibreOffice Calc`
2. fallback1: `/boot/system/apps/Calligra/Sheets`
3. fallback2: `/boot/system/apps/Atomo123/Atomo123`

Sin argumento, `xlsx` abre el programa sin archivo cargado. No se comprueba el tipo
de `file$`. El programa se inicia como programa externo, y el control y el foco
vuelven al programa de RenkuBASIC. `xlsx` devuelve 0 si tiene éxito y 1 si falla.
También devuelve 1 si no existe ningún programa de la lista; `x = xlsx` es válido.

```basic
x = xlsx "sheet.xlsx"
```

## pptx

`pptx file$` abre `file$` en el primer programa de su lista que exista:

1. preferido: `/boot/system/apps/LibreOffice/LibreOffice Impress`
2. fallback1: `/boot/system/apps/Calligra/Stage`

Sin argumento, `pptx` abre el programa sin archivo cargado. No se comprueba el tipo
de `file$`. El programa se inicia como programa externo, y el control y el foco
vuelven al programa de RenkuBASIC. `pptx` devuelve 0 si tiene éxito y 1 si falla.
También devuelve 1 si no existe ningún programa de la lista; `x = pptx` es válido.

```basic
x = pptx "slides.pptx"
```

## odt

`odt file$` abre `file$` en el primer programa de su lista que exista:

1. preferido: `/boot/system/apps/LibreOffice/LibreOffice Writer`
2. fallback1: `/boot/system/apps/Calligra/Words`
3. fallback2: `/boot/system/apps/PureWriter/PureWriter`
4. fallback3: `/boot/system/apps/Zwriter`

Sin argumento, `odt` abre el programa sin archivo cargado. No se comprueba el tipo
de `file$`. El programa se inicia como programa externo, y el control y el foco
vuelven al programa de RenkuBASIC. `odt` devuelve 0 si tiene éxito y 1 si falla.
También devuelve 1 si no existe ningún programa de la lista; `x = odt` es válido.

```basic
x = odt "document.odt"
```

## ods

`ods file$` abre `file$` en el primer programa de su lista que exista:

1. preferido: `/boot/system/apps/LibreOffice/LibreOffice Calc`
2. fallback1: `/boot/system/apps/Calligra/Sheets`
3. fallback2: `/boot/system/apps/Atomo123/Atomo123`

Sin argumento, `ods` abre el programa sin archivo cargado. No se comprueba el tipo
de `file$`. El programa se inicia como programa externo, y el control y el foco
vuelven al programa de RenkuBASIC. `ods` devuelve 0 si tiene éxito y 1 si falla.
También devuelve 1 si no existe ningún programa de la lista; `x = ods` es válido.

```basic
x = ods "sheet.ods"
```

## odp

`odp file$` abre `file$` en el primer programa de su lista que exista:

1. preferido: `/boot/system/apps/LibreOffice/LibreOffice Impress`
2. fallback1: `/boot/system/apps/Calligra/Stage`

Sin argumento, `odp` abre el programa sin archivo cargado. No se comprueba el tipo
de `file$`. El programa se inicia como programa externo, y el control y el foco
vuelven al programa de RenkuBASIC. `odp` devuelve 0 si tiene éxito y 1 si falla.
También devuelve 1 si no existe ningún programa de la lista; `x = odp` es válido.

```basic
x = odp "slides.odp"
```

## odg

`odg file$` abre `file$` en el primer programa de su lista que exista:

1. preferido: `/boot/system/apps/LibreOffice/LibreOffice Draw`
2. fallback1: `/boot/system/apps/Calligra/Karbon`

Sin argumento, `odg` abre el programa sin archivo cargado. No se comprueba el tipo
de `file$`. El programa se inicia como programa externo, y el control y el foco
vuelven al programa de RenkuBASIC. `odg` devuelve 0 si tiene éxito y 1 si falla.
También devuelve 1 si no existe ningún programa de la lista; `x = odg` es válido.

```basic
x = odg "drawing.odg"
```

## xcf

`xcf file$` abre `file$` en GIMP. Sin argumento, `xcf` abre GIMP sin archivo
cargado. No se comprueba el tipo de `file$`. GIMP se inicia como programa externo, y
el control y el foco vuelven al programa de RenkuBASIC. `xcf` devuelve 0 si tiene
éxito y 1 si falla. También devuelve 1 si `gimp` no se puede iniciar; `x = xcf` es
válido.

```basic
x = xcf "image.xcf"
```

## psd

`psd file$` abre `file$` en GIMP. Sin argumento, `psd` abre GIMP sin archivo
cargado. No se comprueba el tipo de `file$`. GIMP se inicia como programa externo, y
el control y el foco vuelven al programa de RenkuBASIC. `psd` devuelve 0 si tiene
éxito y 1 si falla. También devuelve 1 si `gimp` no se puede iniciar; `x = psd` es
válido.

```basic
x = psd "image.psd"
```

## Palabras reservadas

Cada nombre de comando y función es una palabra clave y no se puede usar como
nombre de variable. La lista completa está en el
[Apéndice A](Appendix-A.html); los nombres en los que es más fácil tropezar son
`to`, `at`, `color`, `count`, `text`, `line`, `set`, `get`, `send`, `save`, `new`,
`add`, `remove`, `sort`, `select`, `expand`, `collapse` y `scale`, que parecen
palabras corrientes hasta que el compilador las rechaza como variables.

Los nombres de función que terminan en `$` son distintos de los numéricos: `get` y
`get$` son dos funciones diferentes, y una variable puede llamarse `getter$` porque
esa no es una palabra clave.

También se reservan algunos identificadores que parecen variables: `argument`,
`debug`, `fatal`, `infolevel`, `library`, `main`, `note`, `os`, `screen`,
`screenheight`, `screenwidth`, `version`, `warning`, además de los nombres de tecla
devueltos por `inkey$` y `keyboard message$()` como `up`, `down`, `left`, `right`,
`home`, `end`, `ins`, `del`, `esc`, `enter`, `backspace`, `tab`, `scrnup`,
`scrndown` y `f1` a `f24`.

## Cosas sueltas

- `to` es tanto el límite superior en los bucles `for` como el separador entre dos
  puntos en los comandos de dibujo: `draw line 10,10 to 100,100, "Main"`.
- `;` al final de `print` suprime el salto de línea; `,` pasa al siguiente tabulador.
- `--` como único argumento de un elemento de menú o menú emergente es una línea
  separadora.
- Un programa puede empezar con una línea shebang,
  `#!/boot/system/bin/renkubasic`, para ejecutarse directamente desde una Terminal;
  el `\#` debe ser el primer carácter.

---------------------------------------------------------------

[Volver al índice](./index.html)
