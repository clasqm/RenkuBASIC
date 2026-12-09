# Sous-programmes externes

**Utilisent des programmes externes dans le code RenkuBASIC.**

Ces routines utilisent des utilitaires qui ne sont pas fournis avec une
installation par défaut de RenkuOS et ne peuvent pas être installés depuis le
dépôt RenkuOSPorts, mais doivent être téléchargés et peut-être compilés
depuis un site externe,
**ou** qui sont fournis avec RenkuBASIC. Les instructions suivent pour chaque
routine.

Vous devrez vous assurer que votre utilisateur a les utilitaires sous-jacents.

Pour utiliser cette bibliothèque, mettez ces commandes tôt dans votre code :

`import stdlib_core`  
`import stdlib_foreign`

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](../index.html)

---------------------------------------------------------------
## Banner()

Affiche du texte en grand

C'est une alternative plus simple à `figlet` et `toilet` et
elle utilise l'utilitaire fourni `stdlib_banner`. Le code source original
est [ici](https://github.com/UffeJakobsen/sysvbanner). La licence originale
s'applique toujours.

Si vous distribuez votre programme, vous devrez distribuer cet exécutable avec
lui.

**Usage** : Banner (text$)

## ButtonBox()

Crée une fenêtre avec une colonne de boutons

Crée et affiche dynamiquement une série de boutons dans
une fenêtre GTK3, chacun lançant une commande quand on le presse.

**Usage** : `ButtonBox(label$, buttons$)`

+ `label$` : Le texte de l'onglet jaune. Les espaces sont permis.
+ `buttons$` : Une chaîne avec des titres de boutons et des commandes en alternance, séparés par des espaces.

**Exemple**

```
import stdlib_core: import stdlib_foreign
ButtonBox("This is a test", "Editor StyledEdit Browser WebPositive Updater SoftwareUpdater")
```

![](imgs/foreign_buttonbox.png)

`ButtonBox()` utilise l'utilitaire `sgt`. Vous pouvez le télécharger
[ici](https://sourceforge.net/projects/misc-RenkuOS-utilities-and-ports/files/sgt/)
et le code source est [ici](https://github.com/ngpaladi/simple-gtk-tools). La
licence originale s'applique toujours.

`ButtonBox()` *affichera* quelques messages d'erreur dans votre Terminal. Ce n'est
pas la faute du programme mais celle de l'implémentation GTK de RenkuOS.
Redessinez votre écran après avoir appelé cet utilitaire !

## Rain()

Un économiseur d'écran pour le terminal

**Usage** : `Rain()`

Pressez q pour quitter l'économiseur d'écran

Rain utilise l'utilitaire fourni `stdlib_rain`. Le code source
original est [ici](https://github.com/nkleemann/ascii-rain).
Si vous distribuez votre programme, vous devrez distribuer cet exécutable avec
lui.

## Suck()

Suck nettoie l'écran du Terminal de façon amusante en « aspirant »
tout vers le centre de l'écran. Une alternative
à la commande CLS.

Suck utilise l'utilitaire fourni `stdlib_suck`. Le code source
original est [ici](http://mama.indstate.edu/users/ice/progs.html).
Si vous distribuez votre programme, vous devrez distribuer cet exécutable avec
lui.

**Usage** : `Suck()`


---------------------------------------------------------------

[Retour à l'index](../index.html)

