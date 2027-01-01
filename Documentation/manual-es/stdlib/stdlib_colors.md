# Subrutinas relacionadas con el color

**Subrutinas que manipulan texto y colores más allá de lo que `RenkuBASIC` puede hacer fácilmente.**

Para usar esta biblioteca, ponga el siguiente comando al principio de su código:  
`import stdlib_color`

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](../index.html)

---------------------------------------------------------------

## Bold()

Activa y desactiva el modo negrita

**Uso**: `Bold(mode)`

+ `mode`: 1 para activar, 0 (u omitido) para desactivar

**AVISO**: El texto en negrita no está activado por defecto en la configuración de la Terminal de RenkuOS.

## ClearToBlack()

Limpia la pantalla a negro; tenga en cuenta que lo que se escriba después estará en
los colores predeterminados de esa terminal a menos que se encargue de usar
instrucciones PRINT COLOR específicas.

**Uso**: `ClearToBlack()`

## ClearToWhite()

Limpia la pantalla a blanco; tenga en cuenta que lo que se escriba después estará
en los colores predeterminados de esa terminal a menos que se encargue de usar
instrucciones PRINT COLOR específicas.

**Uso**: `ClearToWhite()`

## Inverse()

Activa y desactiva el modo inverso  
(mismo efecto que `PRINT REVERSE`, pero llamarlo `reverse` sería buscar problemas)

**Uso**: `Inverse(mode)`

+ `mode`: 1 para activar, 0 (u omitido) para desactivar

## Underline()

Activa y desactiva el modo subrayado

**Uso**: `Underline(mode)`

+ `mode`: 1 para activar, 0 (u omitido) para desactivar


---------------------------------------------------------------

[Volver al índice](../index.html)

