# 2\. Nombres

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](./index.html)

---------------------------------------------------------------


RenkuBASIC n'a qu'un seul type de variable numérique : une valeur à virgule
flottante en double précision (ce que cela veut dire, vous pouvez le chercher
dans un manuel du C. Disons simplement que c'est plus que suffisant pour nos
besoins). L'arithmétique entière, les fractions, la trigonométrie et les
opérations sur les bits travaillent tous sur les mêmes valeurs ; les fonctions
qui ont besoin d'un entier (les fonctions sur les bits, par exemple) convertissent
leur argument en silence.

La conséquence, c'est qu'il n'y a guère d'intérêt à forcer vos nombres au format
entier : votre programme n'économisera ni mémoire ni temps. Si vous avez
l'habitude d'indiquer les variables entières avec le symbole %, vous pouvez le
faire, mais ce sera juste un petit rappel pour vous. Une division distraite peut
retirer la partie entière de votre variable tout en laissant le %.

## Opérateurs arithmétiques


|Opérateur|Signification              |Exemple        |
|---|---|---|
|`\+`   |addition             |`print 2 + 3`  |
|`\-`   |soustraction, négation|`print 5 - 2, -7`|
|`*`    |multiplication       |`print 3 * 4`  |
|`/`     |division             |`print 7 / 2`  |
|`^` ou `**`|élévation à une puissance       |`print 2 ^ 10` |

`/` produit toujours une fraction : `7/2` vaut 3.5, pas 3. Utilisez `int()` ou
`floor()` pour obtenir un nombre entier.

```basic
print 2 + 3, 10 - 4, 6 * 7, 7 / 2, 2 ^ 8
```
Le résultat est `5 6 42 3.5 256`.

L'élévation à une puissance ne donne un résultat que si ce résultat est un
nombre réel : la puissance d'un nombre négatif avec un exposant fractionnaire
n'est pas calculée. Les exposants fractionnaires servent à prendre des racines,
donc `x ^ 0.5` est la racine carrée de `x` :

```basic
print 9 ^ 0.5, 27 ^ (1/3)
```
La priorité habituelle s'applique : d'abord la puissance, puis la négation, puis
`*` et `/`, puis `\+` et `\-` ; les parenthèses la changent.

```basic
print 2 + 3 * 4, (2 + 3) * 4
```
## Opérateurs de comparaison

Les comparaisons donnent 1 quand elles sont vraies et 0 quand elles sont fausses,
et peuvent s'utiliser partout où un nombre peut s'utiliser.


