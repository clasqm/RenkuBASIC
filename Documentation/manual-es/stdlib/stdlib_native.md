# Subrutinas nativas de RenkuBASIC

**Usan rutinas BASIC varias**

Estas subrutinas están escritas en BASIC y no necesitan utilidades externas salvo,
en unos pocos casos, `tput`, parte de `ncurses`, que se instala por defecto en
RenkuOS, y algunas otras utilidades GNU comunes.

Para usar esta biblioteca, ponga los siguientes comandos al principio de su código:  
`import stdlib_core`  
`import stdlib_native`

--------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](../index.html)

---------------------------------------------------------------
## ArraySort()
Ordena una matriz numérica de UNA dimensión.

**Uso**: `ArraySort(a())`

No intente a() = ArraySort(a()), no funcionará.  
Su matriz debería ser global: he tenido resultados inconsistentes con matrices
locales.

## ArraySort$()
Ordena una matriz de cadenas de UNA dimensión (sin distinguir mayúsculas).

**Uso**: `ArraySort$(a$())`

No intente a$() = ArraySort$(a$()), no funcionará.  
Su matriz debería ser global: he tenido resultados inconsistentes con matrices
locales.

## BoxHat (Kolumn, Row, Label$)

Dibuja un "sombrero" (normalmente) encima de un `box` que se parece a una
pestaña de título de RenkuOS; siempre será negro sobre amarillo, para armonizar
con las pestañas propias de RenkuOS.

Esta rutina ya está incorporada en los comandos "box" nativos de esta biblioteca,
pero está disponible para sus propias construcciones.

**Uso**: `BoxHat (Kolumn, Row, Label$)`  
- *Row*: dónde empezar el boxhat desde arriba, contando desde 1  
- *Kolumn*: dónde empezar el boxhat desde la izquierda, contando desde 1  
- *Label$*: texto a imprimir  

## Capitalize$()

Pone en mayúscula la primera letra de cada palabra de una cadena después de
convertir primero todo a minúsculas.

Adaptado/adoptado de una rutina de QBASIC de Matthew R. Usner.

**Uso:** Capitalize$(Orig$)

**Ejemplo**

```
import stdlib_native
print Capitalize$("this is a CLEAR case of capitalization")
```

También aceptará `Capitalise$()`, pero solo en CamelCase.

## ColorSelector()

Muestra un cuadro de selección de color nativo.

A diferencia de los selectores de color de Kdialog, Shanty, etc., este selector
de color nativo solo trata colores que `RenkuBASIC` puede manejar. Combinaciones
sin sentido como texto negro sobre fondo negro NO se aceptan.

La rutina muestra un código que luego puede pasar a `PrintInColor()` o
`PrintAtInColor()`.

**Uso:** `a = ColorSelector()`

**Devuelve:** una variable numérica que otras rutinas pueden analizar

**Ejemplo**

```
import stdlib_core: import stdlib_native
clear screen
a = ColorSelector()
b$ = LoremIpsum$()
clear screen
PrintInColor(a, b$) 
PrintAtInColor(0,10, 32, b$) 
inkey$
```

![](imgs/native_color_selector.png)

Si ya conoce el código, o su usuario lo ha seleccionado, puede pasarlo a la rutina
y saltarse el selector:

`a = ColorSelector(32)`

En ese caso, pasar 0 activará el selector de nuevo.

También puede usar `ColourSelector()`, pero solo en CamelCase.

## CountIn()

Devuelve el número de veces que se encuentra una subcadena `LookFor$` dentro de la
cadena `String$`.

**Uso:** CountIn(Search$, LookFor$, ignorecase)

`ignorecase`: 1 para búsqueda sin distinguir mayúsculas, 0 (u omitido) para
distinguir mayúsculas.

**Ejemplo**

```
import stdlib_native
print CountIn("AbracadabraABRACADABRA", "ra") // case-sensitive
print CountIn("AbracadabraABRACADABRA", "ra",1) // case-insensitive
```

Adaptado/adoptado de una rutina de QuickBASIC de Matthew R. Usner.

## Dissolve()

Un limpiador de pantalla alternativo.

**Uso:** Dissolve(waitfor)

* `waitfor`: un factor de ralentización, en diezmilésimas de segundo. Valor mínimo 1, predeterminado 5. 

**Ejemplo:**

```
import stdlib_core: import stdlib_native: clear screen
for f = 1 to 5: LoremIpsum(): next f: wait 2
Dissolve(4): inkey$: exit
```
Inspirado en una rutina de QuickBASIC de Matthew R. Usner, aunque no queda mucho
de su código aquí.

