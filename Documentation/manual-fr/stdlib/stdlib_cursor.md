# Sous-programmes pour le curseur

**Gèrent le curseur.**

Ces routines demandent l'utilitaire *tput*. Il fait partie du paquet `ncurses` et
devrait déjà être présent dans une installation RenkuOS par défaut.

Bien sûr, vous pouvez le faire avec PRINT AT. C'est plus facile ainsi. Gardez en
tête que `tput` commence à compter à 0,0 dans le coin en haut à gauche.

Pour utiliser cette bibliothèque, mettez ces commandes tôt dans votre code :

`import stdlib_core`  
`import stdlib_cursor`

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](../index.html)

---------------------------------------------------------------

## CursorBottom()

Déplace le curseur en bas à gauche

**Usage** : `CursorBottom()`

## CursorDown()

Déplace le curseur vers le bas de x lignes

**Usage** : `CursorDown(rows)`
## CursorDownOne()

Déplace le curseur vers le bas de 1 ligne

**Usage** : `CursorDownOne()`

## CursorHide()

Cache le curseur

**Usage** : `CursorHide()`

## CursorHome()

Déplace le curseur en haut à gauche (0,0)

**Usage** : `CursorHome()`

## CursorLeft()

Déplace le curseur vers la gauche de x colonnes

**Usage** : `CursorLeft(columns)`

## CursorLeftOne()

Déplace le curseur vers la gauche de 1 colonne

**Usage** : `CursorLeftOne()`

## CursorRestore()

Rétablit la position du curseur. Utile seulement après un `CursorSave()`

Notez que la position est gardée à UN seul endroit, donc si des programmes
concurrents l'utilisent, les résultats sont imprévisibles

**Usage** : `CursorRestore()`

## CursorRight()

Déplace le curseur vers la droite de x colonnes

**Usage** : `CursorRight(columns)`

## CursorRightOne()

Déplace le curseur vers la droite de 1 colonne

**Usage** : `CursorRightOne()`

## CursorSave()

Garde la position du curseur. Ensuite, utilisez `CursorRestore` pour la remettre.

Notez que la position est gardée à UN seul endroit, donc si des programmes
concurrents l'utilisent, les résultats sont imprévisibles

**Usage** : `CursorSave()`

## CursorShow()

Montre le curseur.

**Usage** : `CursorShow()`

## CursorToColZero()

Déplace le curseur à la colonne zéro (tout à gauche)

**Usage :** `CursorToColZero()`

## CursorToLineZero()

Déplace le curseur à la ligne zéro (tout en haut)

**Usage :** `CursorToLineZero()`

## CursorToMiddle()

Déplace le curseur au centre du Terminal

**Usage** : `CursorToMiddle()`

## CursorTop()

Un synonyme de `CursorHome()`

Déplace le curseur en haut à gauche (0,0)

**Usage** : `CursorTop()`

## CursorToXY()

Déplace le curseur à la position x, y (colonne, ligne)

Notez que c'est la séquence correcte, même si d'autres BASIC, et même tput
lui-même, insistent sur (ligne, colonne).

**Usage** : `CursorToXY(col, row)`

## CursorUp()

Déplace le curseur vers le haut de x lignes

**Usage** : `CursorUp(rows)`
## CursorUpOne()

Déplace le curseur vers le haut de 1 ligne

**Usage** : `CursorUpOne()`


---------------------------------------------------------------

[Retour à l'index](../index.html)

