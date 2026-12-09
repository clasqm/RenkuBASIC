# Sottoprogrammi per toilet

**Mostrano messaggi di testo con caratteri elaborati**

Queste routine richiedono l'utilità `toilet`. Non fa parte dell'installazione
predefinita di RenkuOS e va installata con il comando `pkgman install toilet`
oppure impostata come dipendenza nel `.PackageInfo.` della vostra app.
Queste routine NON controllano se *toilet* è disponibile.

Ci sono molti caratteri toilet disponibili sul web. Non ho
intenzione di fare sottoprogrammi per tutti. Questa libreria
gestirà solo i caratteri inclusi nella distribuzione `toilet` di RenkuOS,
e solo quelli che funzionano durante i test (`smbraille.tlf`,
per esempio, taglia sempre l'ultima lettera).

`Toilet` dovrebbe saper usare anche i caratteri `figlet`. La mia esperienza
in merito è stata ... mista.

Tutti i sottoprogrammi di questa libreria usano gli stessi parametri:  
`ToiletFontName(width, text$, effect$)`

- Width: Larghezza del Terminale; 0 usa 80. Usate `peek("screenwidth")` o `system$("tput cols")` se non siete sicuri.
- text$: Il testo da stampare
- effects: UNO dei seguenti
    - `""`: Nessun effetto
    - `"rainbow"`: aggiunge un effetto arcobaleno
    - `"metal"`: aggiunge un effetto metallico
    - `"flip"`: ribalta in orizzontale
    - `"flop"`: ribalta in verticale
    - `"180"`: ruota di 180 gradi
    - `"border"`: circonda il testo con un bordo

Dovrebbero essere possibili più effetti insieme. Non provateci nemmeno.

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

Per usare questa libreria mettete questo comando presto nel vostro codice:  
`import stdlib_toilet`

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](../indice.html)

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

[Ritorno all'indice](../indice.html)

