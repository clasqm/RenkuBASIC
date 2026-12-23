# Toilet-related subroutines

**Display text messages in fancy fonts**

These subroutines require the utility `toilet`. This is not part of the
default RenkuOS installation and must be installed with the command `pkgman install toilet`
or set as a dependency in your app's `.PackageInfo.`
These routines will NOT check for the availability of *toilet*.

There are a lot of toilet fonts available on the web. I have no
intention of making subroutines for all of them. This library will
only handle the fonts packaged with the RenkuOS distribution of `toilet`.
and then only the ones that work during testing (`smbraille.tlf`,
for example, always cuts off the last letter).

`Toilet` is supposed to be able to work with `figlet` fonts too. My experience
with that has been ... mixed.

All the subroutines in this library use the same parameters:  
`ToiletFontName(width, text$, effect$)`

- Width: Width of the Terminal, 0 defaults to 80. Use `peek("screenwidth")` or `system$("tput cols")` if you are unsure.
- text$: The text to print
- effects: ONE of the following
    - `""`: No effect
    - `"rainbow"`: add a rainbow colour effect
    - `"metal"`: add a metallic colour effect
    - `"flip"`: flip horizontally
    - `"flop"`: flip vertically
    - `"180"`: rotate 180 degrees
    - `"border"`: surround text with a border

Multiple effects are supposed to be possible. Don't even bother to try.

**Example**

```
#!  renkubasic
import stdlib_toilet: clear screen
ToiletAscii9(80, "Testing 123", ""): inkey$
ToiletAscii9(80, "Testing 123", "rainbow"): inkey$
ToiletAscii9(80, "Testing 123", "metal"): inkey$
ToiletAscii9(80, "Testing 123", "flip"): inkey$
ToiletAscii9(80, "Testing 123", "flop"): inkey$
ToiletAscii9(80, "Testing 123", "180"): inkey$
ToiletAscii9(80, "Testing 123", "border"): inkey$
```

![](imgs/toilet_effects.png)

To use this library put the following command early in your code:  
`import stdlib_toilet`

---------------------------------------------------------------

**Table of Contents**

{{TOC}}

[Return to Index](../index.html)

---------------------------------------------------------------

## ToiletAscii9()

```
   mm                   "      "     mmmm 
   ##    mmm    mmm   mmm    mmm    #"  "m
  #  #  #   "  #"  "    #      #    #m  m#
  #mm#   """m  #        #      #     """ #
 #    # "mmm"  "#mm"  mm#mm  mm#mm  "mmm" 
```

## ToiletAscii12()

```
    mm                            ##        ##       mmm      mmmmm   
   ####                           ""        ""      #"##     #""""##m 
   ####    mm#####m   m#####m   ####      ####        ##           ## 
  ##  ##   ##mmmm "  ##"    "     ##        ##        ##         m#"  
  ######    """"##m  ##           ##        ##        ##       m#"    
 m##  ##m  #mmmmm##  "##mmmm#  mmm##mmm  mmm##mmm  mmm##mmm  m##mmmmm 
 ""    ""   """"""     """""   """"""""  """"""""  """"""""  """""""" 
```

## ToiletBigAscii9()

```
                                                               
          #                                  #      #          
 #####.                 ##                                ###  
 #   :#                 ##                               #   #:
 #    # ###     ## #   :##:  :###:    ##:  ###    ###    #    #
 #   :#   #    #   #    ::   #: .#   #       #      #    #    #
 #####.   #    #   #   #..#  #:.    #.       #      #    #    #
 #   :#   #    #   #   #  #  .###:  #        #      #     ###:#
 #    #   #    #   #  :####:    :#  #.       #      #        :#
 #   :#   #    #   #   :  :  #. :#   #       #      #       :#.
 #####. #####   ##:#  #.  .# :###:    ##:  #####  #####  :###: 
                   #                                           
                  :#                                           
                :##.  
```

## ToiletBigAscii12()

```
                                                                                                    
              ##                                                ##        ##                        
 ######:      ##                 :##:                           ##        ##      .###     . ####:  
 #######      ##                  ##                            ##        ##      ####     #######: 
 ##   :##                        ####                                             #:##     #:.   ## 
 ##    ##   ####      :###:##    ####     :#####.     ####:   ####      ####        ##           ## 
 ##   :##   ####     .#######   :#  #:   ########   #######   ####      ####        ##          :#  
 #######.     ##     ###  ###    #::#    ##:  .:#   ##:  :#     ##        ##        ##          ##  
 #######.     ##     ##.  .##   ##  ##   ##### .   ##.          ##        ##        ##        .##:  
 ##   :##     ##     ##    ##   ######   .######:  ##           ##        ##        ##       .##:   
 ##    ##     ##     ##.  .##  .######.     .: ##  ##.          ##        ##        ##      :##:    
 ##   :##     ##     ###  ###  :##  ##:  #:.  :##   ##:  .#     ##        ##        ##     :##:     
 ########  ########  .#######  ###  ###  ########   #######  ########  ########  ########  ######## 
 ######    ########   :###:##  ##:  :##  . ####       ####:  ########  ########  ########  ######## 
                      #.  :##                                                                       
                      ######                                                                        
                      :####: 

```

