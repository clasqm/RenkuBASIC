# Subrutinas relacionadas con shanty

**Muestran una variedad de widgets gráficos y obtienen información del usuario.**

Estas subrutinas necesitan la utilidad *shanty*. No forma parte de la instalación
predeterminada de RenkuOS y se debe instalar con el comando
`pkgman install shanty`
o fijar como dependencia en el `.PackageInfo.` de su aplicación.
Estas rutinas NO comprobarán si *shanty* está disponible.

Para usar esta biblioteca, ponga los siguientes comandos al principio de su código:

`import stdlib_shanty`

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](../index.html)

---------------------------------------------------------------

## ShantyCalendar$()
Elige una fecha de un widget de calendario.

**Uso**: `a$ = ShantyCalendar$(Title$,Text$, year$, month$, day$)`

- `Title$`: texto que aparecerá en la barra de título
- `Text$`: texto que aparecerá en el widget
- `year$`: año predeterminado, p. ej. "1960"
- `month$`: mes predeterminado, p. ej. "2" o "02"
- `day$`: día predeterminado, p. ej. "11"

Todos estos se pueden dar como cadenas vacías, en cuyo caso se usan los valores
predeterminados incorporados. La fecha inicial es hoy por defecto.

Devuelve la fecha elegida en formato estadounidense MM/DD/YY.  
`--date-format` parece estar roto.

**Ejemplo**

```
#!  renkubasic
import stdlib_shanty: clear screen
print ShantyCalendar$ ("Date selector", "Pick a date", "1960", "2", "11")
```

![](imgs/shanty_date.png)

## ShantyColor$()

Muestra un selector de color.

**Uso**: `a$ = ShantyColor$(Title$)`

- `Title$`: texto que aparecerá en la barra de título (puede ser una cadena vacía)

Devuelve una cadena hexadecimal con el código de color elegido.

**Ejemplo**: `Print ShantyColor$("Pick a colour")`

## ShantyError()

Crea un cuadro de diálogo con un icono de "Error" y un solo botón.

**Uso**: `ShantyError (Text$)`

- Text$: texto que aparecerá en el diálogo

**Ejemplo**: `ShantyError ("This is an example of a Shanty error box\nNote how we can break it up with a LF")`

![](imgs/shanty_error.png)

## ShantyInfo()

Crea un cuadro de diálogo con un icono de "info" y un solo botón.

**Uso**: `ShantyInfo (Text$)`

- Text$: texto que aparecerá en el diálogo

**Ejemplo**: `ShantyInfo ("This is an example of a Shanty info box\nNote how we can break it up with a LF")`

![](imgs/shanty_info.png)

## ShantyNotify()

Muestra una notificación en la esquina inferior izquierda.

**NO USE ESTO HASTA QUE SHANTY ESTÉ ARREGLADO**

Por cierto, funciona sin problemas en Boxer.

**Uso**: `ShantyNotify(Title$, Text$)`

DOCU - `Title$`: texto que aparecerá en la barra de título
DOCU - `Text$`: texto que aparecerá en el widget

## ShantyOpenFile$()

Abre el panel de archivos de Shanty en modo de abrir archivo. Solo se puede
seleccionar un elemento.

**Uso**: `a$ = ShantyOpenFile$(Title$)`

- `Title$` - el texto que se imprimirá en la pestaña de título.

**Devuelve**: el nombre del archivo seleccionado como cadena

**Ejemplo**:

```
#!  renkubasic
import stdlib_shanty:clear screen
FTitle$ = "Pick a file"
print ShantyOpenFile$(FTitle$)
```

![](imgs/shanty_openfile.png)

## ShantyOpenFolder$()

Abre el panel de archivos de Shanty en modo de abrir directorio. Solo se puede
seleccionar un elemento.

**Uso**: `a$ = ShantyOpenFolder$(Title$)`

- `Title$` - el texto que se imprimirá en la pestaña de título.

**Devuelve**: el nombre del directorio seleccionado como cadena

**Ejemplo**:

```
#!  renkubasic
import stdlib_shanty:clear screen
DTitle$ = "Pick a folder"
print ShantyOpenFolder$(DTitle$)
```

![](imgs/shanty_openfolder.png)

## ShantyQuestion()

Muestra un diálogo de mensaje con dos botones.

**Uso**: `a= ShantyQuestion(text$, yes$, no$)`

- `text$`: el texto que se mostrará
- `yes$`: el texto del botón Sí/OK (predeterminado: Yes)
- `no$`: el texto del botón No/Cancelar (predeterminado: No)

