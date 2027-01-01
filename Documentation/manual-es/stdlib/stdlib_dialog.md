# Subrutinas relacionadas con dialog

**Muestran una variedad de widgets basados en texto y obtienen información del usuario.**

Estas subrutinas necesitan la utilidad *dialog*. No forma parte de la instalación
predeterminada de RenkuOS y se debe instalar con el comando
`pkgman install dialog`
o fijar como dependencia en el `.PackageInfo.` de su aplicación.
Las subrutinas NO comprobarán si `dialog` está disponible.

Por desgracia, la versión de RenkuOS de dialog tiene un fallo que crea una línea
negra justo después de dibujar el widget, y a veces también una línea blanca
extra. La única forma de evitarlo es hacer que todo el widget sea de pantalla
completa, lo que no funciona para todos. Si puede vivir con eso, `dialog` es el
conjunto de widgets más rápido que usar (excepto los de `stdlib_native`, guiño
guiño).

Si quiere cambiar los colores de los `widgets dialog`, tendrá que escribir su propio
archivo `dialogrc`.

¡Los widgets dialog entienden el ratón!

Las subrutinas en `RenkuBASIC` distinguen mayúsculas y minúsculas, pero esta
biblioteca aceptará NAMEOFSUBROUTINE, nameofsubroutine o NameOfSubroutine. La
última forma, conocida como CamelCase, es la original y será la más rápida; las
otras dos generalmente solo apuntan a ella. Esta situación solo durará este
período introductorio: cuando lleguemos a `RenkuBASIC` 1.0, se dará prioridad a la
optimización de bibliotecas y solo sobrevivirá la forma CamelCase.

Para usar esta biblioteca, ponga los siguientes comandos al principio de su código:  
`import stdlib_core`  
`import stdlib_dialog`

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](../index.html)

---------------------------------------------------------------
## DialogClear()
Limpia la pantalla a los colores predeterminados de `dialog`.

Ya está incluido en muchas de estas rutinas, pero hacerlo dos veces no hace daño.

## DialogEditBox$()
Abre una interfaz de visualización/edición de texto a pantalla completa de
Terminal.

Devuelve una cadena con el texto editado (el usuario pulsó OK) o una cadena vacía
(el usuario pulsó cancelar).

*Uso*: `a$ = DialogEditBox$(FileToEdit$, Title$, editable)`

- `FileToEdit$` debe existir ya o dará un error.
- `Title$` puede ser una cadena vacía
- editable : 1 para sí, 0 para no

**Ejemplo**

```
#!  renkubasic
import stdlib_core: import stdlib_dialog: clear screen
a$ =  DialogEditBox$("testdialog.bas", "testing 1 2 3", 0)
```

![](imgs/dialog_editbox.png)

## DialogInfoBox()

Muestra un mensaje y sale de inmediato.

**Uso**: `DialogInfoBox(text$)`

**Devuelve**: nada

## DialogInputBox$()

Muestra una caja con un mensaje y un área de 1 línea para escribir una respuesta.

**Uso**: `a$ = DialogInputBox$(text$, ok$, cancel$)`

- `text$`: texto que se escribirá en el widget
- `ok$`: texto del botón OK (predeterminado OK)
- `cancel$`: texto del botón Cancelar (predeterminado Cancelar)

**Ejemplo**

```
import stdlib_core: import stdlib_dialog: clear screen
print DialogInputBox$("Write a line of text here.")
```

![](imgs/dialog_inputbox.png)

## DialogMsgBox()

Muestra un cuadro de mensaje.

**Uso**: `DialogMsgBox(text$, ok$)`

- `text$`: la pregunta
- `ok$`: etiqueta del botón OK (predeterminado "Yes")

**Ejemplo**

```
import stdlib_core: import stdlib_dialog: clear screen
DialogMsgBox("Help, I am being kept prisoner in a dialog factory!", "So what?")
```

![](imgs/dialog_msgbox.png)

## DialogPasswordBox$()

Muestra una caja con un mensaje y un área de 1 línea para escribir una respuesta
ofuscada.

**Uso**: `a$ = DialogPasswordBox$(text$, ok$, cancel$)`

- `text$`: texto que se escribirá en el widget
- `ok$`: texto del botón OK (predeterminado OK)
- `cancel$`: texto del botón Cancelar (predeterminado Cancelar)

**Ejemplo**

```
import stdlib_core: import stdlib_dialog: clear screen
print DialogPasswordBox$("Type your password (will not be displayed):")
```

![](imgs/dialog_passwordbox.png)

## DialogTailBox()

Muestra las últimas diez líneas de un archivo y refleja los cambios en ese archivo.

Esta rutina muestra las últimas diez líneas de un archivo de texto en una caja y,
si se añaden líneas al FINAL de ese archivo, mostrará los cambios. Es
esencialmente el equivalente de `dialog` al comando `tail -s`.

Puede ser útil si su programa mantiene un archivo de registro o genera otros tipos
de información interna de progreso.

RenkuBASIC no tiene una rutina equivalente para `dialog --tailboxbg`, pero
construir una a partir de este código no debería ser demasiado difícil.

**Uso**: `DialogTailBox(filename$)`

**Ejemplo**

```
import stdlib_core: import stdlib_dialog: clear screen
DialogTailBox("/boot/home/Desktop/readme.md")
```

![](imgs/dialog_tailbox.png)

## DialogTextBox()

Muestra una caja con el contenido de un archivo de texto.

**Uso**: `DialogTextBox(filename$)`

**Ejemplo**

```
import stdlib_core: import stdlib_dialog: clear screen
DialogTextBox("/boot/home/Nextcloud/RenkuBASIC/data/RenkuBASIC/libs/stdlib_native.yab")
```

![](imgs/dialog_textbox.png)

## DialogYesNo()

Muestra un diálogo con un texto (normalmente una pregunta) y las opciones de
responder sí o no.

**Uso**: `a = DialogYesNo(text$, yes$, no$)`

- `text$`: la pregunta
- `yes$`: etiqueta del botón Sí (predeterminado "Yes")
- `no$`: etiqueta del botón No (predeterminado "No")

La primera letra MAYÚSCULA de las variables yes$ y no$ será la tecla rápida de esos
botones, así que asegúrese de que son diferentes.

**Devuelve**: 1 para Sí, 0 para No

**Ejemplo**:

```
#!  renkubasic
import stdlib_core: import stdlib_dialog: clear screen
print DialogYesNo("Will you help me escape from captivity in the dialog factory?", "Don't think so", "Yeah, OK")

```

![](imgs/dialog_yesno.png)


---------------------------------------------------------------

[Volver al índice](../index.html)

