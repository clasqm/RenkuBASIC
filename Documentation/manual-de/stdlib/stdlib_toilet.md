# Toilet-Unterprogramme

**Zeigen Textmeldungen in verzierte Schriften**

Diese Unterprogramme brauchen das Dienstprogramm `toilet`. Es ist nicht Teil der
Standardinstallation von RenkuOS und muss mit dem Befehl `pkgman install toilet`
installiert oder als Abhängigkeit im `.PackageInfo.` Ihrer Anwendung angegeben
werden.
Diese Routinen prüfen NICHT, ob *toilet* verfügbar ist.

Im Web gibt es viele toilet-Schriften. Ich habe nicht vor, für alle
Unterprogramme zu machen. Diese Bibliothek behandelt nur die Schriften, die mit
der `toilet`-Ausgabe von RenkuOS geliefert werden, und davon nur die, die beim
Testen funktionieren (`smbraille.tlf` zum Beispiel schneidet immer den letzten
Buchstaben ab).

`Toilet` soll auch mit `figlet`-Schriften arbeiten können. Meine Erfahrung damit
war ... gemischt.

Alle Unterprogramme dieser Bibliothek verwenden dieselben Parameter:  
`ToiletFontName(width, text$, effect$)`

- Width: Breite des Terminals, 0 bedeutet 80. Verwenden Sie `peek("screenwidth")` oder `system$("tput cols")`, wenn Sie nicht sicher sind.
- text$: Der Text, der ausgegeben wird
- effects: EINES der folgenden
    - `""`: kein Effekt
    - `"rainbow"`: fügt einen Regenbogenfarbeffekt hinzu
    - `"metal"`: fügt einen metallischen Farbeffekt hinzu
    - `"flip"`: spiegelt waagerecht
    - `"flop"`: spiegelt senkrecht
    - `"180"`: dreht um 180 Grad
    - `"border"`: umgibt den Text mit einem Rahmen

Mehrere Effekte sollen zusammen möglich sein. Versuchen Sie es gar nicht erst.

**Beispiel**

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

Für diese Bibliothek setzen Sie diesen Befehl früh in Ihren Code:  
`import stdlib_toilet`

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](../index.html)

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

[Zurück zum Inhalt](../index.html)

