# Subrutinas externas

**Usan programas externos dentro del código de RenkuBASIC.**

Estas subrutinas utilizan utilidades que no vienen con una instalación
predeterminada de RenkuOS, y que no se pueden instalar desde el repositorio de
RenkuOSPorts, sino que se deben descargar y posiblemente compilar desde un sitio
web externo, **o** que vienen con RenkuBASIC. Las instrucciones siguen para cada
rutina.

Tendrá que asegurarse de que su usuario tiene las utilidades subyacentes.

Para usar esta biblioteca, ponga el siguiente comando al principio de su código:

`import stdlib_foreign`

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](../index.html)

---------------------------------------------------------------
## Banner()

Muestra texto grande.

Esta es una alternativa más simple a `figlet` y `toilet` y usa la utilidad
incluida `stdlib_banner`. Puede encontrar el código fuente original
[aquí](https://github.com/UffeJakobsen/sysvbanner). La licencia original sigue
aplicándose.

Si distribuye su programa, tendrá que distribuir este ejecutable con él.

**Uso**: Banner (text$)

## ButtonBox()

Crea una ventana con una columna de botones.

Crea y muestra dinámicamente una serie de botones en una ventana GTK3, cada uno de
los cuales ejecuta un comando cuando se pulsa.

**Uso**: `ButtonBox(label$, buttons$)` 

+ `label$`: el texto de la pestaña amarilla. Se permiten espacios.
+ `buttons$`: una cadena que contiene títulos de botón y comandos alternados, separados por espacios.

**Ejemplo**

```
import stdlib_foreign
ButtonBox("This is a test", "Editor StyledEdit Browser WebPositive Updater SoftwareUpdater")
```

![](imgs/foreign_buttonbox.png)

`ButtonBox()` usa la utilidad `sgt`. Puede descargarla
[aquí](https://sourceforge.net/projects/misc-RenkuOS-utilities-and-ports/files/sgt/)
y el código fuente está
[aquí](https://github.com/ngpaladi/simple-gtk-tools). La licencia original sigue
aplicándose.

`ButtonBox()` *imprimirá* algunos mensajes de error en su Terminal. No es culpa del
programa sino de la implementación de GTK de RenkuOS. ¡Redibuje su pantalla después
de llamar a esta utilidad!

## Rain()

Un salvapantallas de terminal.

**Uso**: `Rain()`

Pulse q para salir del salvapantallas.
 
Rain usa la utilidad incluida `stdlib_rain`. Puede encontrar el código fuente
original [aquí](https://github.com/nkleemann/ascii-rain).
Si distribuye su programa, tendrá que distribuir este ejecutable con él.

## Suck()

Suck limpia la pantalla de la Terminal de forma divertida "aspirando" todo hacia el
centro de la pantalla. Una alternativa al comando CLS.

Suck usa la utilidad incluida `stdlib_suck`. Puede encontrar el código fuente
original [aquí](http://mama.indstate.edu/users/ice/progs.html).
Si distribuye su programa, tendrá que distribuir este ejecutable con él.

**Uso**: `Suck()`


---------------------------------------------------------------

[Volver al índice](../index.html)

