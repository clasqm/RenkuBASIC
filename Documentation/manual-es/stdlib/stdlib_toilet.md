# Subrutinas relacionadas con toilet

**Muestran mensajes de texto en fuentes decorativas**

Estas subrutinas necesitan la utilidad `toilet`. No forma parte de la instalación
predeterminada de RenkuOS y se debe instalar con el comando `pkgman install toilet`
o fijar como dependencia en el `.PackageInfo.` de su aplicación.
Estas rutinas NO comprobarán si *toilet* está disponible.

Hay muchas fuentes de toilet disponibles en la web. No tengo intención de hacer
subrutinas para todas. Esta biblioteca solo manejará las fuentes que vienen con la
distribución de `toilet` de RenkuOS, y solo las que funcionan en las pruebas (por
ejemplo, `smbraille.tlf` siempre corta la última letra).

Se supone que `Toilet` también puede funcionar con fuentes de `figlet`. Mi
experiencia con eso ha sido... irregular.

Todas las subrutinas de esta biblioteca usan los mismos parámetros:  
`ToiletFontName(width, text$, effect$)`

- Width: ancho de la Terminal, 0 usa 80 por defecto. Use `peek("screenwidth")` o `system$("tput cols")` si no está seguro.
- text$: el texto a imprimir
- effects: UNO de los siguientes
    - `""`: sin efecto
    - `"rainbow"`: añade un efecto de color arcoíris
    - `"metal"`: añade un efecto de color metálico
    - `"flip"`: voltea horizontalmente
    - `"flop"`: voltea verticalmente
    - `"180"`: gira 180 grados
    - `"border"`: rodea el texto con un borde

Se supone que deberían ser posibles varios efectos. Ni siquiera lo intente.

**Ejemplo**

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

Para usar esta biblioteca, ponga el siguiente comando al principio de su código:  
`import stdlib_toilet`

---------------------------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](../index.html)

---------------------------------------------------------------

## ToiletAscii9()

   mm                   "      "     mmmm 
   ##    mmm    mmm   mmm    mmm    #"  "m
  #  #  #   "  #"  "    #      #    #m  m#
  #mm#   """m  #        #      #     """ #
 #    # "mmm"  "#mm"  mm#mm  mm#mm  "mmm" 

## ToiletAscii12()

    mm                            ##        ##       mmm      mmmmm   
   ####                           ""        ""      #"##     #""""##m 
   ####    mm#####m   m#####m   ####      ####        ##           ## 
  ##  ##   ##mmmm "  ##"    "     ##        ##        ##         m#"  
  ######    """"##m  ##           ##        ##        ##       m#"    
 m##  ##m  #mmmmm##  "##mmmm#  mmm##mmm  mmm##mmm  mmm##mmm  m##mmmmm 
 ""    ""   """"""     """""   """"""""  """"""""  """"""""  """""""" 

## ToiletBigAscii9()

                                                               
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

## ToiletBigAscii12()

                                                                                                    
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


## ToiletBigMono9()

 
 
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

## ToiletBigMono12()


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

## ToiletEmboss()

┏━┛┏┏ ┏━ ┏━┃┏━┛┏━┛
┏━┛┃┃┃┏━┃┃ ┃━━┃━━┃
━━┛┛┛┛━━ ━━┛━━┛━━┛

## ToiletEmboss2()

╔═╝╔╔ ╔═ ╔═║╔═╝╔═╝══║
╔═╝║║║╔═║║ ║══║══║╔═╝
══╝╝╝╝══ ══╝══╝══╝══╝

## ToiletFuture()

┏━╸╻ ╻╺┳╸╻ ╻┏━┓┏━╸
┣╸ ┃ ┃ ┃ ┃ ┃┣┳┛┣╸ 
╹  ┗━┛ ╹ ┗━┛╹┗╸┗━╸

## ToiletLetter()

L     EEEEE TTTTT TTTTT EEEEE RRRR  
L     E       T     T   E     R   R 
L     EEEE    T     T   EEEE  RRRR  
L     E       T     T   E     R  R  
LLLLL EEEEE   T     T   EEEEE R   R 

## ToiletMono9()

 ▄    ▄                       ▄▄▄▄ 
 ██  ██  ▄▄▄   ▄ ▄▄    ▄▄▄   █▀  ▀▄
 █ ██ █ █▀ ▀█  █▀  █  █▀ ▀█  █▄  ▄█
 █ ▀▀ █ █   █  █   █  █   █   ▀▀▀ █
 █    █ ▀█▄█▀  █   █  ▀█▄█▀  ▀▄▄▄▀ 

## ToiletMono12()

 ▄▄▄  ▄▄▄                                  ▄▄▄      ▄▄▄▄▄   
 ███  ███                                 █▀██     █▀▀▀▀██▄ 
 ████████   ▄████▄   ██▄████▄   ▄████▄      ██           ██ 
 ██ ██ ██  ██▀  ▀██  ██▀   ██  ██▀  ▀██     ██         ▄█▀  
 ██ ▀▀ ██  ██    ██  ██    ██  ██    ██     ██       ▄█▀    
 ██    ██  ▀██▄▄██▀  ██    ██  ▀██▄▄██▀  ▄▄▄██▄▄▄  ▄██▄▄▄▄▄ 
 ▀▀    ▀▀    ▀▀▀▀    ▀▀    ▀▀    ▀▀▀▀    ▀▀▀▀▀▀▀▀  ▀▀▀▀▀▀▀▀ 

## ToiletPagga()

░█▀█░█▀█░█▀▀░█▀▀░█▀█
░█▀▀░█▀█░█░█░█░█░█▀█
░▀░░░▀░▀░▀▀▀░▀▀▀░▀░▀

## ToiletSmallAscii9()

 mm         'T  'T   .,          '   '   mm 
]` `.mm  m,  ]   ]   ][  m,  m, .m  .m  ]`',
'bm ]]] ' ]  ]   ]   [] ] ' ]`'  ]   ]  ],.[
  '[]]] ."T  ]   ]   bd  "\ ]    ]   ]   "`[
'md`]]] 'mT  'm  'm ]  ['m/ 'b/ .dm .dm 'm/ 

## ToiletSmallAscii12()

 .m,           .m,  .m,    m              W    W   .m   mm, 
.P"T           'T[  'T[   ]W[             "    "   PW  ]""W,
]b   ]WbW, dWW, ][   ][   ]W[ .dWW, dWW, WW   WW    W     ][
 TWb ][W][ `md[ ][   ][   W W ]bm,`]P  `  W    W    W    .P 
   T[][W][.W"T[ ][   ][   WWW  ""W,][     W    W    W   .P  
]mmd`][W][]bmW[ ]bm  ]bm .W W,]mmd['Wmm[.mWm,.mWm,.mWm,.Wmm,
 ""` '`"'` ""'`  ""   "" '` '` """  '"" '"""`'"""`'"""`'"""`

