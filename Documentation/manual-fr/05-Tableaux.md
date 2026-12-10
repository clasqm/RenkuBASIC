# 5\. Tableaux et données

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](./index.html)

---------------------------------------------------------------


Un tableau contient plusieurs valeurs sous un seul nom. Les tableaux numériques
s'écrivent `a(...)`, les tableaux de chaînes `a$(...)`.

## dim

`dim` crée un tableau, ou agrandit un tableau existant. Ses arguments sont
l'indice maximal de chaque dimension, et les indices commencent à 0, donc
`dim a(5)` vous laisse les éléments de `a(0)` à `a(5)` - six éléments. Les
éléments valent 0 ou `""` au départ.

```basic
dim a(5)
for i = 1 to 5
    a(i) = i * i
next i
print a(1), a(5)
```
Plusieurs tableaux peuvent être créés sur une ligne, et les tableaux peuvent
avoir jusqu'à dix dimensions :

```basic
dim a(10, 20), names$(5)
a(3, 4) = 12
names$(0) = "zero"
print a(3, 4), names$(0)
```
Nous vous déconseillons d'utiliser trop de dimensions. Les ordinateurs n'ont
aucun problème avec beaucoup de dimensions, mais les êtres humains si.

Ceci représente un tableau à une dimension : `dim a(12)`

![Un tableau à une seule dimension](../manual-images/5.0.png)

Notre vieil ami le tableur illustre le tableau à deux dimensions :
`dim a(1000, 3000)`

![tableau à 2 dimensions](../manual-images/5.1.png)

Même trois dimensions, nous savons gérer : `dim a(6,10,5)`

![un tableur à trois dimensions](../manual-images/5.2.png)

Mais après, à quoi cela ressemble ? Si vous ne pouvez pas le visualiser, vous ne
pouvez pas le programmer. Et vous ne pouvez certainement pas le déboguer. Donc
même si RenkuBASIC sait gérer des tableaux à dix dimensions, croyez-nous, vous
non.

`dim` ne peut qu'agrandir. L'appeler de nouveau avec une taille plus grande
garde les anciennes valeurs et remplit les nouveaux éléments avec 0 ou `""` ;
l'appeler avec une taille plus petite ne fait rien. Le nombre de dimensions d'un
tableau existant ne peut pas être changé. `redim` est un synonyme exact de `dim`.

```basic
dim a(5)
a(3) = 99
dim a(8)
print a(3), a(8)
```
Affiche `99 0`.

Dans un sous-programme, `local a(5)` ou `static a(5)` crée un tableau local sans
`dim` (voir le [chapitre 4](04-Boucles_et_conditions.html#sous-programmes)).

## Références de tableaux

`a()` avec des parenthèses vides désigne le tableau entier. Passez une référence
de tableau à un sous-programme et le sous-programme travaille sur le tableau de
l'appelant, pas sur une copie, donc il peut changer les éléments. C'est aussi la
seule façon pour un sous-programme de renvoyer plusieurs valeurs.

```basic
dim n(5)
fill(n())
print n(1), n(5)

sub fill(arr())
    local i
    for i = 1 to 5 : arr(i) = i : next i
end sub
```
## arraydim()

`n = arraydim(a())` renvoie le nombre de dimensions d'un tableau : 1 pour un
vecteur, 2 pour une matrice, et ainsi de suite.

```basic
dim a(10, 10), b(10)
print arraydim(a()), arraydim(b())
```
Affiche `2 1`.

## arraysize()

`n = arraysize(a(), d)` renvoie l'indice maximal de la dimension `d` du tableau.
Pour `dim a(10, 20)`, `arraysize(a(), 1)` vaut 10 et `arraysize(a(), 2)` vaut 20,
comme les nombres donnés à `dim`.

```basic
dim a(10, 20)
for i = 1 to arraysize(a(), 1)
    for j = 1 to arraysize(a(), 2)
        a(i, j) = i * j
    next j
next i
print a(10, 20)
```
## arrayerase()

`arrayerase(a())` supprime un tableau entier et libère sa mémoire. Elle signale
`array 'a()' is Deleted` sur la sortie standard.

```basic
dim a(5)
a(1) = 1
arrayerase(a())
print "array removed"
```
Seuls des tableaux entiers peuvent être effacés ainsi ; les éléments isolés ne
peuvent pas être retirés. Mettez un élément à 0 ou à `""` pour le vider.

## Données stockées : data et read

`data` stocke des valeurs littérales dans le programme ; `read` les reprend, une
variable à la fois, dans l'ordre où elles apparaissent. Nombres et chaînes
peuvent se mélanger dans une seule instruction `data`, et un programme peut
contenir autant d'instructions `data` qu'il veut.

```basic
read name$, age
print name$, " is ", age

data "Ada", 36
```
`read` peut aussi remplir des éléments de tableau. C'est la façon classique de
charger une table dans un tableau :

```basic
dim prime(5)
for i = 1 to 5 : read prime(i) : next i
print prime(5)

data 2, 3, 5, 7, 11
```
`read` et `data` doivent s'accorder sur le type : lire un nombre dans une
variable de chaîne ou l'inverse est une erreur. Quand les données sont épuisées,
`read` produit un avertissement ou une erreur et la variable reste à 0 ou `""`.

À quoi cela peut-il servir ? Pensez au format
[Netpbm](https://en.wikipedia.org/wiki/Netpbm). RenkuOS a des traducteurs qui
écrivent des fichiers .pbm et .ppm, des fichiers graphiques entièrement codés en
ASCII. On peut les stocker comme instructions data, les lire et les rétablir
quand il faut, puis les utiliser comme graphiques. Ainsi vous livrez un seul
fichier au lieu de tout un tas de petits fichiers graphiques qui pourraient
s'abîmer ou se perdre. Si vous voulez le voir en action, regardez l'éditeur de
texte Trope dans les Exemples.

## restore

`restore` ramène le pointeur de données au début, donc le prochain `read`
recommence à la première instruction `data`. Avec une étiquette, la lecture
commence à la première instruction `data` après cette étiquette, ce qui permet
plusieurs jeux de données indépendants dans un seul programme.

```basic
for pass = 1 to 2
    restore
    read a, b
    print a, b
next pass

data 1, 2
```
Avec des étiquettes :

```basic
restore german
read one, one$
print one, one$
end

label german
data 1, "eins"
```
L'élément 0 d'un tableau est un élément normal. Les fonctions de chaîne
`token()` et `split()` (voir le [chapitre 3](03-Chaines.html#token))
redimensionnent le tableau qu'elles reçoivent et laissent l'élément 0 inutilisé,
donc les boucles sur leurs résultats commencent à 1.

Ce qui n'est pas possible (et nous l'avons essayé tant de fois), c'est de définir
`label1`, `label2`, `label3` et ainsi de suite puis de calculer laquelle
utiliser : quelque chose comme `restore "label" + chr$(choice)` ne fonctionne
tout simplement pas.

Le mieux que vous puissiez faire ressemble plutôt à

```basic
if choice = 1 then
    restore label1
elsif choice=2 then
    restore label2
else
    restore label3
end if
```
Oui, c'est maladroit. Mais c'est juste une limite du langage que nous avons
choisi.

---------------------------------------------------------------

[Retour à l'index](./index.html)

