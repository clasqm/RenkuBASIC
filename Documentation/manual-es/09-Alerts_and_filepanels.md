# 9\. Alertas y paneles de archivos

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](./index.html)

---------------------------------------------------------------


Dos comandos ponen una ventana estándar de RenkuOS en la pantalla sin que usted
gestione ninguna ventana: `alert` y `filepanel`.

## alert

`alert text$, button$, type$` muestra un mensaje con un botón y espera hasta que
se cierre. El tipo elige el icono de la izquierda: `"none"`, `"info"`, `"idea"`,
`"warning"` o `"stop"`.

```basic
alert "All your base are belong to us.", "Ok", "warning"
```
La segunda forma muestra hasta tres botones y devuelve el número del botón que se
pulsó, contando desde la izquierda. Pase `""` para un botón que no debe aparecer;
el botón de más a la derecha siempre tiene el foco.

```basic
choice = alert "Save before quitting?", "Save", "Discard", "Cancel", "info"
print "You chose button ", choice
```
![alert](../manual-images/9.0.png)

Use `warning` y `stop` para cosas que pueden ir mal y ya fueron mal, ponga la
opción inofensiva (Cancel) en el botón de más a la derecha con el foco, y escriba
frases completas con etiquetas de botón cortas y con mayúscula inicial.

## filepanel

`filepanel mode$, title$, directory$` abre el selector de archivos estándar de
RenkuOS y devuelve la ruta elegida, o `""` si el usuario cancela. No abre, lee ni
guarda nada por sí mismo.

El modo decide qué se puede elegir:


|Modo                       |Permite                                                                  |
|---|---|
|`"load-file"`              |seleccionar un archivo                                                   |
|`"load-directory"`         |seleccionar un directorio                                                |
|`"load-file-and-directory"`|seleccionar cualquiera de los dos                                        |
|`"save-file"`              |seleccionar un archivo existente o escribir un nombre nuevo (pregunta antes de sobrescribir)|

El tercer argumento es el directorio en el que empieza el panel; un directorio no
válido vuelve a `/boot/home`. Para `"save-file"` un cuarto argumento puede dar un
nombre de archivo sugerido, y en los modos de carga se necesita un cuarto argumento
vacío para que la localización funcione.

```basic
file$ = filepanel "load-file", "Open File", "/boot/home", ""
if (file$ <> "") print "You chose ", file$
file$ = filepanel "save-file", "Save File", "/boot/home", "untitled.txt"
```
![filepanel](../manual-images/9.1.png)

Las llamadas se bloquean hasta que el usuario termina. Póngalas en el bucle de
mensajes de una ventana, donde una pulsación de botón pide el archivo:

```basic
window open 100,100 to 300,200, "Panel", "Panel"
button 10,10 to 190,30, "Open", "Open a file...", "Panel"
while (not quitting)
    if (instr(message$, "Open")) file$ = filepanel "load-file", "Open", "", ""
    if (instr(message$, "_QuitRequested")) quitting = true
wend
```

## notify

`notify text$` envía una notificación a través del servidor de notificaciones de
RenkuOS. Las notificaciones desaparecen después de diez segundos o cuando se hace
clic en ellas. Sin texto, o si la notificación no se pudo enviar, `notify` devuelve
1; si tiene éxito, devuelve 0. Tanto `notify "..."` como `x = notify "..."` son
válidos.

```basic
x = notify "The download has finished."
```
---------------------------------------------------------------

[Volver al índice](./index.html)
