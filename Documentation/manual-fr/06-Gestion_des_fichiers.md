# 6\. Gestion des fichiers

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](./index.html)

---------------------------------------------------------------


RenkuBASIC lit et écrit du texte par des fichiers numérotés. `open` vous donne un
numéro, `print #` et `input #` l'utilisent, et `close` le rend.

Comparée à certains autres dialectes, la gestion des fichiers de RenkuBASIC est
facile à apprendre. Croyez-nous, BaCon est bien plus difficile !

Vous pouvez avoir au maximum 124 fichiers ouverts en même temps. S'il vous
plaît, ne le faites pas.

## open

La forme la plus simple ouvre un fichier en lecture :

```basic
open 1, "notes.txt"
line input #1 a$
print a$
close 1
```
Le numéro de fichier peut s'écrire avec un dièse, et le mode peut se donner comme
chaîne ou comme clause `for ... as` :

```basic
open "log.txt" for writing as #2
print #2 "a line"
close #2
```

|Mode                |Signification                                                                 |
|--------------------|------------------------------------------------------------------------|
|`"r"` ou `for reading`|lecture seule ; le fichier doit exister (par défaut)                            |
|`"r+"`              |lecture et écriture ; créé s'il manque, mais `print #` ne fonctionne pas, seulement `poke`|
|`"w"` ou `for writing`|écriture seule ; créé, et un fichier existant est vidé                    |
|`"a"` ou `for appending`|ajout à la fin ; créé s'il manque                                              |
|avec `b`, par exemple `"rb"`|mode binaire au lieu du mode texte                                        |

`open` peut aussi s'utiliser comme fonction. Elle renvoie alors le numéro de
fichier, ou 0 si le fichier n'a pas pu être ouvert, donc elle marche dans une
condition. `peek$("error")` vous dit ce qui a échoué, et les codes sont listés au
[chapitre 8](08-Interactions_avec_le_systeme.html#erreurs-de-open-et-de-seek) :

```basic
f = open("missing.txt", "r")
if (f = 0) print "could not open: ", peek$("error")
```
Si vous omettez le numéro, `open()` en choisit un et le renvoie :

```basic
f = open("notes.txt")
print eof(f)
close f
```
Cependant, si vous laissez `open()` choisir le numéro, elle ne cherche que de 1
à 123, donc le choix automatique s'arrête au canal 123 ; le canal 124 n'est
atteignable qu'en le nommant explicitement.

**close**

`close n` ferme un fichier ; `close -2` ferme tous les fichiers ouverts. Fermer
libère le numéro pour le réutiliser et vide la sortie en attente.

```basic
open "data.txt" for writing as 1
print #1 "one"
close -2
```
Fermer les canaux inutiles dès que possible est l'une des capacités les plus
importantes à apprendre en RenkuBASIC.

**Écrire : print**

`print #n` écrit dans un fichier exactement comme `print` écrit à l'écran : une
virgule sépare les éléments par une tabulation, un point-virgule final supprime
le saut de ligne, et `using` met les nombres en forme. Voir le
[chapitre 7](07-Affichage_sur_la_console.html#print).

```basic
open "table.txt" for writing as 1
for i = 1 to 3
    print #1 i, i * i
next i
close 1
```
## freefile

`freefile` renvoie le numéro de fichier le plus bas qui n'est pas utilisé.
Utilisez-le quand vous prenez vous-même en charge un numéro de fichier. Le
résultat est un nombre, donc `handle = freefile` marche aussi sans parenthèses.

```basic
handle = freefile : open "file.txt" for writing as #handle
print #handle "written through the first free channel"
close #handle
```
Si tous les canaux sont utilisés, `freefile` renvoie 0.

## kill, rm et del

`kill filename$` supprime complètement un fichier. `rm` et `del` sont des
synonymes de `kill`. Le nom doit être un seul fichier : s'il contient `*` ou `?`,
`kill` ne supprime rien et renvoie 2. `kill` renvoie :

|Code|Signification|
|---|---|
|0|le fichier a été supprimé|
|1|le fichier n'existe pas|
|2|le nom contient `*` ou `?`, ou ce n'est pas un nom de fichier unique|
|4|une autre erreur, par exemple un dossier ou pas de permission|

Les deux formes `kill "old.txt"` et `x = kill "old.txt"` sont valides.

```basic
x = kill "old.txt"
if (x = 1) print "no such file"
```

## trash

`trash filename$` déplace un fichier dans la corbeille du système. Comme `kill`,
il n'accepte qu'un seul nom de fichier. Les codes de retour sont les mêmes que
pour `kill` : 0 en cas de succès, 1 si le fichier n'existe pas, 2 si le nom
contient `*` ou `?`, et 4 pour toute autre erreur. `x = trash "old.txt"` est
valide.

```basic
x = trash "old.txt"
if (x <> 0) print "could not move the file to the trash: ", x
```

## Lire : input # et line input

`line input #n` lit une ligne complète, espaces compris, sans le saut de ligne
final. `input #n` lit un élément à la fois et s'arrête à l'espace blanc, donc
trois variables prennent trois mots de la ligne.

```basic
open "table.txt"
line input #1 a$
print a$
close 1
open "words.txt" for writing as 1
print #1 "alpha beta"
close 1
open 1, "words.txt"
input #1 first$, second$
print second$, first$
close 1
```
## eof()

`eof(n)` renvoie 1 quand il ne reste rien à lire, 0 sinon. Faites une boucle avec
`while (not eof(n))` pour lire un fichier entier :

```basic
open 1, "notes.txt"
while (not eof(1))
    line input #1 a$
    print a$
wend
close 1
```
## seek et tell

`seek #n, position` déplace la position de lecture et d'écriture. Le troisième
argument facultatif dit d'où la position se compte : `"begin"` (par défaut),
`"end"` ou `"here"`.

`tell(#n)` renvoie la position actuelle en octets.

```basic
open 1, "notes.txt"
seek #1, 0, "end"
print "size: ", tell(#1)
close 1
```
Écrire à une position écrase les octets qui s'y trouvent ; cela ne les insère
pas. Pour trouver la taille d'un fichier, la combinaison seek à la fin et tell
ci-dessus est la façon traditionnelle, et `BFile_Size$()` (voir le
[chapitre 8](08-Interactions_avec_le_systeme.html#bfile_size)) est la façon
directe.

## Lire et écrire des octets isolés

`peek(n)` renvoie l'octet suivant d'un fichier ouvert sous forme de nombre et
avance la position ; à la fin du fichier elle produit une erreur, donc testez
avec `eof()`. `poke #n, byte` écrit un octet. C'est ainsi qu'on gère les fichiers
binaires ; ouvrez-les avec un mode `b`.

```basic
open 1, "notes.txt", "rb"
while (not eof(1))
    print peek(1), " "
wend
close 1
```
## Les fichiers et le reste du manuel

`peek` et `poke` sont décrits au
[chapitre 8](08-Interactions_avec_le_systeme.html#peek), avec les fonctions
`BFile_*` pour copier, supprimer, lier et mesurer les fichiers, et les commandes
`attribute` pour les attributs de fichier de RenkuOS. `filepanel` au
[chapitre 9](09-Alertes_et_panneaux_de_fichiers.html#filepanel) demande un nom de
fichier à l'utilisateur.

---------------------------------------------------------------

[Retour à l'index](./index.html)