## ToiletBigMono9()

```
 
 
 █████░               █▒  ▒█                       ███▓ 
 █   ▒█               ██  ██                      █▓  █▒
 █    █ ███     ██▓█  ██░░██  ███   █▒██▒   ███   █    █
 █   ▒█   █    █▓ ▓█  █▒▓▓▒█ █▓ ▓█  █▓ ▒█  █▓ ▓█  █    █
 █████░   █    █   █  █ ██ █ █   █  █   █  █   █  █▓  ▓█
 █   ▒█   █    █   █  █ █▓ █ █   █  █   █  █   █   ███▒█
 █    █   █    █   █  █    █ █   █  █   █  █   █      ▒█
 █   ▒█   █    █▓ ▓█  █    █ █▓ ▓█  █   █  █▓ ▓█  ▓  ▒█░
 █████░ █████   ██▒█  █    █  ███   █   █   ███   ▒███▒ 
                   █                                    
                ▓ ▒█                                    
                ▒██░ 
```

## ToiletBigMono12()

```

              ██                                                                          
 ██████▒      ██               ███  ███                                 ░███     ░▓████▒  
 ███████▓     ██               ███  ███                                 ████     ███████▒ 
 ██   ▒██                      ███▒▒███                                 █▒██     █▒░  ▓██ 
 ██    ██   ████      ▒███▒██  ███▓▓███   ░████░   ██░████    ░████░      ██           ██ 
 ██   ▒██   ████     ░███████  ██▓██▓██  ░██████░  ███████▓  ░██████░     ██          ▒█▓ 
 ███████░     ██     ███  ███  ██▒██▒██  ███  ███  ███  ▒██  ███  ███     ██          ██  
 ███████░     ██     ██░  ░██  ██░██░██  ██░  ░██  ██    ██  ██░  ░██     ██        ░██▒  
 ██   ▒██     ██     ██    ██  ██ ██ ██  ██    ██  ██    ██  ██    ██     ██       ░██▒   
 ██    ██     ██     ██░  ░██  ██    ██  ██░  ░██  ██    ██  ██░  ░██     ██      ▒██▒    
 ██   ▒██     ██     ███  ███  ██    ██  ███  ███  ██    ██  ███  ███     ██     ▒██▒     
 ████████  ████████  ░███████  ██    ██  ░██████░  ██    ██  ░██████░  ████████  ████████ 
 ██████▓   ████████   ▒███▒██  ██    ██   ░████░   ██    ██   ░████░   ████████  ████████ 
                      █░  ▒██                                                             
                      ██████▓                                                             
                      ▒████▒ 
```

## ToiletEmboss()

```
┏━┛┏┏ ┏━ ┏━┃┏━┛┏━┛
┏━┛┃┃┃┏━┃┃ ┃━━┃━━┃
━━┛┛┛┛━━ ━━┛━━┛━━┛
```

## ToiletEmboss2()

```
╔═╝╔╔ ╔═ ╔═║╔═╝╔═╝══║
╔═╝║║║╔═║║ ║══║══║╔═╝
══╝╝╝╝══ ══╝══╝══╝══╝
```

## ToiletFuture()

```
┏━╸╻ ╻╺┳╸╻ ╻┏━┓┏━╸
┣╸ ┃ ┃ ┃ ┃ ┃┣┳┛┣╸ 
╹  ┗━┛ ╹ ┗━┛╹┗╸┗━╸
```

## ToiletLetter()

```
L     EEEEE TTTTT TTTTT EEEEE RRRR  
L     E       T     T   E     R   R 
L     EEEE    T     T   EEEE  RRRR  
L     E       T     T   E     R  R  
LLLLL EEEEE   T     T   EEEEE R   R 
```

## ToiletMono9()

```
 ▄    ▄                       ▄▄▄▄ 
 ██  ██  ▄▄▄   ▄ ▄▄    ▄▄▄   █▀  ▀▄
 █ ██ █ █▀ ▀█  █▀  █  █▀ ▀█  █▄  ▄█
 █ ▀▀ █ █   █  █   █  █   █   ▀▀▀ █
 █    █ ▀█▄█▀  █   █  ▀█▄█▀  ▀▄▄▄▀ 
```

## ToiletMono12()