## HollowBox ()

Dibuja un cuadro hueco al estilo de RenkuOS en la pantalla.

**Uso**: `HollowBox (Kolumn, Row, Width, Height, BoxColor$, Bordercolor$, Label$)`
- *Row*: dónde empezar el cuadro desde arriba, contando desde 1; ¡deje espacio para la pestaña amarilla!
- *Kolumn*: dónde empezar el cuadro desde la izquierda, contando desde 1
- *Width*: ancho del cuadro; use TerminalWidth para asegurarse de que no escribe más allá del borde derecho de la terminal
- *Height*: alto del cuadro; use TerminalHeigh para asegurarse de que no escribe más allá del borde inferior de la terminal
- *BoxColor$*: el color del cuadro
- *BorderColor$*: el color del borde; están disponibles los siguientes colores: "black", "blue", "green", "cyan", "red", "magenta", "white" y "reverse".
- *Label$*: la etiqueta de la pestaña amarilla. Póngalo en una cadena vacía si no quiere pestaña.

Ejemplo:

```
#!  renkubasic
clear screen:import stdlib_native
SolidBox (5,5,50,8,"whi", "An example"): inkey$
HollowBox (25, 12, 40,10,"blue", "red", "Another example") : inkey$
```
![](imgs/native_hollowbox.png)

## InfoBox()

Muestra un cuadro con texto informativo.

El texto siempre se ajustará a 45 columnas y se centrará en la Terminal. El widget
se redimensionará verticalmente según el contenido, pero la Terminal de su usuario
puede estar solo a 80x25. Tiene unos 900 caracteres para jugar; ¡no ponga Guerra y
Paz ahí dentro!

**Uso**: `InfoBox(text$, label$)`

- `texts$`: el texto a formatear
- `label$`: la etiqueta en la pestaña de título del widget. Póngalo en una cadena vacía si no quiere pestaña.

**Ejemplo:**

```
import stdlib_native: clear screen
a$ = "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum."
InfoBox(a$, "Lorem Ipsummmmm...")
inkey$ : exit
```

![](imgs/native_infobox.png)

## InvertString$()

"12345" devuelve "54321"

Adaptado/adoptado de una rutina de QuickBASIC de Matthew R. Usner.

**Uso**: `a$ = InvertString$(StringToInvert$)`

**Ejemplo**: `clear screen: print InvertString$ ("abcdefghijklmnopqrstuvwxyz")`

## PrintAtInColor()

Imprime una cadena en colores especificados en una ubicación específica.

Esta rutina usa el código de color obtenido de `ColorSelector()` o puede pasar el
código manualmente en este punto.

**Uso:** PrintAtInColor(x,y, code, text$)

**Ejemplo:** vea `ColorSelector()`

También puede usar `PrintAtInColour()`, pero solo en CamelCase.

## PrintCentered()

Imprime una cadena centrada horizontalmente en la pantalla en la posición vertical
actual del cursor.

Esto supone que su cursor está actualmente en el margen izquierdo.

Tenga en cuenta que se sobrescribirá toda la línea.

**Uso:** `PrintCentered(astring$, revprint)`

* `revprint`: 0 (u omitido) para impresión normal, 1 para impresión inversa

Cualquier otro código para `revprint` se interpretará como un código de color
obtenido de `ColorSelector()`.

También aceptará `PrintCentred()`, pero solo en CamelCase.

**Ejemplo**

```
clear screen: import stdlib_native
PrintCentered("Abracadabra ABRACADABRA",0)
PrintCentered("Abracadabra ABRACADABRA",1)
PrintCentred("Abracadabra ABRACADABRA",32)

```

![](imgs/native_printcentered.png)

## PrintInColor()

Imprime una cadena en colores especificados en la ubicación actual del cursor.

Esta rutina usa el código de color obtenido de `ColorSelector()` o puede pasar el
código manualmente en este punto.

**Uso:** PrintInColor(code, text$)

**Ejemplo:** vea `ColorSelector()`

También puede usar `PrintInColour()`, pero solo en CamelCase.

## PrintRight()

Imprime una cadena justificada a la derecha en la pantalla en la posición vertical
actual del cursor.

Esto supone que su cursor está actualmente en el margen izquierdo.

Tenga en cuenta que se sobrescribirá toda la línea.

**Uso:** `PrintRight(thestring$, revprint)`

* `revprint`: 0 (u omitido) para impresión normal, 1 para impresión inversa

Cualquier otro código para `revprint` se interpretará como un código de color
obtenido de `ColorSelector()`.