## ToiletSmallMono9()

 ▄▄         ▝▜  ▝▜  ▗  ▖             ▄▄ 
▐▘ ▘▗▄▄  ▄▖  ▐   ▐  ▐▌▐▌ ▄▖ ▗▗▖  ▄▖ ▐▘▝▖
▝▙▄ ▐▐▐ ▝ ▐  ▐   ▐  ▐▐▌▌▐▘▜ ▐▘▐ ▐▘▜ ▐▖▗▌
  ▝▌▐▐▐ ▗▀▜  ▐   ▐  ▐▝▘▌▐ ▐ ▐ ▐ ▐ ▐  ▀▘▌
▝▄▟▘▐▐▐ ▝▄▜  ▝▄  ▝▄ ▐  ▌▝▙▛ ▐ ▐ ▝▙▛ ▝▄▞ 

## ToiletSmallMono12()

 ▗▄▖           ▗▄▖  ▗▄▖  ▗▄ ▄▖                ▗▄   ▄▄▖ 
▗▛▀▜           ▝▜▌  ▝▜▌  ▐█ █▌                ▛█  ▐▀▀█▖
▐▙   ▐█▙█▖ ▟██▖ ▐▌   ▐▌  ▐███▌ ▟█▙ ▐▙██▖ ▟█▙   █     ▐▌
 ▜█▙ ▐▌█▐▌ ▘▄▟▌ ▐▌   ▐▌  ▐▌█▐▌▐▛ ▜▌▐▛ ▐▌▐▛ ▜▌  █    ▗▛ 
   ▜▌▐▌█▐▌▗█▀▜▌ ▐▌   ▐▌  ▐▌▀▐▌▐▌ ▐▌▐▌ ▐▌▐▌ ▐▌  █   ▗▛  
▐▄▄▟▘▐▌█▐▌▐▙▄█▌ ▐▙▄  ▐▙▄ ▐▌ ▐▌▝█▄█▘▐▌ ▐▌▝█▄█▘▗▄█▄▖▗█▄▄▖
 ▀▀▘ ▝▘▀▝▘ ▀▀▝▘  ▀▀   ▀▀ ▝▘ ▝▘ ▝▀▘ ▝▘ ▝▘ ▝▀▘ ▝▀▀▀▘▝▀▀▀▘


---------------------------------------------------------------

[Volver al índice](../index.html)

