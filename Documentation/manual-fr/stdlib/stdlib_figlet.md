# Sous-programmes pour figlet

**Affichent des messages de texte avec des polices ornées.**

Ces routines demandent l'utilitaire *figlet*. Il ne fait pas partie de
l'installation par défaut de RenkuOS et doit être installé avec la commande
`pkgman install figlet`
ou déclaré comme dépendance dans le `.PackageInfo.` de votre application.
Ces routines ne vérifient PAS que *figlet* est disponible.

Il y a des centaines de polices figlet disponibles sur le web. Je n'ai pas
l'intention de faire des sous-programmes pour toutes. Cette bibliothèque ne
gérera que les polices fournies avec la distribution figlet de RenkuOS.

Tous les sous-programmes de cette bibliothèque utilisent les mêmes paramètres :  
`FigletFontName(align, width, text$)`

- align : 0 - gauche, 1 - centré, 2 - droite
- Width	- Largeur du Terminal ; 0 utilise 80. Utilisez `peek("screenwidth")`
ou `system$("tput cols")` si vous n'êtes pas sûr.
- text$	Le texte à afficher

Pour utiliser cette bibliothèque, mettez cette commande tôt dans votre code :  
`import stdlib_figlet`

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](../index.html)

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

[Retour à l'index](../index.html)