**Devuelve**: 1 para Sí, 0 para No

**Ejemplo:** 

```
import stdlib_shanty: clear screen
print ShantyQuestion("Is this a question?", "Yes", "No")
```
![](imgs/shanty_question.png)

## ShantySaveFile$()

Abre el panel de archivos de Shanty en modo de guardar archivo. Solo se puede
seleccionar un elemento.

**Uso**: `a$ = ShantySaveFile$(Title$, DefName$)`

- `Title$` - el texto que se imprimirá en la pestaña de título.
- `DefName$` - nombre de archivo predeterminado que se rellenará.

**Devuelve**: el nombre del archivo seleccionado como cadena

**Ejemplo**:

```
#!  renkubasic
import stdlib_shanty:clear screen
print ShantySaveFile$("Save a file", "test.txt")
```

![](imgs/shanty_savefile.png)

## ShantySaveFolder$()

Abre el panel de archivos de Shanty en modo de guardar directorio. Solo se puede
seleccionar un elemento.

**Uso**: `a$ = ShantySaveFolder$(Title$, DefName$)`

- `Title$` - el texto que se imprimirá en la pestaña de título.
- `DefName$` - nombre de archivo predeterminado que se rellenará.

**Devuelve**: el nombre del directorio seleccionado como cadena

**Ejemplo**:

```
#!  renkubasic
import stdlib_shanty:clear screen
DTitle$ = "Create a folder"
print ShantySaveFolder$(DTitle$, "testing")
```

![](imgs/shanty_savefolder.png)

## ShantyScale10()

Muestra un widget con una escala deslizante de 0 a 10.

**Uso**: a= ShantyScale10(text$)

- `text$`: el texto que se imprimirá en el widget (predeterminado: Adjust the scale value)

**Devuelve**: el valor elegido como variable numérica

Nota: Pulsar Cancelar devolverá 0

## ShantyScale100()

Muestra un widget con una escala deslizante de 0 a 100.

**Uso**: a= ShantyScale100(text$)

**Devuelve**: el valor elegido como variable numérica

- `text$`: el texto que se imprimirá en el widget (predeterminado: Adjust the scale value)

Nota: Pulsar Cancelar devolverá 0

## ShantyTextInfo()

Muestra un archivo de texto. No editable, pensado para mostrar archivos de ayuda y
similares.

**Uso**: `ShantyTextInfo(FileName$, Title$)`

- `FileName$`: el archivo a mostrar
- `Title$`: el texto de la barra de título

**Ejemplo**

```
#!  renkubasic
import stdlib_shanty
ShantyTextInfo ("stdlib_shanty.yab", "An Example")
```

![](imgs/shanty_textinfo.png)

## ShantyTextInfo$()

Muestra un archivo de texto. Como ShantyTextInfo(), pero editable.

**Devuelve**: el texto editado como cadena.

**Uso**: `a$ = ShantyTextInfo(FileName$, Title$)`

- `FileName$`: el archivo a editar
- `Title$`: el texto de la barra de título

## ShantyTextInput$()

Muestra un widget que permite al usuario dar una línea de texto.

**Uso**: `a$ = ShantyTextInput$(Title$, Text$, DefaultText$, hide)`

- `Title$`: texto que aparecerá en la barra de título
- `Text$`: texto que aparecerá en el widget
- `DefaultText$`: texto que aparecerá inicialmente en el campo de entrada
- `Hide`: 1 para ocultar el texto introducido, si no 0

Todos estos se pueden dar como cadenas vacías, en cuyo caso se usan los valores
predeterminados incorporados.

**Ejemplo 1**:

```
#!  renkubasic
import stdlib_shanty: clear screen
print ShantyTextInput$("Text Input Widget", "This is a test of the shanty text input box", "some text")
```

![](imgs/shanty_textinput1.png)

**Ejemplo 2**:

```
#!  renkubasic
import stdlib_shanty: clear screen
print ShantyTextInput$("Text Input Widget", "Enter a password", "", 1)
```

![](imgs/shanty_textinput2.png)

## ShantyWarning()

Crea un cuadro de diálogo con un icono de "Warning" y un solo botón.

**Uso**: `ShantyWarning (Text$)`

- Text$: texto que aparecerá en el diálogo

**Ejemplo**: `ShantyWarning ("This is an example of a Shanty warning box\nNote how we can break it up with a LF")`

![](imgs/shanty_warning.png)


---------------------------------------------------------------

[Volver al índice](../index.html)

