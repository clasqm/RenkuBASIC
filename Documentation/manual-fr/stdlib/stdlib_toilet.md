# Sous-programmes pour toilet

**Affichent des messages de texte avec des polices ornées**

Ces routines demandent l'utilitaire `toilet`. Il ne fait pas partie de
l'installation par défaut de RenkuOS et doit être installé avec la commande `pkgman install toilet`
ou déclaré comme dépendance dans le `.PackageInfo.` de votre application.
Ces routines ne vérifient PAS que *toilet* est disponible.

Il y a beaucoup de polices toilet disponibles sur le web. Je n'ai pas
l'intention d'en faire des sous-programmes pour toutes. Cette bibliothèque ne
gérera que les polices fournies avec la distribution `toilet` de RenkuOS,
et seulement celles qui fonctionnent pendant les essais (`smbraille.tlf`,
par exemple, coupe toujours la dernière lettre).

`Toilet` est censé savoir utiliser aussi les polices `figlet`. Mon expérience
dans ce domaine a été ... mitigée.

Tous les sous-programmes de cette bibliothèque utilisent les mêmes paramètres :  
`ToiletFontName(width, text$, effect$)`

- Width : Largeur du Terminal ; 0 utilise 80. Utilisez `peek("screenwidth")` ou `system$("tput cols")` si vous n'êtes pas sûr.
- text$ : Le texte à afficher
- effects : UN seul des suivants
    - `""` : Aucun effet
    - `"rainbow"` : ajoute un effet arc-en-ciel
    - `"metal"` : ajoute un effet métallique
    - `"flip"` : retourne horizontalement
    - `"flop"` : retourne verticalement
    - `"180"` : pivote de 180 degrés
    - `"border"` : entoure le texte d'une bordure

Plusieurs effets devraient être possibles ensemble. N'essayez même pas.

**Exemple**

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

Pour utiliser cette bibliothèque, mettez cette commande tôt dans votre code :  
`import stdlib_toilet`

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](../index.html)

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

[Retour à l'index](../index.html)

