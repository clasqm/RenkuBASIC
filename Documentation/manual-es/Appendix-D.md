# Apéndice D. El stub rkb_launcher


[Volver al índice](./index.html)

---------------------------------------------------------------

RenkuBASIC mismo es una aplicación de fondo: no tiene ventana propia ni entrada en
el Deskbar. Un programa iniciado desde una Terminal parece, por tanto, un proceso
anónimo. El stub de lanzador, `rkb_launcher`, envuelve un programa en una pequeña
aplicación nativa para que aparezca en el Deskbar y en Aplicaciones recientes, y
para que cerrar cualquiera de los dos lados cierre el otro.

El stub vive en un archivo .zip (/boot/system/data/renkubasic/src/cppstub.zip) y se
construye con un Makefile simple, por separado de la compilación CMake del
intérprete.

## Construir un lanzador

Primero, descomprima cppstub.zip y descomprima los dos archivos que contiene en el
directorio donde desarrolló su archivo .yab.

Se construye un lanzador por programa. Nómbrelo con el programa que quiere envolver,
y luego ejecute `make` con ese nombre:

```sh
make AllInOne.yab
```
Esto escribe `./AllInOne`, un ejecutable ELF simple. No hay nada fijo en él salvo
cómo encuentra el intérprete: el lanzador busca el programa cuyo nombre es el
nombre de su propio ejecutable más `.yab` (`AllInOne` inicia `AllInOne.yab`), primero
en el mismo directorio que el lanzador y luego en el directorio actual. `make
clean` quita el lanzador y su archivo de objeto.

Una ruta de programa dada en la línea de comandos, o un archivo soltado sobre el
lanzador, tienen precedencia sobre la regla del nombre. Un lanzador ejecuta un
programa: otra soltada se ignora mientras un programa se está ejecutando.

El stub no lleva recursos propios, así que es un ejecutable ELF simple. Se puede
construir en cualquier lugar; encuentra su programa junto a sí mismo o en el
directorio actual. Cada lanzador tiene su propia firma de aplicación, hecha a partir
de su propio nombre de archivo: por ejemplo `AllInOne` tiene
`application/x-vnd.renkubasic-launcher.AllInOne`. El Deskbar agrupa las aplicaciones
en ejecución por firma, así que cada lanzador obtiene su propia entrada en el
Deskbar y puede ejecutar varios lanzadores al mismo tiempo.


Si el lanzador tiene un recurso de firma de aplicación, por ejemplo uno fijado con
el complemento de Tracker FileTypes, el lanzador usa esa firma en lugar de la hecha
a partir de su nombre de archivo. La firma del archivo y la firma usada al inicio
coinciden siempre, y no aparece ningún aviso. FileTypes también puede dar al
lanzador un icono.

![complemento filetypes](../manual-images/d.0.png)

Observe cómo cada una de sus aplicaciones de RenkuBASIC obtiene su propia entrada
en el Deskbar.

![deskbar actual](../manual-images/d.1.png)

y cómo después de cerrar el programa, aparece en el menú Aplicaciones recientes.

![aplicaciones recientes](../manual-images/d.2.png)

## Usar un lanzador

Ponga el lanzador y el archivo `.yab` en el mismo directorio, y luego inicie el
lanzador desde Tracker, desde el Deskbar o desde una Terminal:

```sh
./AllInOne
```
El Deskbar y Aplicaciones recientes muestran el nombre propio del lanzador
(`AllInOne`). Como el lanzador es una aplicación de primer plano corriente, es la
entrada del Deskbar para el programa; el intérprete sigue ejecutándose en segundo
plano detrás de él.

## Apagado

Cualquiera de los dos lados cierra el otro. Cuando el programa termina, el lanzador
sale; cuando se cierra el lanzador, se pide al intérprete que salga y se lo mata si
no lo ha hecho después de 1,5 segundos. Un programa que tiene datos sin guardar
debe, por tanto, manejar `_QuitRequested` por sí mismo (vea
[el capítulo 10](10-Windows.html#messages)) en lugar de confiar en que se cierre.

## Encontrar el intérprete

El stub busca `renkubasic` en este orden: el directorio indicado por la variable de
entorno `RENKUBASIC_DIR`, el directorio propio del lanzador, los directorios de
`PATH`, y finalmente los directorios estándar de binarios. Si el intérprete está
instalado en un lugar poco habitual, fije `RENKUBASIC_DIR`.

## Firma de aplicación

Todos los stubs se construyen desde la misma fuente, pero cada lanzador tiene su
propia firma de aplicación: `application/x-vnd.renkubasic-launcher.` seguida del
nombre de archivo del lanzador. Dos lanzadores con nombres de archivo diferentes
tienen, por tanto, firmas diferentes y entradas separadas en el Deskbar. Dos
lanzadores con el mismo nombre de archivo, en directorios distintos, tienen la misma
firma; dé a uno de ellos una firma diferente con FileTypes si necesita que estén
separados.

Un lanzador sin recurso de firma de aplicación usa la firma hecha a partir de su
nombre de archivo. Un lanzador con recurso de firma de aplicación usa la firma de
ese recurso. Para fijar una firma a mano, cámbiela en el complemento de Tracker
FileTypes; el lanzador la recoge en el siguiente inicio sin ningún aviso.

---------------------------------------------------------------

[Volver al índice](./index.html)