```
 ▄▄▄  ▄▄▄                                  ▄▄▄      ▄▄▄▄▄   
 ███  ███                                 █▀██     █▀▀▀▀██▄ 
 ████████   ▄████▄   ██▄████▄   ▄████▄      ██           ██ 
 ██ ██ ██  ██▀  ▀██  ██▀   ██  ██▀  ▀██     ██         ▄█▀  
 ██ ▀▀ ██  ██    ██  ██    ██  ██    ██     ██       ▄█▀    
 ██    ██  ▀██▄▄██▀  ██    ██  ▀██▄▄██▀  ▄▄▄██▄▄▄  ▄██▄▄▄▄▄ 
 ▀▀    ▀▀    ▀▀▀▀    ▀▀    ▀▀    ▀▀▀▀    ▀▀▀▀▀▀▀▀  ▀▀▀▀▀▀▀▀ 
```

## ToiletPagga()

```
░█▀█░█▀█░█▀▀░█▀▀░█▀█
░█▀▀░█▀█░█░█░█░█░█▀█
░▀░░░▀░▀░▀▀▀░▀▀▀░▀░▀
```

## ToiletSmallAscii9()

```
 mm         'T  'T   .,          '   '   mm 
]` `.mm  m,  ]   ]   ][  m,  m, .m  .m  ]`',
'bm ]]] ' ]  ]   ]   [] ] ' ]`'  ]   ]  ],.[
  '[]]] ."T  ]   ]   bd  "\ ]    ]   ]   "`[
'md`]]] 'mT  'm  'm ]  ['m/ 'b/ .dm .dm 'm/ 
```

## ToiletSmallAscii12()

```
 .m,           .m,  .m,    m              W    W   .m   mm, 
.P"T           'T[  'T[   ]W[             "    "   PW  ]""W,
]b   ]WbW, dWW, ][   ][   ]W[ .dWW, dWW, WW   WW    W     ][
 TWb ][W][ `md[ ][   ][   W W ]bm,`]P  `  W    W    W    .P 
   T[][W][.W"T[ ][   ][   WWW  ""W,][     W    W    W   .P  
]mmd`][W][]bmW[ ]bm  ]bm .W W,]mmd['Wmm[.mWm,.mWm,.mWm,.Wmm,
 ""` '`"'` ""'`  ""   "" '` '` """  '"" '"""`'"""`'"""`'"""`
```

## ToiletSmallMono9()

```
 ▄▄         ▝▜  ▝▜  ▗  ▖             ▄▄ 
▐▘ ▘▗▄▄  ▄▖  ▐   ▐  ▐▌▐▌ ▄▖ ▗▗▖  ▄▖ ▐▘▝▖
▝▙▄ ▐▐▐ ▝ ▐  ▐   ▐  ▐▐▌▌▐▘▜ ▐▘▐ ▐▘▜ ▐▖▗▌
  ▝▌▐▐▐ ▗▀▜  ▐   ▐  ▐▝▘▌▐ ▐ ▐ ▐ ▐ ▐  ▀▘▌
▝▄▟▘▐▐▐ ▝▄▜  ▝▄  ▝▄ ▐  ▌▝▙▛ ▐ ▐ ▝▙▛ ▝▄▞ 
```

## ToiletSmallMono12()

```
 ▗▄▖           ▗▄▖  ▗▄▖  ▗▄ ▄▖                ▗▄   ▄▄▖ 
▗▛▀▜           ▝▜▌  ▝▜▌  ▐█ █▌                ▛█  ▐▀▀█▖
▐▙   ▐█▙█▖ ▟██▖ ▐▌   ▐▌  ▐███▌ ▟█▙ ▐▙██▖ ▟█▙   █     ▐▌
 ▜█▙ ▐▌█▐▌ ▘▄▟▌ ▐▌   ▐▌  ▐▌█▐▌▐▛ ▜▌▐▛ ▐▌▐▛ ▜▌  █    ▗▛ 
   ▜▌▐▌█▐▌▗█▀▜▌ ▐▌   ▐▌  ▐▌▀▐▌▐▌ ▐▌▐▌ ▐▌▐▌ ▐▌  █   ▗▛  
▐▄▄▟▘▐▌█▐▌▐▙▄█▌ ▐▙▄  ▐▙▄ ▐▌ ▐▌▝█▄█▘▐▌ ▐▌▝█▄█▘▗▄█▄▖▗█▄▄▖
 ▀▀▘ ▝▘▀▝▘ ▀▀▝▘  ▀▀   ▀▀ ▝▘ ▝▘ ▝▀▘ ▝▘ ▝▘ ▝▀▘ ▝▀▀▀▘▝▀▀▀▘
```


---------------------------------------------------------------

[Return to Index](../index.html)


