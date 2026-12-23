# Annexe D. Le lanceur rkb_launcher


[Retour à l'index](./index.html)

---------------------------------------------------------------

RenkuBASIC lui-même est une application d'arrière-plan : il n'a pas de fenêtre
propre et pas d'entrée dans la Deskbar. Un programme lancé depuis un Terminal
ressemble donc à un processus anonyme. Le lanceur, `rkb_launcher`, enveloppe un
programme dans une petite application native, pour qu'il apparaisse dans la
Deskbar et dans Applications récentes, et pour que fermer l'un ferme l'autre.

Le lanceur se trouve dans `cppstub/` et se compile avec un simple Makefile,
séparément de la compilation CMake de l'interpréteur.

## Compiler un lanceur

On compile un lanceur par programme. Indiquez le nom du programme à envelopper,
puis lancez `make` avec ce nom :

```sh
cd cppstub
make AllInOne.yab
```
Ceci écrit `./AllInOne`, un simple exécutable ELF. Rien n'y est figé sauf la façon
dont il trouve l'interpréteur : le lanceur cherche le programme dont le nom est
le nom de son propre exécutable plus `.yab` (`AllInOne` lance `AllInOne.yab`),
d'abord à côté du lanceur lui-même, puis dans le dossier courant. `make clean`
retire le lanceur et son fichier objet.

Un chemin de programme donné sur la ligne de commande, ou un fichier déposé sur
le lanceur, a la priorité sur la règle du nom. Un lanceur exécute un seul
programme : un autre dépôt est ignoré pendant qu'un programme tourne.

Le lanceur ne porte aucune ressource propre, c'est donc un simple exécutable ELF.
Il peut se compiler n'importe où ; il trouve son programme à côté de lui ou dans
le dossier courant. Chaque lanceur a sa propre signature d'application, formée à
partir de son propre nom de fichier : par exemple `AllInOne` a
`application/x-vnd.renkubasic-launcher.AllInOne`. La Deskbar groupe les
applications en cours d'exécution par signature, donc chaque lanceur a sa propre
entrée dans la Deskbar et vous pouvez lancer plusieurs lanceurs en même temps.

Si le lanceur a une ressource de signature d'application, par exemple une définie
avec l'add-on FileTypes du Tracker, le lanceur utilise cette signature au lieu de
celle formée à partir de son nom de fichier. La signature dans le fichier et la
signature utilisée au démarrage s'accordent donc toujours, et aucun avertissement
n'apparaît. FileTypes peut aussi donner une icône au lanceur.

![filetypes addon](../manual-images/d.0.png)

Le fichier AllInOne.zip du dossier Examples contient un lanceur d'exemple avec une
signature d'application et une icône déjà en place. Le binaire dans le zip a été
construit avant que chaque lanceur ait sa propre signature ; recompilez-le avec
`make AllInOne.yab` pour obtenir le comportement actuel. Mettez-le dans un
dossier avec AllInOne.yab et double-cliquez dessus. Remarquez comment, à la
différence des programmes RenkuBASIC lancés depuis un Terminal, il n'y a pas
d'entrée séparée dans la Deskbar pour l'interpréteur lui-même,

![deskbar current](../manual-images/d.1.png)

et comment, après que vous avez fermé le programme, il apparaît dans le menu
Applications récentes.

![recent apps](../manual-images/d.2.png)

## Utiliser un lanceur

Mettez le lanceur et le fichier `.yab` dans le même dossier, puis lancez le
lanceur depuis le Tracker, depuis la Deskbar ou depuis un Terminal :

```sh
./AllInOne
```
La Deskbar et Applications récentes montrent le nom du lanceur (`AllInOne`).
Comme le lanceur est une application normale au premier plan, c'est lui l'entrée
de la Deskbar pour le programme ; l'interpréteur continue de tourner en
arrière-plan derrière lui.

## Arrêt

Chaque côté ferme l'autre. Quand le programme finit, le lanceur quitte ; quand on
quitte le lanceur, on demande à l'interpréteur de quitter et il est tué s'il ne
l'a pas fait après 1,5 seconde. Un programme qui garde des données non
enregistrées devrait donc gérer lui-même `_QuitRequested` (voir le
[chapitre 10](10-Fenetres.html#messages)) plutôt que compter sur sa fermeture.

## Trouver l'interpréteur

Le lanceur cherche `renkubasic` dans cet ordre : le dossier indiqué par la
variable d'environnement `RENKUBASIC_DIR`, le dossier du lanceur lui-même, les
dossiers de `PATH`, et enfin les dossiers standard des binaires. Si l'interpréteur
est installé dans un endroit inhabituel, fixez `RENKUBASIC_DIR`.

## Signature d'application

Tous les lanceurs se compilent depuis le même source, mais chaque lanceur a sa
propre signature d'application : `application/x-vnd.renkubasic-launcher.` suivi
du nom de fichier du lanceur. Deux lanceurs avec des noms de fichier différents
ont donc des signatures différentes et des entrées Deskbar séparées. Deux
lanceurs avec le même nom de fichier, dans des dossiers différents, ont la même
signature ; donnez à l'un d'eux une autre signature avec FileTypes si vous voulez
qu'ils soient séparés.

Un lanceur sans ressource de signature d'application utilise la signature formée
à partir de son nom de fichier. Un lanceur avec une ressource de signature
d'application utilise la signature de cette ressource. Pour fixer une signature à
la main, changez-la dans l'add-on FileTypes du Tracker ; le lanceur la prend au
démarrage suivant sans avertissement.

---------------------------------------------------------------
[Retour à l'index](./index.html)

