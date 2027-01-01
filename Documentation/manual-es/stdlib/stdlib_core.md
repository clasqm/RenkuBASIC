# Subrutinas básicas

**Subrutinas relacionadas con el sistema**

Para usar esta biblioteca, ponga el siguiente comando al principio de su código:
`import stdlib_core`

Hay cierta superposición entre esta biblioteca y `stdlib_renkuos`.
Estas rutinas están más relacionadas con el sistema operativo, mientras que
`stdlib_renkuos` está más relacionada con la GUI y es específica de RenkuOS. Aun
así, la situación es flexible y las rutinas pueden moverse entre estas bibliotecas
en las primeras etapas del desarrollo de RenkuBASIC.

Para usar esta biblioteca, ponga el siguiente comando al principio de su código:  
`import stdlib_core`  

----------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](../index.html)

-----------------------------------------------
## BrightnessDown()

Reduce el brillo de la pantalla en un 10 %

**Uso**: `BrightnessDown()`

## BrightnessMid()

Fija el brillo de la pantalla al 50 %

**Uso**: `BrightnessMid()`

## BrightnessUp()

Aumenta el brillo de la pantalla en un 10 %

**Uso**: `BrightnessUp()`

## CatTextfile$()

Toma el contenido de un archivo de texto y lo asigna a una variable.

Una alternativa a OPEN un archivo, leerlo línea por línea y luego CLOSE.

**Uso**: a$ = `CatTextfile$(filename$)`

## ClearKeyboard()
Limpia el búfer del teclado para ayudar a evitar pulsaciones accidentales.
Adaptado/adoptado de una rutina de QuickBASIC de Matthew R. Usner.

**Uso**: `ClearKeyboard()`

Se necesita CLEAR SCREEN

## DateISO$()

Devuelve la salida del comando `date` de RenkuOS en formato ISO8601, que es
diferente del formato nativo de RenkuBASIC.

Tenga en cuenta que esto devolverá la hora del **reloj de hardware**.
Si el suyo está en GMT/UTC en lugar de la hora local, eso es lo que obtendrá.

**Uso:** a$ = DateISO$()

**Ejemplo**

```
import stdlib_core: clear screen
print date$
print DatePosix$()
print DateISO$()
inkey$
```

![](imgs/core_date.png)

## GetKey$()

Sustituto de INKEY$.
INKEY$ no funciona en la versión actual de RenkuBASIC.
Hay cierta incompatibilidad entre la versión actual de ncurses y el código de yab.
La investigación continúa, pero hasta que se resuelva, puede usar esto en su lugar.
Las teclas detectables son:
ABCDEFGHIJKLMNOPQRSTUVWXYZDOCU abcdefghijklmnopqrstuvwxyz
1234567890 ~`!@#$%^&*()_+{}[]|\\:";'<>,.?/
f1 .. f12 (puede requerir la tecla Fn en algunos teclados)
esc tab scrndown (también conocido como PgDown) scrnup (también conocido como PgUp) enter

**Uso**: `a$ = GetKey$(timeout)`

## GetLanguage$()

ESTA FUNCIÓN ESTÁ OBSOLETA
Use la función incorporada LANGUAGE$ en su lugar

## DatePosix$(), DATEPOSIX$(), dateposix$()

Devuelve la salida predeterminada del comando `date` de RenkuOS, que está en un
formato diferente del formato nativo de RenkuBASIC.

**Uso:** a$ = DatePosix$()

**Ejemplo:** vea `DateISO$()` arriba

## FindTempDir$()

ESTA FUNCIÓN ESTÁ OBSOLETA
Use la constante incorporada TEMPDIR$ en su lugar

## FreeFile()

ESTA FUNCIÓN ESTÁ OBSOLETA
Use la función incorporada FREEFILE en su lugar

## InCount()

Devuelve el número de veces que se encuentra una subcadena dentro de una cadena.

Mientras que `INSTR()` le dice si (y dónde) se puede encontrar una subcadena,
`InCount` le dice con qué frecuencia se puede encontrar.

**Uso**: `a = InCount(Searchthis$, LookForThis$)`

**Ejemplo**: `print InCount("abracadabra", "bra")`

Adaptado/adoptado de una rutina de QuickBASIC de Matthew R. Usner.

## InTerminal()

Determina si su programa se está ejecutando en una Terminal o no.

**Uso**: `a = InTerminal()`

Devuelve 1 si se ejecuta en una Terminal, 0 si no.

Use esto **ANTES** de `CLEAR SCREEN` para determinar si su programa se ejecuta en
una terminal.  
`CLEAR SCREEN` hará fallar su programa si se ejecuta sin interfaz.

## KillProgram()

Para nuestros propósitos, esto matará un programa completo, por ejemplo
MediaPlayer o WebPositive, y TODAS sus ventanas, aunque el comando kill
subyacente puede bajar a más detalle.

**Uso**: `KillProgram(Program$)`

## LaunchMe()

Abre cualquier programa de su sistema, o cualquier archivo en su programa
predeterminado.

(No se puede llamar OPEN: RenkuBASIC ya lo está usando)

**Uso**: `LaunchMe(pathname$)`

**Ejemplo**: `LaunchMe("/boot/system/apps/Otter-Browser/Otter-Browser")`

## LoremIpsum()

Imprime texto de relleno. Nota: sin LF al final.

**Uso**: `LoremIpsum()`

## LoremIpsum$()

Guarda texto de relleno en una variable de cadena.

**Uso**: `a$ = LoremIpsum$()`

## MkTempDir$()
Crea un directorio temporal usando la utilidad estándar `mktemp` de RenkuOS y
devuelve su nombre.

El directorio temporal tendrá el patrón /tmp/tmp.XXXXXXXXXX, donde XXXXXXXXXX es
una secuencia alfanumérica aleatoria.

**Uso**: `a$ = MkTempDir$()`

## MkTempFile$()
Crea un archivo temporal usando la utilidad estándar `mktemp` de RenkuOS y devuelve
su nombre.

El archivo temporal tendrá el patrón /tmp/tmp.XXXXXXXXXX, donde XXXXXXXXXX es una
secuencia alfanumérica aleatoria.

**Uso**: `a$ = MkTempFile$()`

## MountAllVolumes()

Monta todos los volúmenes montables en lectura/escritura

**Uso**: `MountAllVolumes()`

## MountVolume()

Monta un volumen especificado en lectura/escritura

**Uso**: `MountVolume(vol$)`

## MountVolumeRO()

Monta un volumen especificado en solo lectura

**Uso**: `MountVolumeRO(vol$)`

## NetworkIsUp()

Hace ping al servidor DNS de Google para ver si su red funciona.

Fallará si Google está caído, pero en ese caso la civilización ha colapsado y
usted tiene problemas mayores. Disfrute del apocalipsis.

Si su red está realmente caída, esto puede congelar su programa unos segundos.

**Uso**: `if NetworkIsUp() do something ...`

Devuelve 1 si la red funciona, 0 si no.
## ReadLink$()

Da la ruta real de un enlace simbólico.

**Uso**: `a$ = ReadLink$(link$)`

**Ejemplo**

```
import stdlib_core: clear screen
print ReadLink$("/boot/system/lib/libamd.so.2")