|Opérateur    |Signification                                                        |
|---|---|
|`=`         |égal (dans une expression ; `=` au début d'une instruction affecte)|
|`<>`        |différent                                                      |
|`<`, `>`, `<=`, `>=`|plus petit, plus grand, plus petit ou égal, plus grand ou égal                 |

```basic
print 2 = 2, 2 <> 2, 3 < 4, 3 >= 4
```
Ceci affiche `1 0 1 0`.

## Opérateurs logiques

`and`, `or` et `not` travaillent sur des conditions. `and` et `or` utilisent des
raccourcis logiques : l'évaluation s'arrête dès que la réponse est connue.

```basic
a = 0
if (a <> 0 and 10 / a > 2) print "impossible"
print "no division by zero happened"
```
RenkuBASIC reconnaît le vieux mot-clé `let` : `a = 0` et `let a = 0` ont la même
fonction. Mais cela fait terriblement vieux jeu aujourd'hui.

En outre, nous aimons tous le code propre et organisé, mais RenkuBASIC ne se
soucie pas des espaces autour du symbole =. Les programmeurs Bash poussent un
énorme soupir de soulagement.

**Constantes**

### pi

La constante 3.14159265359. C'est une constante, pas une fonction : écrivez `pi`,
pas `pi()`, et ne lui affectez pas de valeur.

```basic
print "The sine of 30 degrees is ", sin(30 * pi / 180)
```
### euler

La constante 2.71828182864, la base du logarithme naturel.

```basic
print euler
```
## Arrondis et nombres entiers

### abs()

`y = abs(x)` renvoie la valeur absolue de `x`.

```basic
print abs(-2), abs(2)
```
Affiche `2 2`.

### sig()

`y = sig(x)` renvoie 1, -1 ou 0, selon le signe de `x`.

```basic
print sig(-3), sig(0), sig(3)
```
### int()

`y = int(x)` renvoie la partie entière de `x`, en écartant la fraction et en
arrondissant vers zéro, donc `int(-2.5)` vaut -2.

```basic
print int(2.5), int(-2.3)
```
### frac()

`y = frac(x)` renvoie la partie fractionnaire de `x`, c'est-à-dire `x - int(x)`.

```basic
for a = 1 to 3
    print frac(sqr(a))
next a
```
### floor()

`y = floor(x)` renvoie le plus grand entier qui n'est pas supérieur à `x`. Pour
les nombres négatifs, cela diffère de `int()` : `floor(-1.5)` vaut -2.

```basic
print int(-1.5), floor(-1.5)
```
Affiche `\-1 -2`.

### ceil()

`y = ceil(x)` renvoie le plus petit entier qui n'est pas inférieur à `x`.

```basic
print ceil(1.5), ceil(2)
```
Affiche `2 2`.

### round()

`y = round(x)` renvoie l'entier le plus proche, les moitiés étant arrondies en
s'éloignant de zéro, donc `round(2.5)` vaut 3 et `round(-2.5)` vaut -3.

```basic
print round(2.3), round(2.5), round(-2.5)
```
## Puissances et racines

### sqr()

`y = sqr(x)` renvoie le carré de `x`, la même chose que `x ^ 2`.

```basic
for a = 1 to 3
    print a, sqr(a)
next a
```
### sqrt()

`y = sqrt(x)` renvoie la racine carrée de `x`, la même chose que `x ^ 0.5`.

```basic
for a = 1 to 3
    print a, sqrt(a)
next a
```
## Trigonométrie

Toutes les fonctions trigonométriques prennent et renvoient des radians, pas des
degrés. Multipliez par `pi / 180` pour convertir des degrés en radians.

### sin() et cos()

`y = sin(angle)` et `y = cos(angle)` renvoient le sinus et le cosinus d'un angle
en radians.

```basic
for d = 0 to 90 step 30
    print d, sin(d * pi / 180), cos(d * pi / 180)
next d
```
### tan()

`y = tan(angle)` renvoie la tangente d'un angle en radians.

```basic
print tan(45 * pi / 180)
```
### asin(), acos() et atan()

Ce sont les fonctions inverses : elles renvoient l'angle (en radians) dont le
sinus, le cosinus ou la tangente est l'argument.

`atan()` a une forme à deux arguments. `atan(y, x)` renvoie l'angle du point
`(x, y)`, entre `\-pi` et `pi`, alors que `atan(y/x)` est limité entre `\-pi/2` et
`pi/2`.

```basic
print asin(0.5), acos(0.5), atan(1)
print atan(-0, -1), atan(-0, 1)
```
### exp() et log()

`exp(x)` renvoie `e` élevé à la puissance `x` ; `log(x)` renvoie le logarithme
naturel, et `log(x, base)` le logarithme dans une autre base.

```basic
print exp(1), log(euler), log(8, 2)
```
Affiche `2.71828 1 3`.

## Maximum, minimum et reste

### max() et min()

`max(a, b)` et `min(a, b)` renvoient le plus grand et le plus petit de leurs
deux arguments.

```basic
print max(3, 7), min(3, 7)
```
### mod()

`mod(a, b)` renvoie le reste de la division `a / b`. Pour les nombres positifs,
c'est la même chose que `a - b * int(a / b)`.

```basic
for a = 1 to 6
    print a, mod(a, 3)
next a
```
## Nombres aléatoires

### ran()

`ran()` renvoie un nombre aléatoire de 0 jusqu'à 1 exclu. `ran(n)` en renvoie un
de 0 jusqu'à `n` exclu.

```basic
for a = 1 to 3
    print ran(), int(ran(100))
next a
```
La séquence est initialisée par l'horloge au démarrage du programme, donc chaque
exécution est différente.

## Opérations sur les bits

Les fonctions sur les bits convertissent leurs arguments en entiers de 32 bits
et travaillent sur leur représentation binaire.

### and(), or(), xor() et eor()

```basic
print and(6, 3), or(6, 3), xor(7, 4)
```
Affiche `2 7 3`. `eor()` est un autre nom de `xor()`.

### bitnot()

`bitnot(x)` inverse chaque bit de `x`.

```basic
print bin$(bitnot(17))
```
### shl() et shr()

`shl(x, n)` décale `x` de `n` bits vers la gauche, en remplissant par des zéros,
ce qui est une multiplication par 2^n. `shr(x, n)` décale vers la droite, en
écartant les bits qui sortent.

```basic
for i = 0 to 5
    print shl(1, i), shr(32, i)
next i
```
## Conversion des nombres

### bin$()

`bin$(n)` renvoie la représentation binaire d'un nombre sous forme de chaîne.
Les nombres négatifs reçoivent un `\-` au début.

```basic
for a = 1 to 5
    print a, bin$(a)
next a
```
### hex$()

`hex$(n)` renvoie la représentation hexadécimale d'un nombre.

```basic
print hex$(255), hex$(4095)
```
### dec()

`dec(s$)` convertit une chaîne hexadécimale en nombre, et `dec(s$, 2)` une chaîne
binaire. Seules les bases 2 et 16 sont prises en charge.

```basic
print dec("ff"), dec("1010", 2)
```
Affiche `255 10`.

### str$() et val()

`str$(n)` convertit un nombre en chaîne et `val(s$)` convertit le nombre initial
d'une chaîne en nombre. Ils sont décrits avec les autres fonctions de chaîne au
[chapitre 3](03-Chaines.html).

## Afficher des nombres

`print` affiche un nombre sans zéros inutiles et avec tous les chiffres que la
valeur demande ; les valeurs très grandes et très petites passent en notation
exponentielle. Pour contrôler le format, utilisez `print using` (voir le
[chapitre 7](07-Affichage_sur_la_console.html#print-using)).

```basic
print 1/3, 1e20, 1e-20
```

---------------------------------------------------------------

[Retour à l'index](./index.html)

