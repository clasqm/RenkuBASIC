# 1\. Introduction

## Ce qu'est RenkuBASIC

RenkuBASIC est un interpréteur BASIC traditionnel avec une interface graphique
moderne. Il comprend les constructions classiques du BASIC - numéros de ligne,
`goto`, `gosub`, `read`/`data`, variables de chaîne finissant par `$` - et y
ajoute de vrais sous-programmes et fonctions, des bibliothèques, des tableaux,
des boucles structurées et un accès direct à l'interface utilisateur de RenkuOS.

Il dérive de [yab](https://github.com/lorglas/yab), qui dérive lui-même de
[yabasic](https://github.com/marcIhm/yabasic). Les programmes écrits pour yab
fonctionnent en général sans changement. Les programmes yabasic fonctionnent
s'ils n'utilisent pas la « fenêtre graphique ». RenkuBASIC est l'édition pour
RenkuOS de cette tradition de programmation : les commandes graphiques parlent
l'API de RenkuOS, l'interpréteur s'enregistre comme application RenkuOS, et un
petit lanceur donne à chaque programme son entrée dans la Deskbar et dans
« Applications récentes » (voir [Annexe D](Annexe-D.html)).

RenkuBASIC se compose de l'exécutable `renkubasic` et de la bibliothèque
`librenkubasic.so`. C'est tout ce qu'il vous faut. Il y a un seul interpréteur
pour les programmes en console et les programmes graphiques. Un programme qui
n'ouvre aucune fenêtre se comporte comme n'importe quel BASIC en terminal ; un
programme qui ouvre une fenêtre devient une application RenkuOS, quelle que
soit la tradition qu'il utilise. RenkuBASIC peut exécuter ce code en ligne de
commande vieux de 50 ans :

![Hammurabi](../manual-images/1.2.png)

et il peut créer un programme graphique moderne rempli de widgets qui
fonctionnent :

![AllInOne](../manual-images/1.3.png)

et tout ce qu'il y a entre les deux.

### Exécuter un programme

Écrivez votre programme dans un éditeur de texte et enregistrez-le avec
l'extension `.yab`, par exemple `Hello.yab`. Exécutez-le ensuite depuis un
Terminal :

```sh
renkubasic Hello.yab
```
Un programme peut aussi être lancé depuis le Tracker en faisant de
`renkubasic` le programme qui ouvre les fichiers `.yab`, ou en créant pour lui
un lanceur (voir [Annexe D](Annexe-D.html)).

L'interpréteur lit le fichier, le compile et l'exécute. Les erreurs sont
signalées avec le numéro de ligne et le texte fautif ; rien ne démarre tant que
tout le programme n'a pas été lu et compilé, donc une erreur de syntaxe
n'importe où empêche le programme de démarrer.

Un environnement de développement intégré est un éditeur de texte plus
élaboré, dans lequel vous pouvez exécuter votre programme en appuyant sur un
bouton. RenkuBASIC ne fournit pas d'IDE. Cela ne veut pas dire qu'il n'y en aura
jamais : seulement que les IDE que nous développerons pour le langage seront
livrés dans des paquets séparés.

## Un premier programme

Enregistrez ceci sous `Hello.yab` (ou `test.bas`, ou ce que vous voulez,
vraiment), et exécutez-le :

```basic
print "Hello, world!"
name$ = "RenkuBASIC"
print "This is " + name$
```
![Notre premier programme !](../manual-images/1.0.png)

`print` écrit dans la fenêtre du Terminal (voir le [chapitre 7](07-Affichage_sur_la_console.html)). La deuxième ligne affecte une chaîne à la variable `name$` ; le `$`
indique une variable de chaîne, et une variable sans `$` contient un nombre.

Chaque programme RenkuBASIC est une application RenkuOS, il a donc une signature
MIME : `application/x-vnd.renkubasic-app`, sauf si le programme indique la
sienne dans un commentaire près du début du fichier.

```basic
#mimetype "application/x-vnd.Pong.yab"
print "Hello, world!"
name$ = "RenkuBASIC"
print "This is " + name$
```

Les autres programmes utilisent la signature pour envoyer des messages à
celui-ci (voir `message send` au [chapitre 10](10-Fenetres.html#message-send)).
Deux applications ne peuvent pas partager une signature, donc un programme qui
doit tourner à côté d'un autre a besoin de sa propre signature. L'interpréteur
ne porte aucune ressource de signature, il n'avertit donc jamais d'une
différence.

## Mode direct

Démarré sans nom de fichier, RenkuBASIC lit un programme au clavier et
l'exécute dès que vous appuyez deux fois sur Entrée :

```sh
renkubasic
```
![mode direct](../manual-images/1.1.png)

C'est fait pour les essais rapides : le programme ne peut pas être enregistré,
utilisez donc un éditeur pour tout ce que vous voulez garder.

## Options de la ligne de commande


|Option            |Signification                                                                     |
|---|---|
|`\-help`         |aide courte ; `\-help-usage` et `\-help-license` affichent l'usage et la licence|
|`\-version`      |affiche la version et quitte                                                        |
|`\-execute COMMANDS`|exécute les commandes données comme une seule chaîne, par exemple `renkubasic -execute "print 2+2"`      |
|`\-check`        |compile seulement et signale les problèmes de compatibilité possibles                           |
|`\-docu NAME`    |affiche la documentation incluse d'un programme ou d'une bibliothèque (voir `doc`)              |
|`\--fallbacks`   |affiche les programmes préférés et de secours pour les commandes de documents, puis quitte    |
|`\-librarypath DIR`|cherche les bibliothèques dans DIR avant le dossier de bibliothèques par défaut                    |
|`\-infolevel LEVEL`|quantité de messages de diagnostic : `debug`, `note`, `warning` (par défaut), `error` ou `fatal`|
|`\-enter`        |attend Entrée après la fin du programme                                    |
|`\--`            |tout ce qui suit appartient au programme, pas à l'interpréteur              |

Les options peuvent être abrégées. Une forme courte choisit la première option
de la liste de l'interpréteur qui lui correspond, donc `\-e` signifie `\-enter`,
pas `\-execute` ; écrivez `\-ex` ou `\-execute` pour cette dernière.

## Structure d'un programme

Un programme est une suite de lignes. Les numéros de ligne ne sont pas
obligatoires, mais vous pouvez les utiliser, et `goto` et `gosub` acceptent
aussi bien un numéro de ligne qu'une étiquette. Une ligne peut contenir
plusieurs instructions, séparées par deux-points :

```basic
a = 1
b = 2
print a + b
```
et

```basic
a = 1 : b = 2 : print a + b
```
sont exactement le même morceau de code. Deux-points en fin de ligne sont
permis. Une ligne qui ne contient que deux-points l'est aussi.

RenkuBASIC n'a pas de continuation de ligne : gardez chaque instruction sur une
ligne, ou séparez plusieurs instructions par des deux-points.

### Étiquettes

Une étiquette est un nom sur une ligne à elle seule ; `goto` et `gosub` y
sautent :

```basic
goto skip
print "never printed"
label skip
print "jumped here"
```
**Nous le mentionnons seulement pour être complets sur le plan historique.
RenkuBASIC est capable de programmation moderne et structurée, qui rend inutiles
les numéros de ligne et la programmation en GOTO. Nous aurions supprimé les
étiquettes complètement si nous avions trouvé un autre moyen d'utiliser la
commande restore.**

### Commentaires

Il existe quatre formes de commentaire :

- `rem` (suivi d'un espace) met en commentaire le reste de la ligne, où qu'il
  apparaisse ;
- `//` fait la même chose ;
- `#` aussi, mais seulement comme tout premier caractère d'une ligne - ailleurs,
  un `#` est un numéro de fichier ;
- `'` fonctionne comme `#` et n'est donc un commentaire que comme tout premier
  caractère d'une ligne.

`doc` (aussi `docu` ou `documentation`) marque une ligne comme documentation
incluse plutôt que comme commentaire (voir `doc` au [chapitre 8](08-Interactions_avec_le_systeme.html)).

```basic
rem This whole line is a comment
// This one too
' and this
# and this
print "comments do not run" // trailing comment
print "they are for your eyes only" rem trailing comment
```
![commentaires](../manual-images/1.5.png)

**Variables**

Un nom de variable peut contenir des lettres, des chiffres, des points et des
traits de soulignement, et il distingue les majuscules des minuscules.
`myvariable`, `MyVariable` et `MYVARIABLE` sont trois variables différentes.
Tenez, laissez-moi vous le prouver.

```basic
myvariable = 1: MyVariable = 2 : MYVARIABLE = 3
print myvariable, MyVariable , MYVARIABLE
```
![sensibilité à la casse](../manual-images/1.4.png)

Il existe deux sortes de variables en RenkuBASIC :

- les variables numériques, par exemple `count` ou `total.price`, qui
  contiennent un nombre à virgule flottante en double précision et valent 0
  jusqu'à ce qu'une autre valeur leur soit affectée ; il n'y a pas de variable
  entière séparée. Les entiers sont juste des nombres sans rien après la
  virgule, et les grands entiers perdent en précision comme tout double.
- les variables de chaîne, dont le nom finit par `$`, par exemple `name$` ou
  `line$`, qui contiennent du texte et sont vides au départ.

```basic
count = 3
count = count + 1
name$ = "Renku"
print name$, " ", count
```
Il n'y a pas de déclaration pour les variables ordinaires : affecter à une
variable la crée. Les tableaux sont l'exception et doivent être dimensionnés
avec `dim` (voir le [chapitre 5](05-Tableaux.html)). Chaînes et nombres ne se
mélangent jamais implicitement : utilisez `str$()` et `val()` pour convertir
entre eux (voir le [chapitre 3](03-Chaines.html)).

Cela dit, déclarer explicitement les variables quand vous commencez à les
utiliser est une bonne pratique de programmation.

## Expressions et conditions

Il n'y a pas de différence entre une expression et une condition : une
comparaison produit simplement 1 pour vrai et 0 pour faux. Cela veut dire que
vous pouvez mettre une condition dans une variable et utiliser n'importe quel
nombre dans un `if` :

```basic
a = 5
ok = a > 3 and a < 10
if (ok) print "in range"
```
`and` et `or` cessent d'évaluer dès que le résultat est connu, donc
`if (a <> 0 and 10/a > 2)` est sûr même quand `a` vaut zéro. `not` inverse une
condition. Voir le [chapitre 4](04-Boucles_et_conditions.html) pour l'ensemble
complet des structures de contrôle.

## Littéraux numériques et de chaîne

Les nombres s'écrivent en décimal (`42`, `\-1.5`), en hexadécimal avec `0x`
(`0xFF`) ou en binaire avec `0b` (`0b1010`). Les chaînes sont entre guillemets
droits. La barre oblique inverse introduit des séquences d'échappement dans les
chaînes :

```basic
print "a tab:\there"
print "a quote: \" and a backslash: \\"
print 0xFF, 0b1010
```
La liste complète des séquences d'échappement est au
[chapitre 16](16-Divers.html#caracteres-speciaux).

## Erreurs

Une erreur d'exécution affiche un message et arrête le programme. Vous pouvez en
lever une vous-même avec `error` (voir le
[chapitre 8](08-Interactions_avec_le_systeme.html)) ; `exit` termine le
programme normalement, éventuellement avec un code de sortie :

```basic
print "before"
error "something went wrong"
print "never reached"
```
## Terminer un programme

`exit n` sort avec n. Utilisez `exit 0` pour une fin normale.

Une erreur non interceptée - une erreur de syntaxe, un fichier manquant, une
erreur d'exécution comme une division par zéro - affiche le message et sort avec
un code non nul ; les erreurs de l'interpréteur nomment l'instruction ou la chose
manquante, pas une panne générique.

**Où aller maintenant**

Le chapitre [2](02-Nombres.html) traite les nombres et l'arithmétique, le
chapitre [3](03-Chaines.html) les chaînes, le chapitre
[4](04-Boucles_et_conditions.html) les structures de contrôle et les
sous-programmes. Les chapitres graphiques commencent au
[chapitre 9](09-Alertes_et_panneaux_de_fichiers.html).


---------------------------------------------------------------

[Retour à l'index](./index.html)

