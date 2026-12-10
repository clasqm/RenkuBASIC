# 4\. Boucles, conditions et sous-programmes

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](./index.html)

---------------------------------------------------------------


Ce chapitre traite les instructions qui décident de ce qui s'exécute ensuite :
les embranchements, les boucles, les sauts et les sous-programmes.

## Conditions

Une condition est une expression ordinaire. `true` vaut 1 et `false` vaut 0, et
les deux mots peuvent s'utiliser à la place des nombres :

```basic
ok = true
if (not ok) print "never"
```
`and`, `or` et `not` combinent des conditions. On peut écrire `!` pour `not`, et
les parenthèses rendent le groupement clair. `and` comme `or` cessent d'évaluer
dès que le résultat est connu (voir le
[chapitre 1](01-Introduction.html#expressions-et-conditions)).


|Mot-clé|Signification|
|---|---|
|`true` |1      |
|`false`|0      |
|`not`, `!`|négation |

```basic
a = 5
if (a > 0 and a < 10) print "single digit"
if (not (a > 10)) print "smaller than eleven"
```
## if

Il existe deux formes. La forme courte n'a pas de `then` et finit à la fin de la
ligne, donc une seule ligne peut être conditionnelle :

```basic
if (2 < 3) print "the short form"
```
La forme longue utilise `then` et doit se fermer avec `endif` (ou `fi`, ou
`end if`) :

```basic
a = 2
if (a = 1) then
    print "one"
elsif (a = 2)
    print "two"
else
    print "something else"
endif
```
`elsif` peut aussi s'écrire `elseif`, et chaque `elsif` peut porter un `then`
facultatif. La branche `else` est facultative. Un `else` ne peut pas être suivi
d'une condition ; utilisez `elsif` pour cela.

### if ... then sur une ligne

`then` peut être suivi d'instructions sur la même ligne ; dans ce cas `endif`
reste nécessaire si la construction doit occuper plusieurs lignes. Gardez les
deux formes séparées et la règle est simple : `then` plus un saut de ligne
demande `endif` ; sans `then`, la condition ne vaut que pour la ligne.

## switch

`switch` compare une expression avec une série de valeurs. Chaque branche
commence par `case`, et l'instruction entière finit par `end switch`. À la
différence de certains dialectes BASIC, une branche ne finit **pas** d'elle-même :
utilisez `break`, sinon le cas suivant s'exécute aussi.

```basic
n = 3
switch n
    case 1 : print "one" : break
    case 2 : print "two" : break
    default : print "many"
end switch
```
Plusieurs étiquettes `case` peuvent partager une branche. Une branche `default`
est facultative et prend tout ce qui n'a correspondu à aucun `case`.

```basic
switch n
    case 2 : case 3 : print "two or three" : break
    case 4 : print "four" : break
end switch
```
`case` compare des nombres avec des nombres et des chaînes avec des chaînes ;
l'expression du `switch` décide lequel des deux.

## Boucles

### for ... next

`for` fait compter une variable à travers un intervalle. `step` fixe
l'incrément, qui peut être négatif ; la valeur par défaut est 1. `next` peut
nommer la variable ou non.

```basic
for a = 1 to 5
    print a
next a
```
Les bornes et le pas sont évalués à nouveau à chaque passage, donc ils peuvent
dépendre de la variable de boucle.

```basic
for a = 10 to 1 step -3
    print a
next
```
### while ... wend

`while` vérifie sa condition avant chaque passage, donc le corps peut ne jamais
s'exécuter. `wend` peut s'écrire `end while`.

```basic
a = 1
while (a <= 3)
    print a
    a = a + 1
wend
```
### repeat ... until

`repeat` vérifie sa condition après chaque passage, donc le corps s'exécute au
moins une fois, et la boucle continue **jusqu'à** ce que la condition devienne
vraie.

```basic
a = 1
repeat
    print a
    a = a + 1
until (a > 3)
```
### do ... loop

`do` et `loop` forment une boucle sans fin ; sortez-en avec `break` ou `goto`.

```basic
a = 1
do
    print a
    a = a + 1
    if (a > 3) break
loop
```
### break et continue

`break` quitte la boucle ou le `switch` le plus interne. `continue` commence
tout de suite le passage suivant d'une boucle `for`, `while`, `repeat` ou `do` ;
la condition de boucle est vérifiée à nouveau pour `for` et `while`, mais pas
pour `repeat` et `do`.

```basic
for a = 1 to 6
    if (mod(a, 2) = 0) continue
    print a
next a
```
Affiche les nombres impairs `1 3 5`.

## Sauts

`goto` continue à une étiquette ou à un numéro de ligne ; `gosub` retient aussi
d'où il vient, et `return` y revient.

```basic
goto skip
print "never"
label skip
print "here"
print "before"
gosub hello
print "after"
end
label hello
print "inside"
return
```
Les étiquettes sont locales au programme ou à la bibliothèque où elles
apparaissent, donc deux bibliothèques peuvent utiliser le même nom d'étiquette.
`goto` peut quitter une boucle mais ne doit pas servir à quitter un
sous-programme.

`on goto` et `on gosub` choisissent une destination dans une liste par numéro. Un
numéro de 1 ou moins choisit la première destination ; un numéro au-delà de la fin
choisit la dernière, donc la première et la dernière entrée servent volontiers de
repli.

```basic
choice = 2
on choice goto first, second, first
label first
print "first"
end
label second
print "second"
```
## Sous-programmes

`sub` définit un sous-programme avec un nom, une liste de paramètres facultative,
un corps et `end sub`. Un nom finissant par `$` renvoie une chaîne ; tout autre
nom renvoie un nombre.

```basic
print twice(21)

sub twice(n)
    return n * 2
end sub
```
Un sous-programme peut être appelé avant que sa définition apparaisse, peut
utiliser `return` n'importe où, et `return` sans valeur donne 0 ou la chaîne
vide. Les arguments manquants valent 0 ou `""`.

```basic
print greet$("Renku")

sub greet$(name$)
    return "Hello, " + name$ + "!"
end sub
```
Les paramètres sont toujours locaux. Les autres variables sont globales sauf
déclaration contraire :

- `local` rend une variable locale à cet appel, partant de 0 ou de `""` à chaque
  fois ;
- `static` rend une variable locale au sous-programme mais garde sa valeur entre
  les appels ;
- les tableaux peuvent être déclarés locaux ou statiques sans `dim`.

```basic
count()
count()


sub count()
    static calls
    calls = calls + 1
    print calls
end sub
```
`numparams` (aussi écrit `numparam`) contient le nombre d'arguments réellement
passés, ce qui permet à un sous-programme de servir plusieurs formes d'appel :

```basic
print part$("123456789", 4)
print part$("123456789", 3, 7)

sub part$(a$, startpos, endpos)
    if (numparams = 2) return mid$(a$, startpos)
    return mid$(a$, startpos, endpos - startpos + 1)
end sub
```
`from` et `to` sont des mots réservés (voir le
[chapitre 16](16-Divers.html#mots-reserves)), et c'est pourquoi les paramètres
ci-dessus s'appellent `startpos` et `endpos`.

Un sous-programme et un tableau ne peuvent pas porter le même nom, parce que
`name(...)` est ambigu entre un appel et un élément.

## Bibliothèques et import

Une bibliothèque est un fichier `.yab` qui définit des sous-programmes et des
variables. `import` la charge ; le nom du fichier se donne sans `.yab`.

```basic
import mylib

print mylib.square(5)
```
Les sous-programmes marqués avec `export` sont aussi disponibles sans le préfixe
de la bibliothèque, les autres seulement avec :

```basic
export sub square(n)
    return n * n
end sub
```
`import` cherche dans le dossier courant, puis dans `libs` et `subs` en dessous,
puis dans le dossier des réglages de RenkuBASIC
(`/boot/home/config/settings/renkubasic`) ou dans le dossier donné avec
`\-librarypath` (voir le
[chapitre 1](01-Introduction.html#options-de-la-ligne-de-commande)).

## Terminer le programme

`end` arrête le programme. Si une fenêtre a été ouverte ou l'écran nettoyé,
l'interpréteur affiche `\---Program done, press RETURN---` et attend, pour qu'on
puisse lire la sortie. `exit` arrête tout de suite et peut porter un code de
sortie (voir le [chapitre 8](08-Interactions_avec_le_systeme.html#exit)).

## Interruptions

Ctrl-C arrête normalement le programme avec une erreur. `on interrupt continue`
ignore Ctrl-C jusqu'à la fin du programme ou jusqu'à ce que
`on interrupt break` rétablisse le comportement par défaut. L'utiliser autour
d'une mise à jour de fichier est une précaution raisonnable.

```basic
on interrupt continue
print "critical work"
on interrupt break
```

---------------------------------------------------------------

[Retour à l'index](./index.html)

