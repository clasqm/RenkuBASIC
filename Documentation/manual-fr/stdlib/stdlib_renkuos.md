# Sous-programmes pour RenkuOS

**Utilisent des utilitaires fournis avec une installation par défaut de RenkuOS.**

Notez que cela varie entre les versions de RenkuOS et que les routines peuvent
passer de `stdlib_renkuos` à `stdlib_repo` pour suivre ces changements. En outre,
il y a un certain recouvrement entre cette bibliothèque et `stdlib_core`.
Ces routines sont plus liées à l'interface graphique et propres à RenkuOS, tandis
que `stdlib_core` est plus liée au système. La situation reste fluide et les
routines peuvent passer d'une bibliothèque à l'autre dans les premières phases du
développement de RenkuBASIC.

Pour utiliser cette bibliothèque, mettez ces commandes tôt dans votre code :  
`import stdlib_core`  
`import stdlib_renkuos`

------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](../index.html)

---------------------------------------------------------------
DOCU ## Attributs

### AddAttr()

Ajoute un attribut étendu à un fichier.

Fonctionne seulement pour les attributs de chaîne : si vous voulez ajouter un
autre type d'attribut, vous devrez adapter votre propre sous-programme à partir de
celui-ci.

**Usage** : `AddAttr (attr$,value$, file$)`

### ListAttr$()

Obtient tous les attributs d'un fichier en une seule chaîne délimitée par des LF

**Usage** : `ListAttr$(File$)`

### RmAttr()

Retire un attribut étendu d'un fichier

Fonctionne seulement pour les attributs de chaîne : si vous voulez retirer un
autre type d'attribut, vous devrez adapter votre propre sous-programme à partir de
celui-ci.

**Usage** : `RmAttr (attr$, file$)`

## BePDF

### OpenBePDF(), OPENBEPDF(), openbepdf()

Ouvre la visionneuse de documents BePDF.

### OpenBePDFWithFile(a$)

Ouvre la visionneuse de documents BePDF avec un fichier chargé.

## Depot

Accèdent au système de paquets de RenkuOS, à la fois l'application graphique et l'utilitaire en ligne de commande

### InstallPackage()

Installe un paquet précis avec toutes ses dépendances

**Usage** : `InstallPackage(pkgname$)`

### OpenRenkuOSDepot()

Ouvre l'application graphique RenkuOSDepot

**Usage** : `OpenRenkuOSDepot()`


### OpenSoftwareUpdater()

Ouvre l'application graphique SoftwareUpdater

**Usage** : `OpenSoftwareUpdater()`

### UpdatePackages()

Met à jour tout le système sans graphique.

**Usage** : UpdatePackages()

## Desklink

### DesklinkAdd()

Ajoute temporairement un lien vers un programme ou un fichier dans la barre de la Deskbar.

Le lien reste dans la barre de la Deskbar jusqu'à ce que vous redémarriez
l'ordinateur ou le retiriez avec `DesklinkRemove()`.

**Usage** : `DesklinkAdd(filename$")`

- `filename$` : Le chemin complet du fichier ou du programme que vous voulez mettre dans la Deskbar

**Exemple** : `DesklinkAdd ("/boot/home/Nextcloud/RenkuBASIC/documentation/packages/RenkuBASIC/TODO")`

### DesklinkRemove()

Retire une entrée de la barre de la Deskbar.

**Usage** : DesklinkRemove(text$)

Cela retire l'entrée de la barre de la Deskbar dont le nom correspond à `text$`.
Ne donnez pas ici le chemin complet.

Si vous utilisez l'exemple donné ci-dessus,  
`DesklinkAdd ("/boot/home/Nextcloud/RenkuBASIC/documentation/packages/RenkuBASIC/TODO")`  
alors vous pouvez retirer cette entrée avec  
`DesklinkRemove("TODO")`

Lancez `desklink --list` dans le Terminal pour voir la liste actuelle des entrées.

## Expander

### OpenExpander()

Ouvre l'utilitaire de décompression Expander.

### OpenExpanderWithFile(a$)

