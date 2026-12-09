# Sottoprogrammi per figlet

**Mostrano messaggi di testo con caratteri elaborati.**

Queste routine richiedono l'utilità *figlet*. Non fa parte dell'installazione
predefinita di RenkuOS e va installata con il comando
`pkgman install figlet`
oppure impostata come dipendenza nel `.PackageInfo.` della vostra app.
Queste routine NON controllano se *figlet* è disponibile.

Ci sono centinaia di caratteri figlet disponibili sul web. Non ho
intenzione di fare sottoprogrammi per tutti. Questa libreria
gestirà solo i caratteri inclusi nella distribuzione figlet di RenkuOS.

Tutti i sottoprogrammi di questa libreria usano gli stessi parametri:  
`FigletFontName(align, width, text$)`

- align: 0 - sinistra, 1 - centrato, 2 - destra
- Width	- Larghezza del Terminale; 0 usa 80. Usate `peek("screenwidth")`
o `system$("tput cols")` se non siete sicuri.
- text$	Il testo da stampare

Per usare questa libreria mettete questo comando presto nel vostro codice:  
`import stdlib_figlet`

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](../indice.html)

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

[Ritorno all'indice](../indice.html)

