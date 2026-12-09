# Figlet-Unterprogramme

**Zeigen Textmeldungen in verzierte Schriften.**

Diese Unterprogramme brauchen das Dienstprogramm *figlet*. Es ist nicht Teil der
Standardinstallation von RenkuOS und muss mit dem Befehl
`pkgman install figlet` installiert oder als Abhängigkeit im `.PackageInfo.`
Ihrer Anwendung angegeben werden.
Diese Routinen prüfen NICHT, ob *figlet* verfügbar ist.

Im Web gibt es Hunderte figlet-Schriften. Ich habe nicht vor, für alle
Unterprogramme zu machen. Diese Bibliothek behandelt nur die Schriften, die mit
der figlet-Ausgabe von RenkuOS geliefert werden.

Alle Unterprogramme dieser Bibliothek verwenden dieselben Parameter:  
`FigletFontName(align, width, text$)`

- align: 0 - links, 1 - zentriert, 2 - rechts
- Width	- Breite des Terminals, 0 bedeutet 80. Verwenden Sie `peek("screenwidth")`
oder `system$("tput cols")`, wenn Sie nicht sicher sind.
- text$	Der Text, der ausgegeben wird

Für diese Bibliothek setzen Sie diesen Befehl früh in Ihren Code:  
`import stdlib_figlet`

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](../index.html)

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

[Zurück zum Inhalt](../index.html)

