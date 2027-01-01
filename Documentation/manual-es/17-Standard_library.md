# 17\. Bibliotecas estándar

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](./index.html)

---------------------------------------------------------------

## Introducción

Esta es la documentación de las bibliotecas estándar de RenkuBASIC.
Estas bibliotecas se convirtieron a partir de un conjunto anterior llamado
*Basenji* para el dialecto *yabasic* solo de CLI. Antes de eso, algunas partes se
conocían como *Basku* y se escribieron para el dialecto *bas*. Pueden quedar restos
de este origen en la documentación.

## Bibliotecas:

¡Todas estas bibliotecas están en desarrollo! Por ejemplo, puede ver que solo están
disponibles algunas funciones de la utilidad `dialog`. Esas rutinas no desaparecerán
en versiones posteriores, pero se les unirán nuevas que exploren otros aspectos de
`dialog`.

Muchas funcionalidades que ve aquí se incorporarán más tarde a RenkuBASIC mismo. De
hecho, uno de los principales focos del desarrollo de RenkuBASIC es sacar
características de la biblioteca estándar, convertirlas en características del
lenguaje mismo y marcar como obsoletas las equivalentes de la biblioteca. Habrá
documentación sobre cualquier medida de transición. Este proceso ya ha empezado.

### stdlib_colors.yab: Subrutinas relacionadas con el color

Subrutinas que manipulan los colores de texto y de fondo de una Terminal más allá
de lo que RenkuBASIC puede hacer fácilmente.

Haga clic [aquí](./stdlib/stdlib_colors.html) para más detalles de las rutinas
disponibles.

### stdlib_core.yab: Subrutinas básicas

Subrutinas que pueden ser llamadas desde otras rutinas.

Haga clic [aquí](./stdlib/stdlib_core.html) para más detalles de las rutinas
disponibles.

### stdlib_cursor.yab: Subrutinas relacionadas con el cursor

Manipulan el cursor en un programa de CLI.

Estas subrutinas necesitan la utilidad *tput*. Es parte del paquete `ncurses` y
debería estar ya presente en una instalación predeterminada de RenkuOS.

Haga clic [aquí](./stdlib/stdlib_cursor.html) para más detalles de las rutinas
disponibles.

### stdlib_dialog.yab: Subrutinas relacionadas con dialog

Muestran una variedad de widgets basados en texto y obtienen información del
usuario.

Estas subrutinas necesitan la utilidad `dialog`. No forma parte de la instalación
predeterminada de RenkuOS y se debe instalar con el comando
`pkgman install dialog` o fijar como dependencia en el `.PackageInfo.` de su
aplicación.

Haga clic [aquí](./stdlib/stdlib_dialog.html) para más detalles de las rutinas
disponibles.

### stdlib_figlet.yab: Subrutinas relacionadas con figlet

Muestran mensajes de texto en fuentes decorativas.

Estas subrutinas necesitan la utilidad `figlet`. No forma parte de la instalación
predeterminada de RenkuOS y se debe instalar con el comando
`pkgman install figlet` o fijar como dependencia en el `.PackageInfo.` de su
aplicación.

Haga clic [aquí](./stdlib/stdlib_figlet.html) para más detalles de las rutinas
disponibles.

### stdlib_files.yab: Subrutinas relacionadas con archivos

Subrutinas que obtienen información sobre archivos o los manipulan de alguna
manera.

Haga clic [aquí](./stdlib/stdlib_files.html) para más detalles de las rutinas
disponibles.

### stdlib_foreign.yab: Subrutinas externas

Usan programas externos dentro del código de yabmm.

Estas subrutinas utilizan utilidades que no vienen con una instalación
predeterminada de RenkuOS, y que no se pueden instalar desde el repositorio de
RenkuOSDepot, sino que se deben descargar de un sitio web externo, o vienen con
`yabmm`.

Tendrá que asegurarse de que su usuario las tiene.

