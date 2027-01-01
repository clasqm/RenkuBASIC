# Manual de usuario de RenkuBASIC

RenkuBASIC es un intérprete de BASIC para RenkuOS. Se basa en yab, que a su vez se
basa en yabasic; el lenguaje es en gran parte compatible con ambos, y este manual
describe RenkuBASIC tal como es hoy.

Cada capítulo explica un grupo de palabras clave y funciones relacionadas. Cada
entrada da la sintaxis, lo que hace el comando y un programa corto que puede
guardar en un archivo `.yab` y ejecutar con `renkubasic`. Los ejemplos usan solo
funciones explicadas antes en el manual siempre que es posible; cuando no lo es,
el texto enlaza al capítulo que las explica.

## Capítulos

1.  [Introducción](01-Introduction.html) \- ejecutar programas, el lenguaje de un
    vistazo, comentarios, variables, modo directo.
2.  [Números](02-Numbers.html) \- aritmética, funciones numéricas, operaciones de
    bits, números aleatorios y conversión de números.
3.  [Cadenas](03-Strings.html) \- variables de cadena, unión y comparación de
    cadenas, extracción y búsqueda de texto, conversión y formato.
4.  [Bucles, condiciones y subrutinas](04-Loops_and-conditions.html) \- `if`,
    `switch`, las sentencias de bucle, `goto`, `gosub`, `sub` y bibliotecas.
5.  [Matrices y datos](05-Arrays.html) \- `dim`, referencias a matrices,
    `data`/`read`, límites de matrices y borrado de matrices.
6.  [Manejo de archivos](06-File_handling.html) \- abrir, leer y escribir
    archivos, `eof`, `seek`, `tell` y atributos de archivo.
7.  [Impresión y entrada en consola](07-Console_printing.html) \- `print`,
    `input`, formato con `using`, colores de pantalla y posición del cursor,
    `inkey$`.
8.  [Interacciones con el sistema](08-System_interactions.html) \- ejecutar
    otros programas, fecha y hora, espera, `peek`/`poke`, el portapapeles,
    funciones de archivo, localización y documentación incorporada.
9.  [Alertas y paneles de archivos](09-Alerts_and_filepanels.html) \- `alert` y
    `filepanel`.
10. [Ventanas](10-Windows.html) \- abrir, cerrar y controlar ventanas de
    aplicación, y recibir mensajes de ellas.
11. [Vistas y dibujo](11-Views.html) \- vistas, boxviews, lienzos, vistas
    divididas y de pestañas, y los comandos `draw`.
12. [Widgets](12-Widgets.html) \- botones, casillas de verificación, deslizadores,
    controles de texto y los demás controles individuales.
13. [Widgets de lista](13-List-widgets.html) \- cuadros de lista, cuadros
    desplegables, cuadros de columnas y cuadros de árbol.
14. [Menús](14-Menus.html) \- barras de menú, submenús y menús emergentes.
15. [Manejo de medios](15-Media_handling.html) \- mapas de bits, sonido e
    impresión.
16. [Varios](16-Miscellaneous.html) \- ejecutar código, palabras reservadas,
    secuencias de escape y otras cosas.
17. La [biblioteca estándar](17-Standard_library.html) \- un nombre bastante
    pretencioso para una colección de rutinas

## Apéndices

- [Apéndice A](Appendix-A.html) \- todos los comandos y funciones, en orden
  alfabético, con enlaces al capítulo que los describe.
- [Apéndice B](Appendix-B.html) \- comandos y funciones propios de RenkuBASIC.
- [Apéndice C](Appendix-C.html) \- comandos y funciones de yab eliminados de
  RenkuBASIC.
- [Apéndice D](Appendix-D.html) \- el stub `rkb_launcher`.