Ouvre l'utilitaire de décompression Expander avec un fichier chargé.

## Icon-O-Matic

### OpenIconOMatic()

Ouvre le programme de dessin vectoriel Icon-O-matic.

### OpenIconOMaticWithFile(a$)

Ouvre le programme de dessin vectoriel Icon-O-matic avec un fichier chargé.

## Nano

### OpenNano()

Ouvre l'éditeur de texte nano dans ce terminal.

### OpenNanoNewTerm()
Ouvre l'éditeur de texte nano dans un nouveau terminal.
### OpenNanoWithFile(a$)

Ouvre l'éditeur de texte nano dans ce Terminal avec un fichier chargé.

### OpenNanoNewTermWithFile(a$)

Ouvre l'éditeur de texte nano dans un nouveau Terminal avec un fichier chargé.

## Notify()

Envoie une notification par le serveur de notifications de RenkuOS.

**Usage :** `Notify(text$)`

- `text$` : Le contenu de la notification.

Les notifications disparaissent après dix secondes ou quand on clique dessus.

## Pe

### OpenPe()

Ouvre l'éditeur de texte Pe.

### OpenPeWithFile(a$)

Ouvre l'éditeur de texte Pe avec un fichier chargé.

## PlayAudio

### PlayAudio()

Joue n'importe quel fichier audio que MediaPlayer sait gérer

Bloque votre programme jusqu'à la fin.

**Usage** : PlayAudio (File$)

### PlayAudioAnd()

Joue n'importe quel fichier audio que MediaPlayer sait gérer,
mais dans un processus séparé, pour que le reste de votre programme continue.

Surtout adapté aux petits bips et bongs d'un programme.

**Usage** : PlayAudioAnd (File$)

## ScreenBlanker()

Active tout de suite l'économiseur d'écran de RenkuOS actuellement choisi.
Cela concerne tout l'écran, pas seulement le Terminal.
Peut prendre une seconde avant de rendre le contrôle

## Screenshot

Des routines pour travailler avec des captures d'écran

### ScreenshotToClipboard()

Fait une capture de la fenêtre actuelle (bordures comprises, mais pas le
pointeur de la souris) et la met dans le presse-papiers au format PNG.

Attention : si vous voulez coller le résultat dans un programme graphique,
sachez que les solutions natives comme ArtPaint le gèrent mieux que
les solutions externes comme GIMP.

**Usage** : `ScreenshotToClipboard()`

**Exemple**

```
import stdlib_core: import stdlib_renkuos: clear screen
ScreenshotToClipboard()
```

### ScreenshotToDisk()

Fait une capture de la fenêtre actuelle (bordures comprises, mais pas le
pointeur de la souris) et l'enregistre sur le disque au format PPM.

**Usage** : ScreenshotToDisk(path_to_ppm_file$)

Si vous ne donnez pas de chemin, le fichier est enregistré comme
`/boot/home/Desktop/RenkuBASIC_screenshot.ppm`

**Pourquoi PPM ?**

PPM est un format un peu obscur de nos jours, mais il a l'avantage
d'être une représentation purement ASCII du graphique.
(vous devrez peut-être ajuster les réglages dans les Préférences DataTranslations).
J'aime cacher des graphiques PPM dans des instructions DATA, ce qu'on ne peut
faire avec aucun autre format.

**Exemple**

```
import stdlib_core: import stdlib_renkuos: clear screen
ScreenshotToDisk("")
```

## SetVolume()

Règle ou coupe le niveau sonore du système

**Usage** : `SetVolume(vol$)`

vol$ peut être l'un de

- `m` : couper
- `u` : rétablir
- `t` : basculer la coupure
- `i` : augmenter de 3 dB
- `d` : diminuer de 3 dB

**Exemple :** `SetVolume ("m")`

## StyledEdit

### OpenStyledEdit()

Ouvre l'éditeur de texte StyledEdit.

### OpenStyledEditWithFile(f$)

Ouvre l'éditeur de texte StyledEdit avec un fichier chargé.


---------------------------------------------------------------

[Retour à l'index](../index.html)

