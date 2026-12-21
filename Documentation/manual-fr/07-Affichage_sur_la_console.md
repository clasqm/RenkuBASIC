# 7\. Affichage sur la console et saisie

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](./index.html)

---------------------------------------------------------------


Tout ce chapitre se passe dans la fenêtre du Terminal où le programme a été
lancé. Les commandes d'écran à la fin du chapitre demandent une compilation avec
le support ncurses, que le paquet RenkuBASIC a.

## print

`print` écrit ses arguments à l'écran puis commence une nouvelle ligne. Les
éléments séparés par des virgules sont écrits avec une tabulation entre eux ; les
éléments peuvent être des nombres ou des chaînes.

```basic
name$ = "Renku"
print "Hello, ", name$, " version ", 1.8
```
Un point-virgule final supprime le saut de ligne, donc le `print` suivant
continue sur la même ligne :

```basic
print "Hello ";
print "world!"
```
Une virgule finale laisse au contraire la sortie à une tabulation :

```basic
print 1, 2,
print 3
```
`print` sans argument écrit une ligne vide. La même instruction écrit dans un
fichier quand un numéro de fichier avec `\#` la suit, comme le montre le
[chapitre 6](06-Gestion_des_fichiers.html), qui traite `print #`.

## print using

`print value using format$` affiche un nombre dans un format décrit au
[chapitre 3](03-Chaines.html#str). `using` équivaut exactement à mettre le nombre
en forme avec `str$()` :

```basic
for i = 1 to 3
    print sqrt(i) using "##.###"
next i
```
Un deuxième argument remplace le point décimal et le séparateur des milliers,
pour les langues qui écrivent `3,141.59` comme `3.141,59` :

```basic
print 3141.59 using("##,###.##", ".,")
```
## input

`input` demande une valeur à l'utilisateur. Son premier argument peut être une
chaîne d'invite ; la valeur est mise dans la variable qui suit. Sans invite, un
`?` est affiché.

```basic
input "Your name: ", name$
print "Hello, ", name$
```
`input` découpe ce qui est tapé aux espaces blancs, donc lire deux variables
prend deux mots d'une ligne :

```basic
input "Two numbers: ", a, b
print a + b
```
La lecture depuis un fichier marche de la même façon avec un numéro de fichier
après `\#` ; voir le [chapitre 6](06-Gestion_des_fichiers.html), qui traite
`input #`.

## line input

`line input` lit une ligne entière, espaces compris, et retire le saut de ligne
final. C'est la bonne commande pour les noms, les phrases et les lignes de
fichier.

```basic
line input "Say something: ", text$
print len(text$), " characters"
```
## L'écran : clear screen

Les commandes d'écran avancées demandent d'abord un écran nettoyé. `clear screen`
efface le terminal et met RenkuBASIC en mode plein écran, dans lequel le curseur
peut se placer n'importe où. `cls` est un synonyme de `clear screen`. Voyez-la
comme l'équivalent de `tput init` dans un script bash : les deux servent à
activer `ncurses`.

```basic
clear screen
print "The screen is now ours."
```
Après un programme qui a nettoyé l'écran, l'interpréteur affiche
`\---Program done, press RETURN---` et attend, pour qu'on puisse lire la sortie
(voir `end` au [chapitre 4](04-Boucles_et_conditions.html#terminer-le-programme)).

## print at

`print at(x, y)` affiche à une position de l'écran nettoyé, en comptant de 0, 0
dans le coin en haut à gauche. On peut écrire `@` pour `at`. Les positions
au-delà de l'écran sont ramenées à son bord. `peek("screenwidth")` et
`peek("screenheight")` donnent la taille du terminal.

```basic
clear screen
w = peek("screenwidth") - 1
h = peek("screenheight") - 1
print at(w/2, h/2) "middle"
```
La position peut se combiner avec les couleurs ; l'ordre est d'abord `color`,
puis `at`.

## print color

`print color(fore$)` ou `print color(fore$, back$)` change les couleurs du texte
pour cet affichage. Les noms sont `black`, `white`, `red`, `blue`, `green`,
`yellow`, `cyan` et `magenta`, et peuvent s'abréger en trois lettres. `colour`
est une graphie acceptée. Les couleurs demandent `clear screen`.

```basic
clear screen
print color("red") "red text"
print color("black", "yellow") "black on yellow"
```
## print reverse

`print reverse` échange le premier plan et le fond pour cet affichage, ce qui
fait ressortir le texte. Cela demande `clear screen`.

```basic
clear screen
print "normal, "
print reverse "reversed"
```
## inkey$

`inkey$` attend une touche et renvoie la touche sous forme de chaîne. Avec un
argument, elle attend au plus ce nombre de secondes et renvoie `""` si rien n'a
été pressé. `inkey$` demande `clear screen`.

Les touches ordinaires se renvoient elles-mêmes ; les touches de fonction
renvoient `f1` à `f24`, et les touches spéciales renvoient `enter`, `backspace`,
`del`, `esc`, `tab`, `up`, `down`, `left`, `right`, `home`, `end`, `ins`,
`scrnup` et `scrndown`. La souris dans une fenêtre graphique est décrite au
[chapitre 10](10-Fenetres.html#mouse).

```basic
clear screen
print "Press a key, or wait three seconds."
k$ = inkey$(3)
print "You pressed: ", k$
```
## getscreen$() et putscreen

`getscreen$(x1, y1, x2, y2)` copie un rectangle de l'écran dans une chaîne, et
`putscreen s$, x, y` redessine cette chaîne à une position. Les deux demandent
`clear screen`.

```basic
clear screen
print "Hello"
s$ = getscreen$(0, 0, 5, 1)
putscreen s$, 10, 5
```
## peek et le terminal

`peek("screenwidth")` et `peek("screenheight")` renvoient la taille du terminal
en caractères. Leur pendant `peek$()` et les autres cibles de `peek` sont décrits
au [chapitre 8](08-Interactions_avec_le_systeme.html#peek).

---------------------------------------------------------------

[Retour à l'index](./index.html)

