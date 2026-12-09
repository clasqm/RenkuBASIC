# Sous-programmes pour les couleurs

**Des sous-programmes qui gèrent le texte et les couleurs au-delà de ce que `RenkuBASIC` sait faire facilement.**

Pour utiliser cette bibliothèque, mettez cette commande tôt dans votre code :  
`import stdlib_color`

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](../index.html)

---------------------------------------------------------------

## Bold()

Active et désactive le gras

**Usage** : `Bold(mode)`

+ `mode` : 1 pour activer, 0 (ou omis) pour désactiver

**ATTENTION** : Le texte en gras n'est pas actif par défaut dans les réglages du Terminal de RenkuOS.

## ClearToBlack()

Nettoie l'écran en le rendant noir - notez que les écritures suivantes seront dans les couleurs par défaut de ce terminal, sauf si vous prenez soin d'utiliser des instructions PRINT COLOR précises.

**Usage** : `ClearToBlack()`

## ClearToWhite()

Nettoie l'écran en le rendant blanc - notez que les écritures suivantes seront dans les couleurs par défaut de ce terminal, sauf si vous prenez soin d'utiliser des instructions PRINT COLOR précises.

**Usage** : `ClearToWhite()`

## Inverse()

Active et désactive le mode inverse  
(même effet que `PRINT REVERSE`, mais l'appeler `reverse` serait chercher des ennuis)

**Usage** : `Inverse(mode)`

+ `mode` : 1 pour activer, 0 (ou omis) pour désactiver

## Underline()

Active et désactive le soulignement

**Usage** : `Underline(mode)`

+ `mode` : 1 pour activer, 0 (ou omis) pour désactiver


---------------------------------------------------------------

[Retour à l'index](../index.html)

