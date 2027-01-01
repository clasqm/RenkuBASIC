# Subrutinas relacionadas con hdialog

**Muestran una variedad de widgets gráficos y obtienen información del usuario.**

Estas subrutinas necesitan la utilidad *hdialog*. No forma parte de la instalación
predeterminada de RenkuOS y se debe instalar con el comando
`pkgman install hdialog`
o fijar como dependencia en el `.PackageInfo.` de su aplicación.
Las subrutinas NO comprobarán si *hdialog* está disponible.

En esta biblioteca, dejamos que `hdialog` decida automáticamente el ancho y la
altura más adecuados, pero si quiere tener más control, puede adaptar estas
subrutinas.

Para usar esta biblioteca, ponga los siguientes comandos al principio de su código:  
`import stdlib_core`  
`import stdlib_hdialog`

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](../index.html)

---------------------------------------------------------------

## HD_Checkbox$()

Muestra una casilla de verificación con opciones.

**Uso**: a$ = `HD_CheckBox$(tab, Msg$, Options$, Title$)`

- *tab:* 1 para mostrar una pestaña, 0 sin pestaña (aspecto modal, pero no comportamiento modal)
- *Msg$:* el mensaje que quiere que muestre el diálogo
- *Options$:* una cadena de opciones de las que debe seleccionar UNA.
                  Deberían ser palabras sueltas (sin espacios), pero puede usar un
                  guion bajo o un espacio de no separación (Unicode U+00A0). Tenga en cuenta que
                  los espacios de no separación también se devolverán, ¡así que prepárese para quitarlos al analizarla! Pensándolo
                  mejor, quédese con opciones de una sola palabra.
- *Title$:* lo que se imprime en la pestaña, si la hay. Puede ser una cadena vacía. Se ignorará
                  en un diálogo sin pestaña.

**Devuelve**: la opción elegida como cadena. Si se selecciona más de una, se devuelven con un LF separándolas.

**Ejemplo**:
```
import stdlib_core: import stdlib_hdialog
print HD_Checkbox$(1, "How good is RenkuBASIC?\nSelect one or more options", "Great! Good Okay Meh Terrible", "RenkuBASIC opinion poll")
```

![](imgs/hdialog_checkbox.png)

Observe cómo podemos dividir Msg$ en 2 líneas insertando un LF (\n).

## HD_Color$()

Muestra un selector de color de RenkuOS.
 
**Uso**: `a$ = HD_Color$ (tab, Msg$, Title$)`

- *tab:* 1 para mostrar una pestaña, 0 sin pestaña (aspecto modal, pero no comportamiento modal)
- *Msg$:* el mensaje que quiere que muestre el diálogo
- *Title$:* lo que se imprime en la pestaña, si la hay. Puede estar vacío. Se ignorará
en un diálogo sin pestaña.

**Devuelve**: el código de color elegido como cadena RGB, en formato hexadecimal.

**Ejemplo**:
```
import stdlib_core: import stdlib_hdialog
print HD_Color$(0, "Pick a colour","")
```

![](imgs/hdialog_color.png)

## HD_Info()

Muestra un mensaje (muy parecido al `alert` de un botón de RenkuOS)

**Uso**: HD_Info(tab, Msg$, Title$)
- *tab:* 1 para mostrar una pestaña, 0 sin pestaña (aspecto modal, pero no comportamiento modal)
- *Msg$:* el mensaje que quiere que muestre el diálogo
- *Title$:* lo que se imprime en la pestaña, si la hay. Puede estar vacío. Se ignorará en un diálogo sin pestaña.

**Devuelve**: nada

**Ejemplo**:
```
import stdlib_core: import stdlib_hdialog
HD_Info(1, "This is a hdialog Info widget\nNote how we can split the\ntext with a linefeed","Info!")
```

![](imgs/hdialog_info.png)

## HD_Input$()

Muestra un widget de entrada de texto de una línea.

**Uso**: a$ = HD_Input(tab, Msg$, Title$)

- *tab:* 1 para mostrar una pestaña, 0 sin pestaña (aspecto modal, pero no comportamiento modal)
- *Msg$:* el mensaje que quiere que muestre el diálogo
- *Title$:* lo que se imprime en la pestaña, si la hay. Puede estar vacío. Se ignorará en un diálogo sin pestaña.

**Devuelve**: el texto introducido como cadena.

**Ejemplo**:
```
import stdlib_core: import stdlib_hdialog
print HD_Input$(1, "Send us your honest opinion of RenkuBASIC","RenkuBASIC customer feedback")
```

![](imgs/hdialog_input.png)

## HD_Radiobox$()

Muestra un grupo de botones de opción. Muy parecido a HD_Checkbox, pero permite
seleccionar solo UNA opción.

**Uso**: a$ = `HD_RadioBox$(tab, Msg$, Options$, Title$)`

- *tab:* 1 para mostrar una pestaña, 0 sin pestaña (aspecto modal, pero no comportamiento modal)
- *Msg$:* el mensaje que quiere que muestre el diálogo
- *Options$:* una cadena de opciones de las que debe seleccionar UNA.
                  Deberían ser palabras sueltas (sin espacios), pero puede usar un
                  guion bajo o un espacio de no separación (Unicode U+00A0). Tenga en cuenta que
                  los espacios de no separación también se devolverán, ¡así que prepárese para quitarlos al analizarla! Pensándolo
                  mejor, quédese con opciones de una sola palabra.
- *Title$:* lo que se imprime en la pestaña, si la hay. Puede estar vacío. Se ignorará
                  en un diálogo sin pestaña.

**Devuelve**: la opción elegida como cadena.

**Ejemplo**:
```
import stdlib_core: import stdlib_hdialog
print HD_Radiobox$(1, "How good is RenkuBASIC? Select one option", "Great! Good Okay Meh Terrible", "RenkuBASIC opinion poll")
```

![](imgs/hdialog_radiobox.png)

## HD_YesNo()

Muestra un cuadro de consulta con las opciones sí o no.

**Uso**: a = HD_YesNo(tab, Msg$, Title$)
- *tab:* 1 para mostrar una pestaña, 0 sin pestaña (aspecto modal, pero no comportamiento modal)
- *Msg$:* el mensaje que quiere que muestre el diálogo
- *Title$:* lo que se imprime en la pestaña, si la hay. Puede ser una cadena vacía. Se ignorará en un diálogo sin pestaña.

**Devuelve**: 1 para Sí, 0 para No

**Ejemplo**:
```
import stdlib_core: import stdlib_hdialog
print HD_YesNo(1, "Do you really, really like  RenkuBASIC?","RenkuBASIC customer feedback")
```

![](imgs/hdialog_yesno.png)


---------------------------------------------------------------

[Volver al índice](../index.html)

