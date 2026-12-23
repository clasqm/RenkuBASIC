# Figlet-related subroutines

**Display text messages in fancy fonts.**

These subroutines require the utility *figlet*. This is not part of the
default RenkuOS installation and must be installed with the command
`pkgman install figlet`
or set as a dependency in your app's `.PackageInfo.`
These routines will NOT check for the availability of *figlet*.

There are hundreds of figlet fonts available on the web. I have no
intention of making subroutines for all of them. This library will
only handle the fonts packaged with the RenkuOS distribution of figlet.

All the subroutines in this library use the same parameters:  
`FigletFontName(align, width, text$)`

- align: 0 - left, 1 - centred, 2 - right
- Width	- Width of the Terminal, 0 defaults to 80. Use `peek("screenwidth")`
or `system$("tput cols")` if you are unsure.
- text$	The text to print

To use this library put the following command early in your code:  
`import stdlib_figlet`

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](../index.html)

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

[Return to Index](../index.html)


