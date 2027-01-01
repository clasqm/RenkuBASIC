# Subrutinas relacionadas con figlet

**Muestran mensajes de texto en fuentes decorativas.**

Estas subrutinas necesitan la utilidad *figlet*. No forma parte de la instalación
predeterminada de RenkuOS y se debe instalar con el comando
`pkgman install figlet`
o fijar como dependencia en el `.PackageInfo.` de su aplicación.
Estas rutinas NO comprobarán si *figlet* está disponible.

Hay cientos de fuentes de figlet disponibles en la web. No tengo intención de hacer
subrutinas para todas. Esta biblioteca solo manejará las fuentes que vienen con la
distribución de figlet de RenkuOS.

Todas las subrutinas de esta biblioteca usan los mismos parámetros:  
`FigletFontName(align, width, text$)`

- align: 0 - izquierda, 1 - centrado, 2 - derecha
- Width - Ancho de la Terminal, 0 usa 80 por defecto. Use `peek("screenwidth")`
o `system$("tput cols")` si no está seguro.
- text$ - El texto a imprimir

Para usar esta biblioteca, ponga el siguiente comando al principio de su código:  
`import stdlib_figlet`

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](../index.html)

---------------------------------------------------------------

## FigletBanner()

```
######                                     
#     #   ##   #    # #    # ###### #####  
#     #  #  #  ##   # ##   # #      #    # 
######  #    # # #  # # #  # #####  #    # 
#     # ###### #  # # #  # # #      #####  
#     # #    # #   ## #   ## #      #   #  
######  #    # #    # #    # ###### #    # 
```

## FigletBig()

```
 ____  _       
|  _ \(_)      
| |_) |_  __ _ 
|  _ <| |/ _` |
| |_) | | (_| |
|____/|_|\__, |
          __/ |
         |___/ 
```

## FigletBlock()

```
_|_|_|    _|                      _|        
_|    _|  _|    _|_|      _|_|_|  _|  _|    
_|_|_|    _|  _|    _|  _|        _|_|      
_|    _|  _|  _|    _|  _|        _|  _|    
_|_|_|    _|    _|_|      _|_|_|  _|    _|  
```

## FigletBubble()

```
  _   _   _   _   _   _  
 / \ / \ / \ / \ / \ / \ 
( B | u | b | b | l | e )
 \_/ \_/ \_/ \_/ \_/ \_/ 
```

## FigletDigital()

```
+-+-+-+-+-+-+-+
|d|i|g|i|t|a|l|
+-+-+-+-+-+-+-+
```

## FigletIvrit()

```
                                                          _   _            ___ 
                                                         | |_(_)_ ____   _|_ _|
                                                         | __| | '__\ \ / /| | 
                                                         | |_| | |   \ V / | | 
                                                          \__|_|_|    \_/ |___|
```

## FigletLean()

```
    _/                               
   _/    _/_/      _/_/_/  _/_/_/    
  _/  _/_/_/_/  _/    _/  _/    _/   
 _/  _/        _/    _/  _/    _/    
_/    _/_/_/    _/_/_/  _/    _/     
```

## FigletMini()

```
._ _ o._ o 
| | ||| || 
```

## FigletScript()

```
               o          
 ,   __   ,_        _ _|_ 
/ \_/    /  |  |  |/ \_|  
 \/ \___/   |_/|_/|__/ |_/
                 /|       
                 \|       
```

## FigletShadow()

```
      |               |                
  __| __ \   _` |  _` |  _ \\ \  \   / 
\__ \ | | | (   | (   | (   |\ \  \ /  
____/_| |_|\__,_|\__,_|\___/  \_/\_/   
```

## FigletSlant()

```
         __            __ 
   _____/ /___ _____  / /_
  / ___/ / __ `/ __ \/ __/
 (__  ) / /_/ / / / / /_  
/____/_/\__,_/_/ /_/\__/  
```

## FigletSmall()

```
               _ _ 
 ____ __  __ _| | |
(_-< '  \/ _` | | |
/__/_|_|_\__,_|_|_|
```

## FigletSmallScript()

```
 ,           _,  |\ |\  ,   _   ,_  o    _|_ 
/ \_/|/|/|  / |  |/ |/ / \_/   /  | | |/\_|  
 \/  | | |_/\/|_/|_/|_/ \/ \__/   |/|/|_/ |_/
                                     (|      
```

## FigletSmallShadow()

```
                 | |     |              |              
(_-<  ` \   _` | | |(_-<   \   _` |  _` |  _ \\ \  \ / 
___/_|_|_|\__,_|_|_|___/_| _|\__,_|\__,_|\___/ \_/\_/  
```

## FigletSmallSlant()

```
                 ____    __          __ 
  ___ __ _  ___ _/ / /__ / /__ ____  / /_
 (_-</  ' \/ _ `/ / (_-</ / _ `/ _ \/ __/
/___/_/_/_/\_,_/_/_/___/_/\_,_/_//_/\__/ 
```

## FigletStandard

```
     _                  _               _ 
 ___| |_ __ _ _ __   __| | __ _ _ __ __| |
/ __| __/ _` | '_ \ / _` |/ _` | '__/ _` |
\__ \ || (_| | | | | (_| | (_| | | | (_| |
|___/\__\__,_|_| |_|\__,_|\__,_|_|  \__,_|
```


---------------------------------------------------------------

[Volver al índice](../index.html)