Output is: /boot/system/lib/libamd.so.2.4.6
```
## ScreenMode$()

Obtiene las propiedades de pantalla del espacio de trabajo actual de RenkuOS.

**Uso**: `a$ = ScreenMode$()`

**Devuelve**: una cadena con la siguiente información, separada por espacios:

x-dimension y-dimension colourdepth frequency

Use TOKEN o SPLIT para obtener la parte que necesita, y luego VAL para
transformarla en un valor numérico.

## SetType()
Fija el tipo MIME de un archivo.

**Uso**: SetType (type$, file$)

## ShutDown()

Apaga o reinicia la computadora.

Muestra un diálogo de apagar/reiniciar/cancelar.

**Uso:** `ShutDown()`

## StripLF$()

ESTA FUNCIÓN ESTÁ OBSOLETA
Use la función incorporada CHOMP$() en su lugar

## SwitchToWorkspace()

Cambia al espacio de trabajo especificado (de 0 a 31, NO de 1 a 32)

**Uso**: `SwitchToWorkspace(space)`

Si intenta cambiar a un espacio de trabajo que no existe, esto no tendrá efecto.

## SysInfo$()

Obtiene información del sistema.

Obtiene información del sistema de la utilidad `sysinfo`, en una sola cadena
enorme separada por LF.

**Uso**: a$ = SysInfo$()

## TermHeight()

Una alternativa a `peek("screenheight")`.

La encuentro un poco más fiable, sobre todo con Konsole.

**Uso**: `a = TermHeight()`

## TermSizeWarning()

Avisa al usuario si el tamaño de la Terminal es demasiado pequeño.

Una ventana de Terminal o Konsole se puede redimensionar a tamaños bastante
ridículos. Algunos comandos de RenkuBASIC (en particular los comandos "box" de
`stdlib_native`) presuponen una Terminal de al menos 80x25. Todo se trata de
valores predeterminados razonables.

Esta rutina, si la llama al principio de su programa (pero después de
`clear screen`), pide al usuario que redimensione su Terminal al menos a ese
tamaño.

**Uso:** `TermSizeWarning()`

**Ejemplo:**

```
import stdlib_core: clear screen
TermSizeWarning()
```

## TermWidth()

Una alternativa a `peek("screenwidth")`.

La encuentro un poco más fiable, sobre todo con Konsole.

**Uso**: `a = TermWidth()`

## UnmountVolume()

Desmonta un volumen especificado

**Uso**: `UnmountVolume(vol$)`

## Vmstat$()

Obtiene información del sistema.

Obtiene información del sistema de la utilidad `vmstat`, en una gran cadena
separada por LF, en el siguiente orden:

- memoria máxima
- memoria libre
- memoria necesaria
- memoria de caché de bloques
- espacio de intercambio máximo
- espacio de intercambio libre
- fallos de página

**Uso**: a$ = Vmstat$()

## Uname$()

Obtiene información del sistema.

Obtiene información del sistema de la utilidad `uname`, en una gran cadena, en el
siguiente orden:

- nombre del kernel
- nombre del nodo de red
- versión del kernel
- versión del kernel
- máquina
- procesador
- sistema operativo

En mi máquina eso da:  
`RenkuOS shredder 1 hrev57937+129 Dec 10 2024 21:49 x86_64 x86_64 RenkuOS`

Un poco repetitivo, pero puede usar SPLIT o TOKEN para obtener las partes que
realmente necesita.

## WhereAmI$()

ESTA FUNCIÓN ESTÁ OBSOLETA
Use la variable incorporada CURRENTDIR$ en su lugar


---------------------------------------------------------------

[Volver al índice](../index.html)

