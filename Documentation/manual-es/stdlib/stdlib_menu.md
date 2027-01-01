# Subrutinas relacionadas con menús

**Rutinas que crean menús en pantalla para su programa.**

Estas subrutinas necesitan varias utilidades externas. Las instrucciones de
instalación se dan en cada sección.

Para usar esta biblioteca, ponga el siguiente comando al principio de su código:  
`import stdlib_menu`

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](../index.html)

---------------------------------------------------------------

## LotusMenu$()

Crea un menú al estilo Lotus 1-2-3.

Para los jóvenes entre nosotros, Lotus 1-2-3 era una hoja de cálculo de la era de
DOS que usaba un menú horizontal de una línea en la parte inferior de la pantalla.
Esta subrutina emula esa capacidad, pero también puede colocarla en la parte
superior de la pantalla. O en cualquier lugar, en realidad.

Esta subrutina necesita la utilidad incluida `stdlib_smenu`, un programa que crea
menús. Puede encontrar el código fuente y las condiciones de licencia
[aquí](https://github.com/p-gen/smenu).

**Uso**: `a$ = LotusMenu$(Itemlist$)`

- `Itemlist$`: una lista de opciones de menú de UNA PALABRA, separadas por espacios

Navegue por el menú con las teclas de flecha izquierda y derecha.
Pulse ENTER para seleccionar. El manejo del ratón está desactivado (el clic simple
funcionaba, pero el doble clic no).

Alternativamente, pulse / y luego escriba el nombre del elemento hasta que el
correcto sea el único resaltado, y luego pulse Enter.

Si las opciones exceden el espacio horizontal disponible, el menú se desplazará
para compensar.

LotusMenu siempre funciona con video inverso, así que el color no es algo de lo que
deba preocuparse.

![](imgs/menu_lotusmenu2.png)

**Ejemplo**:

```
#!  renkubasic
import stdlib_menu: import stdlib_cursor: clear screen
while(instr(a$,"Exit") = 0)
	CursorHome()
	a$ = LotusMenu$("This is just a demo. Select Exit")
wend
a$ = ""
while(instr(a$,"Exit") = 0)
	CursorBottom()
	a$ = LotusMenu$("This is the second demo. Select Exit")
wend: exit
```

![](imgs/menu_lotusmenu.png)

## Pmenu()

Crea un menú desplegable simple.

Esta subrutina necesita la utilidad incluida `stdlib_pmenu`, un programa de Python
que crea menús desplegables simples. Puede obtener el código fuente y las
condiciones de licencia [aquí](https://github.com/sgtpep/pmenu). Usar esta utilidad
añadirá `python3` a las dependencias de su aplicación.

`Pmenu` limpiará la pantalla al mostrar su menú, así que prepárese para recrear su
pantalla.

Una vez creado, el usuario puede navegar por el menú con las teclas de flecha o
simplemente escribir las opciones hasta que solo quede una. ENTER selecciona. ESC
sale y produce una cadena vacía.

**Uso**: `a$ = Pmenu$ (Title$, Item$)`

- `Title$:` lo que se imprimirá encima del menú. Puede tener varias palabras.
- `Item$:` una lista de elementos de menú de UNA PALABRA, separados por espacios.

**Ejemplo**:

```
#!  renkubasic
import stdlib_core: import stdlib_menu: clear screen
print reverse "Press ESC to access the menu": print
for f = 1 to 2: LoremIpsum(): next f
while (m$ <> "esc"): m$ = inkey$ : wend
a$ = Pmenu$( "The Menu!", "File Edit Search View Window Help")
a$ = chomp$(a$) //get rid of unwanted LF
clear screen: print: print: 
for f = 1 to 2: LoremIpsum(): next f   //recreate screen
Print reverse at (0,0) "   You selected " + a$ + "   "
inkey$: exit
```

![](imgs/menu_pmenu.png)

## PmenuDir()

Crea un menú desplegable simple que elige un directorio.

Esta subrutina necesita la utilidad incluida `stdlib_pmenu`, un programa de Python
que crea menús desplegables simples. Puede obtener el código fuente y las
condiciones de licencia [aquí](https://github.com/sgtpep/pmenu). Usar esta utilidad
añadirá `python3` a las dependencias de su aplicación.

`Pmenu` limpiará la pantalla al mostrar su menú, así que prepárese para recrear su
pantalla.

Una vez creado, el usuario puede navegar por el menú con las teclas de flecha o
simplemente escribir las opciones hasta que solo quede una. ENTER selecciona. ESC
sale y produce una cadena vacía.

**Uso**: `a$ = PmenuDir$ (Title$, InitialDir$)`

- `Title$:` lo que se imprimirá encima del menú. Puede tener varias palabras.
- `InitialDir$:` el directorio opcional por el que empezar.

**Devuelve**: el directorio elegido como cadena

Por desgracia, solo podemos usar esto para construir rutas, ya que no tenemos un
comando CHDIR.

**Ejemplo**

```
#!  renkubasic
import stdlib_core: import stdlib_menu: clear screen
print reverse "Press ESC to access the menu": print
while (m$ <> "esc"): m$ = inkey$ : wend
d$ = chomp$(system$("pwd"))
a$ = PmenuDir$( "Directories in " + d$)
clear screen
Print reverse " You selected " + d$ + "/" + a$ : 
print reverse "Press ESC to access the menu again": inkey$
d$ = "/boot/home/Desktop"
a$ = PmenuDir$( "Directories in " + d$, d$)
clear screen
Print reverse " You selected " + d$ + "/" + a$ 
inkey$: exit
```


---------------------------------------------------------------

[Volver al índice](../index.html)

