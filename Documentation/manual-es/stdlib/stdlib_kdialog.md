# Subrutinas relacionadas con kdialog

**Muestran una variedad de widgets gráficos y obtienen información del usuario.**

Estas subrutinas necesitan la utilidad *kdialog*. No forma parte de la instalación
predeterminada de RenkuOS y se debe instalar con el comando
`pkgman install kdialog` o `pkgman install kdialog_kf6`, según cómo estén
configuradas sus aplicaciones KDE, o fijar como dependencia en el `.PackageInfo.`
de su aplicación.
Estas subrutinas NO comprobarán si *kdialog* está disponible.

Los diálogos de KDE aparecen en TODOS los espacios de trabajo. Si no le gusta
este comportamiento, explore otras de las bibliotecas.


Para usar esta biblioteca, ponga el siguiente comando al principio de su código:  
`import stdlib_kdialog`

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](../index.html)

---------------------------------------------------------------

## KdlgErrorBox()

El cuadro de mensaje básico de kdialog con un icono de STOP.

**Uso**: `KdlgErrorBox(Title$, Text$)`
- Title$ se imprimirá en la pestaña del widget. Puede ser una cadena vacía.
- Text$ se imprimirá en el cuerpo del widget

No devuelve nada.

**Ejemplo**: `KdlgErrorBox("Test1", "This is a test of the kdialog\nerror function in RenkuBASIC.")`

![](imgs/kdialog_errorbox.png)

## KdlgImgBox()

Muestra un archivo de imagen en un widget.

**Uso**: `KdlgImgBox (Title$, Picture$)`

- Title$ se imprimirá en la pestaña del widget. Puede ser una cadena vacía.
- Picture$ se imprimirá en el cuerpo del widget. Tendrá que dar la ruta completa.
  También se necesitan las extensiones. Probado con PNG y JPG. Tenga en cuenta
  que esta es la traducción de imágenes de KDE, no la nativa de RenkuOS. No se
  vuelva loco con formatos de imagen raros.

¡Redimensione sus imágenes antes de mostrarlas! Esta es una rutina muy tonta que
simplemente mostrará su imagen píxel por píxel.

No devuelve nada.

**Ejemplo**: KdlgImgBox ("This is a test", "/boot/home/Desktop/Documents/Images/CAM_1528.png")

![](imgs/kdialog_imgbox.png)

## KdlgMsgBox()

El cuadro de mensaje básico de kdialog con un icono de INFO.

Uso: `KdlgMsgBox(Title$, Text$)`
- Title$ se imprimirá en la pestaña del widget. Puede ser una cadena vacía.
- Text$ se imprimirá en el cuerpo del widget

No devuelve nada.

**Ejemplo**: `KdlgMsgBox("Test1", "This is a test of the kdialog\nmsgbox function in RenkuBASIC.")`

## KdlgNotify()

Crea un cuadro de mensaje transitorio en la parte SUPERIOR IZQUIERDA de la
pantalla por un período limitado o hasta que se haga clic en él.

**Uso**: `KdlgNotify (Text$, duration)`

- `Text$` - se imprimirá en el cuerpo del widget
- `duration` - segundos que el widget permanece, 0 para mantenerlo en pantalla hasta que se haga clic.

**Ejemplo 1**: `KdlgNotify("This is a test", 5)`  
**Ejemplo 2**: `KdlgNotify("This is a test", 0)`

## KdlgSorrryBox()

El cuadro de mensaje básico de kdialog con un icono de WARNING.

Uso: `KdlgSorrryBox(Title$, Text$)`
- Title$ se imprimirá en la pestaña del widget. Puede ser una cadena vacía.
- Text$ se imprimirá en el cuerpo del widget

No devuelve nada.

**Ejemplo**: `KdlgSorrryBox("Test1", "This is a test of the kdialog\nsorrry function in RenkuBASIC.")`

## KdlgTextBox()

Muestra un archivo de texto en un widget.

**Uso**: `KdlgTextBox (Title$, Textfile$)`

- **Title$** - se imprimirá en la pestaña del widget. Puede ser una cadena vacía.
- **Textfile$** - archivo que se imprimirá en el widget

**Ejemplo**: `KdlgTextBox ("Programming Inception", "stdlib_kdialog.yab"))`

![](imgs/kdialog_textbox.png)

## KdlgWarningYesNo()

Muestra un widget con una pregunta y botones Sí y No. Igual que KdlgYesNo(), pero
con un icono diferente.

**Uso:** `KdlgWarningYesNo(text$, title$, yes$, no$)`

- `text$`: la pregunta real impresa en el widget. Obligatorio
- `title$`: el texto que se imprimirá en la pestaña de título (predeterminado: Kdialog)
- `yes$`: el texto del botón Sí (predeterminado: Yes)
- `no$`: el texto del botón No (predeterminado: No)

**Devuelve:** 1 para sí, 0 para no

## KdlgYesNo()

Muestra un widget con una pregunta y botones Sí y No.

**Uso:** `KdlgYesNo(text$, title$, yes$, no$)`

- `text$`: la pregunta real impresa en el widget. Obligatorio
- `title$`: el texto que se imprimirá en la pestaña de título (predeterminado: Kdialog)
- `yes$`: el texto del botón Sí (predeterminado: Yes)
- `no$`: el texto del botón No (predeterminado: No)

**Devuelve:** 1 para sí, 0 para no

**Ejemplo**

```
import stdlib_core: import stdlib_kdialog: clear screen
if KdlgYesNo("Do you speak English?", "", "", "") then
    Print "All right!"
else
    Print "Oh well, let's try the next one on the list."
endif
```

![](imgs/kdialog_yesno.png)

¿Pero cómo respondería alguien que no habla inglés a eso? Hagámoslo un poco más
amigable para el usuario (¡y divertido!):

```
import stdlib_core: import stdlib_kdialog: clear screen
if KdlgYesNo("Do you speak English?", "Language check", "Of Course!!", "?????") then
    Print "All right!"
else
    Print "Oh well, let's try the next one on the list."
endif
```

![](imgs/kdialog_yesno1.png)


---------------------------------------------------------------

[Volver al índice](../index.html)