**Ejemplo**

```
clear screen: import stdlib_native
PrintRight("Abracadabra ABRACADABRA",0)
PrintRight("Abracadabra ABRACADABRA",1)
PrintRight("Abracadabra ABRACADABRA",32)

```

![](imgs/native_printright.png)

## Reverse$()

Invierte una cadena.

ABCDE devuelve EDCBA

**Uso:** a$ = Reverse$(Text$)

**Ejemplo**

```
import stdlib_native
print Reverse$("this is a CLEAR case of reversion")
```

Adaptado/adoptado de una rutina de QuickBASIC de Matthew R. Usner.

## RotateLeft$()

"1234567890" devuelve "2345678901"

Adaptado/adoptado de una rutina de QuickBASIC de Matthew R. Usner.

**Uso**: a$ = RotateLeft$(text$)

## RotateRight()

"1234567890" devuelve "0123456789"

Adaptado/adoptado de una rutina de QuickBASIC de Matthew R. Usner.

**Uso**: a$ = RotateRight$(text$)

## SolidBox()

Dibuja un cuadro sólido al estilo de RenkuOS en la pantalla.

**Uso**: `SolidBox (Kolumn, Row, Width, Height, BoxColor$, Label$)`

- *Row*: dónde empezar el cuadro desde arriba, contando desde 1; ¡deje espacio para la pestaña amarilla!
- *Kolumn*: dónde empezar el cuadro desde la izquierda, contando desde 1
- *Width*: ancho del cuadro; use TerminalWidth para asegurarse de que no escribe más allá del borde derecho de la terminal
- *Height*: alto del cuadro; use TerminalHeight para asegurarse de que no escribe más allá del borde inferior
- *BorderColor$*: el color del borde; están disponibles los siguientes colores: "black", "blue", "green", "cyan", "red", "magenta", "white" y "reverse".
- *Label$*: la etiqueta de la pestaña amarilla. Póngalo en una cadena vacía si no quiere pestaña.

FALLARÁ si la terminal es más pequeña que 80x25. Lo siento, pero tengo que suponer
dimensiones razonables aquí. Puede que quiera mostrar una alerta diciendo al
usuario que redimensione su terminal.

Ejemplo:

```
#!  renkubasic
clear screen:import stdlib_native
SolidBox (5,5,50,8,"whi", "An example"): inkey$
```
![](imgs/native_solidbox.png)

## ShadowBox()

Un cuadro sin sombrero en color INVERTIDO, usado para crear una "sombra".

Me gusta el mío una celda abajo y dos a la derecha del cuadro normal que se
dibujará encima, pero experimente y vea qué funciona para usted.

Se ve mejor sobre fondos claros.

**Uso**: `ShadowBox(Kolumn, Row, Width, Height)`

**Ejemplo**

```
#!  renkubasic
import stdlib_native: clear screen
ShadowBox (7,6,50,8)
SolidBox (5,5,50,8,"cyan", "An example"): inkey$
```

![](imgs/native_shadowbox.png)

## SlideL2RBottom()

Desliza texto de izquierda a derecha empezando abajo a la izquierda.

**Uso:** `SlideL2RBottom(text$, inverse, delay)`

`text$`: texto a deslizar
`inverse`: 0 para texto normal, 1 para colores invertidos
`delay`: retraso entre letras. Predeterminado: 0,1 segundos

**NOTA**: Esta rutina no deslizará hasta la celda de abajo a la derecha, para
evitar que la línea de texto se desplace hacia arriba.

## SlideL2RTop()
Desliza texto de izquierda a derecha empezando arriba a la izquierda.
## TeleType()

Escribe texto lentamente.

Imprime texto un carácter cada vez empezando en la ubicación actual del cursor. El
retraso entre cada carácter impreso se mide en milisegundos (1/1000 de segundo; un
retraso de 1000 = 1 segundo). Si se especifica un valor de cero o menos, el retraso
predeterminado es de 50/1000 de segundo. Si se pulsa una tecla durante la SUB, el
resto de la cadena se imprime sin retraso.

**Uso**: TeleType(Text$, Delay)

+ `Text$`: texto a escribir
+ `Delay`: retraso en milisegundos (predeterminado 50)


**Ejemplo** 

```
import stdlib_core: import stdlib_native: clear screen
a$ = LoremIpsum$()
TeleType(a$, 200)
TeleTypePlus(a$, 200)
inkey$
```
Adaptado/adoptado de una rutina de QuickBASIC de Matthew R. Usner.

## TeleTypePlus()

Escribe texto lentamente.