Haga clic [aquí](./stdlib/stdlib_foreign.html) para más detalles de las rutinas
disponibles.

### stdlib_renkuos.yab: Subrutinas relacionadas con RenkuOS

Estas subrutinas utilizan utilidades que vienen con una instalación predeterminada
de RenkuOS.

Haga clic [aquí](./stdlib/stdlib_renkuos.html) para más detalles de las rutinas
disponibles.

### stdlib_hdialog.yab: Subrutinas relacionadas con hdialog

Muestran una variedad de widgets gráficos y obtienen información del usuario.

Estas subrutinas necesitan la utilidad `hdialog`. No forma parte de la instalación
predeterminada de RenkuOS y se debe instalar con el comando
`pkgman install hdialog` o fijar como dependencia en el `.PackageInfo.` de su
aplicación.

Haga clic [aquí](./stdlib/stdlib_hdialog.html) para más detalles de las rutinas
disponibles.

### stdlib_kdialog.yab: Subrutinas relacionadas con dialog

Muestran una variedad de widgets gráficos y obtienen información del usuario.

Estas subrutinas necesitan la utilidad `kdialog`. No forma parte de la instalación
predeterminada de RenkuOS y se debe instalar con el comando
`pkgman install dialog` o `pkgman install dialog_kf6`, según cómo estén
configuradas sus aplicaciones KDEU, o fijar como dependencia en el `.PackageInfo.`
de su aplicación.

Haga clic [aquí](./stdlib/stdlib_kdialog.html) para más detalles de las rutinas
disponibles.

### stdlib_menu.yab: Subrutinas relacionadas con menús

Rutinas que crean menús en pantalla para su programa.

Estas subrutinas necesitan varias utilidades externas. Las instrucciones de
instalación se dan en cada sección.

Haga clic [aquí](./stdlib/stdlib_menu.html) para más detalles de las rutinas
disponibles.

### stdlib_native.yab: Subrutinas nativas de RenkuBASIC

Usan rutinas BASIC varias.

Estas subrutinas están escritas en BASIC y no necesitan utilidades externas salvo
`tput`, parte de `ncurses`, que se instala por defecto en RenkuOS.

Haga clic [aquí](./stdlib/stdlib_native.html) para más detalles de las rutinas
disponibles.

### stdlib_repo.yab: Subrutinas relacionadas con RenkuOS

Usan utilidades varias del repositorio de Haiports.

Estas subrutinas utilizan utilidades que no vienen con una instalación
predeterminada de RenkuOS, pero que se pueden instalar desde el repositorio de
RenkuOSPorts. Tendrá que asegurarse de que su usuario las tiene, p. ej. fijándolas
como dependencia en el `.PackageInfo` de su aplicación.

Haga clic [aquí](./stdlib/stdlib_repo.html) para más detalles de las rutinas
disponibles.

### stdlib_shanty.yab: Subrutinas relacionadas con shanty

Muestran una variedad de widgets gráficos y obtienen información del usuario.

Estas subrutinas necesitan la utilidad `shanty`. No forma parte de la instalación
predeterminada de RenkuOS y se debe instalar con el comando
`pkgman install shanty` o fijar como dependencia en el `.PackageInfo.` de su
aplicación.

Haga clic [aquí](./stdlib/stdlib_shanty.html) para más detalles de las rutinas
disponibles.

### stdlib_toilet.yab: Subrutinas relacionadas con toilet (sin bromas, por favor)

Muestran mensajes de texto en fuentes decorativas.

Estas subrutinas necesitan la utilidad `toilet`. No forma parte de la instalación
predeterminada de RenkuOS y se debe instalar con el comando
`pkgman install toilet`, o fijar como dependencia en el `.PackageInfo.` de su
aplicación.

Haga clic [aquí](./stdlib/stdlib_toilet.html) para más detalles de las rutinas
disponibles.

---------------------------------------------------------------

[Volver al índice](./index.html)


