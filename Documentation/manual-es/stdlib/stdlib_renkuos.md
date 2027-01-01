# Subrutinas relacionadas con RenkuOS

**Utilizan utilidades que vienen con una instalación predeterminada de RenkuOS.**

Tenga en cuenta que esto varía entre versiones de RenkuOS y las rutinas pueden
moverse entre `stdlib_renkuos` y `stdlib_repo` para seguir este movimiento. Además,
hay cierta superposición entre esta biblioteca y `stdlib_core`. Estas rutinas están
más relacionadas con la GUI y son específicas de RenkuOS, mientras que
`stdlib_core` está más relacionada con el sistema. Aun así, la situación es
flexible y las rutinas pueden moverse entre estas bibliotecas en las primeras
etapas del desarrollo de RenkuBASIC.

Para usar esta biblioteca, ponga los siguientes comandos al principio de su código:  
`import stdlib_core`  
`import stdlib_renkuos`

------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](../index.html)

---------------------------------------------------------------
DOCU ## Atributos

### AddAttr()

Añade un atributo extendido a un archivo.

Solo funciona para atributos de cadena: si quiere añadir otro tipo de atributo,
tendrá que adaptar su propia subrutina a partir de esta.

**Uso**: `AddAttr (attr$,value$, file$)`

### ListAttr$()

Obtiene todos los atributos de un archivo en una sola cadena separada por LF.

**Uso**: `ListAttr$(File$)`

### RmAttr()

Quita un atributo extendido de un archivo.

Solo funciona para atributos de cadena: si quiere quitar otro tipo de atributo,
tendrá que adaptar su propia subrutina a partir de esta.

**Uso**: `RmAttr (attr$, file$)`

## BePDF

### OpenBePDF(), OPENBEPDF(), openbepdf()

ESTA FUNCIÓN ESTÁ OBSOLETA
Use el comando incorporado PDF en su lugar

### OpenBePDFWithFile(a$)

ESTA FUNCIÓN ESTÁ OBSOLETA
Use el comando incorporado PDF en su lugar

## Depot

Acceso al sistema de paquetes de RenkuOS, tanto la aplicación gráfica como la
utilidad de línea de comandos.

### InstallPackage()

Instala un paquete específico con todas sus dependencias.

**Uso**: `InstallPackage(pkgname$)`

### OpenRenkuOSDepot()

Abre la aplicación gráfica RenkuOSDepot.

**Uso**: `OpenRenkuOSDepot()`


### OpenSoftwareUpdater()

Abre la aplicación gráfica SoftwareUpdater.

**Uso**: `OpenSoftwareUpdater()`

### UpdatePackages()

Actualiza todo el sistema sin gráficos.

**Uso**: UpdatePackages()

## Desklink

### DesklinkAdd()

Añade temporalmente un enlace a un programa o archivo a la bandeja del Deskbar.

El enlace permanecerá en la bandeja del Deskbar hasta que reinicie la computadora
o lo quite con `DesklinkRemove()`.

**Uso**: `DesklinkAdd(filename$")`

- `filename$`: la ruta completa al archivo o programa que quiere colocar en el Deskbar

**Ejemplo**: `DesklinkAdd ("/boot/home/Nextcloud/RenkuBASIC/documentation/packages/RenkuBASIC/TODO")`

### DesklinkRemove()

Quita un elemento de la bandeja del Deskbar.

**Uso**: DesklinkRemove(text$)

Esto quitará el elemento de la bandeja del Deskbar cuyo nombre de elemento corresponde
a `text$`. No dé aquí la ruta completa.

Si usa el ejemplo dado arriba,  
`DesklinkAdd ("/boot/home/Nextcloud/RenkuBASIC/documentation/packages/RenkuBASIC/TODO")`  
entonces puede quitar esa entrada con  
`DesklinkRemove("TODO")`

Ejecute `desklink --list` en Terminal para ver la lista actual de entradas.

## Expander

## OpenExpander()

ESTA FUNCIÓN ESTÁ OBSOLETA
Use el comando incorporado EXPANDER en su lugar

## OpenExpanderWithFile(a$)

ESTA FUNCIÓN ESTÁ OBSOLETA
Use el comando incorporado EXPANDER en su lugar

## Icon-O-Matic

### OpenIconOMatic()

Abre el programa de dibujo vectorial Icon-O-matic.

### OpenIconOMaticWithFile(a$)

Abre el programa de dibujo vectorial Icon-O-matic con un archivo cargado.

## Nano

## OpenNano()

ESTA FUNCIÓN ESTÁ OBSOLETA
Use el comando incorporado NANO en su lugar

## OpenNanoNewTerm()

ESTA FUNCIÓN ESTÁ OBSOLETA
Use el comando incorporado NANO en su lugar

## OpenNanoWithFile(a$)

ESTA FUNCIÓN ESTÁ OBSOLETA
Use el comando incorporado NANO en su lugar

## OpenNanoNewTermWithFile(a$)

ESTA FUNCIÓN ESTÁ OBSOLETA
Use el comando incorporado NANO en su lugar

## Notify()

ESTA FUNCIÓN ESTÁ OBSOLETA
Use el comando incorporado NOTIFY en su lugar

## Pe

### OpenPe()

ESTA FUNCIÓN ESTÁ OBSOLETA
Use el comando incorporado LPE en su lugar

### OpenPeWithFile(a$)

ESTA FUNCIÓN ESTÁ OBSOLETA
Use el comando incorporado LPE en su lugar

## PlayAudio

### PlayAudio()

Reproduce cualquier archivo de audio que MediaPlayer pueda manejar.

Congela su programa hasta que termina.

**Uso**: PlayAudio (File$)

### PlayAudioAnd()

Reproduce cualquier archivo de audio que MediaPlayer pueda manejar, pero en un
proceso separado para que el resto de su programa continúe.

Es más adecuado para los pequeños pitidos y campanillas de un programa.

**Uso**: PlayAudioAnd (File$)

## ScreenBlanker()

ESTA FUNCIÓN ESTÁ OBSOLETA
Use el comando incorporado SCREENBLANKER en su lugar

## Screenshot

Rutinas para trabajar con capturas de pantalla.

## ScreenshotToClipboard()

ESTA FUNCIÓN ESTÁ OBSOLETA
Use el comando incorporado SCREENSHOT en su lugar

## ScreenshotToDisk()

ESTA FUNCIÓN ESTÁ OBSOLETA
Use el comando incorporado SCREENSHOT en su lugar

## SetVolume()

Ajusta o silencia el nivel de sonido del sistema.

**Uso**: `SetVolume(vol$)`

vol$ puede ser uno de

- `m`: silenciar
- `u`: quitar silencio
- `t`: alterna el silencio
- `i`: aumentar 3 dB
- `d`: disminuir 3 dB

**Ejemplo:** `SetVolume ("m")`

## StyledEdit

### OpenStyledEdit()

ESTA FUNCIÓN ESTÁ OBSOLETA
Use el comando incorporado STYLEDEDIT en su lugar

### OpenStyledEditWithFile(f$)

ESTA FUNCIÓN ESTÁ OBSOLETA
Use el comando incorporado STYLEDEDIT en su lugar


---------------------------------------------------------------

[Volver al índice](../index.html)