Igual que TeleType, arriba, pero aumenta la ilusión de que un humano está
escribiendo al otro lado añadiendo esperas extra para espacios y puntuación. Es
algo sutil.

## TextBox()

Muestra un archivo de texto.

Este comando muestra un archivo de texto usando `less`, con `more` como respaldo.

Necesita que la biblioteca `stdlib_files` esté cargada.

**Uso:** `TextBox(filename$)`

**Ejemplo**

```
import stdlib_core: import stdlib_native: import stdlib_files: clear screen
TextBox("/boot/home/Nextcloud/RenkuBASIC/data/RenkuBASIC/libs/stdlib_native.yab")
```

## TextInputBottom$()

Crea un widget en la parte inferior de la terminal en el que el usuario puede
escribir una respuesta.

**Uso**: a$ = TextInputBottom$(text$, label$)

- `text$`: el texto o pregunta que se imprimirá en el widget
- `label$`: la etiqueta de la pestaña amarilla. Póngalo en una cadena vacía si no quiere pestaña.

**Ejemplo**

```
import stdlib_native: clear screen
b$ = "The routines in this library try to provide homegrown equivalents to the shanty or hdialog ones. "
b$ = b$ + "You just suply the prompt and the dialog is created for you. "
b$ = b$ + "How does this way of getting a line of text stack up to Shanty or hdialog?"
a$ = TextInputBottom$(b$, "The question is ...")
print at (0,0) a$
inkey$:exit
```

![](imgs/native_textinputbottom.png)

## TextInputTop$()

Crea un widget en la parte superior de la terminal en el que el usuario puede
escribir una respuesta.

**Uso:** a$ = TextInputTop$(text$)

- `text$`: el texto o pregunta que se imprimirá en el widget

Este widget nunca lleva una etiqueta amarilla. Lo intenté, pero se veía ridículo.

**Ejemplo**

```
import stdlib_native: clear screen
b$ = "The routines in this library try to provide homegrown equivalents to the shanty or hdialog ones. "
b$ = b$ + "You just suply the prompt and the dialog is created for you. "
b$ = b$ + "How does this way of getting a line of text stack up to Shanty or hdialog?"
a$ = TextInputTop$(b$)
print at (0,20) a$;
inkey$:exit

```

![](imgs/native_textinputtop.png)

## TodaysDate$()

Presenta la fecha actual en un formato más amigable para los humanos.

Lo siento, esto funciona solo en inglés, pero si quiere enviarme traducciones,
hágalo.

**Uso**: `TodaysDate$(form)`

Si `form` se pone a cero (u se omite), el resultado se dará en un formato
alfanumérico mixto. Probablemente haya un nombre para eso.

```
print TodaysDate$(0)

Sunday, the 3rd of August, 2025
```

Si se da cualquier otro valor para `form`, la fecha se traduce completamente a
palabras. Esto puede ser un poco más lento.

```
Print TodaysDate$(1)

Sunday, the third of August, 2025
```

## TriggerStrip()

Pone una tira de una línea en la parte inferior de la Terminal, con hasta cuatro
"botones".

También puede tener una segunda tira opcional encima con instrucciones.

**Uso:** `TriggerStrip(instructions$, trigger1$, trigger2$, trigger3$, trigger4$)`

- `instructions$`: si está presente, se usará para crear una segunda tira encima de los botones con instrucciones concisas.
- `trigger1$` a `trigger4$`: el texto de los `botones`; si no necesita los cuatro, por ejemplo si solo tiene un botón OK, puede dejar los otros como cadenas vacías, ¡empezando por el final!

**Ejemplos**

`TriggerStrip()` puede usarse por sí solo

```
import stdlib_native: clear screen
TriggerStrip("How likely are you to use this widget?", "Certain", "Probably", "Possibly", "")
inkey$
```

![](imgs/native_triggerstrip.png)

o puede usarse junto con `InfoBox`

```
import stdlib_native: clear screen
abouttstrip$ = "The TriggerStrip routine puts a one-line strip at the bottom of the Terminal, "
abouttstrip$ = abouttstrip$ + "with up to four 'buttons'. It can also have "
abouttstrip$ = abouttstrip$ + "an optional second strip above it with instructions. "
abouttstrip$ = abouttstrip$ + "How likely are you to use this widget?"
InfoBox(abouttstrip$, "About TriggerStrip$")
TriggerStrip("", "Certain", "Probably", "Possibly", "Unlikely")
inkey$
```

![](imgs/native_triggerstripinfobox.png)



---------------------------------------------------------------

[Volver al índice](../index.html)

