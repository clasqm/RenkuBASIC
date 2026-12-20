# 17\. Bibliothèques standard

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](./index.html)

---------------------------------------------------------------

## Introduction

Ceci est la documentation des bibliothèques standard de RenkuBASIC.
Ces bibliothèques ont été converties depuis un ensemble plus ancien appelé
*Basenji*, pour le dialecte *yabasic* réservé à la ligne de commande. Avant
cela, certaines parties étaient appelées *Basku* et étaient écrites pour le
dialecte *bas*. Des traces de cette origine peuvent rester dans la documentation.

## Bibliothèques :

Toutes ces bibliothèques sont des travaux en cours ! Par exemple,
vous pouvez voir que seules certaines fonctions de l'utilitaire `dialog`
sont disponibles. Ces routines ne disparaîtront pas dans les versions
suivantes, mais seront rejointes par de nouvelles qui explorent d'autres
aspects de `dialog`.

Beaucoup de fonctionnalités que vous voyez ici seront plus tard intégrées à RenkuBASIC lui-même. En fait, l'un des principaux axes de développement de RenkuBASIC est de retirer des fonctionnalités de la bibliothèque standard, d'en faire des fonctionnalités du langage lui-même et de déprécier les équivalents de la bibliothèque. Il y aura de la documentation sur toute mesure transitoire. Ce processus a déjà commencé.

### stdlib_colors.yab : sous-programmes pour les couleurs

Des sous-programmes qui gèrent les couleurs du texte et du fond d'un Terminal au-delà de ce que RenkuBASIC sait faire facilement.

Cliquez [ici](./stdlib/stdlib_colors.html) pour plus de détails sur les routines disponibles.

### stdlib_compat.yab : sous-programmes de compatibilité

**Expérimental !!** - Créé pour rendre un peu plus facile l'importation de programmes BASIC d'autres dialectes, en créant des alias pour les commandes `yabasic` existantes.

Cliquez [ici](./stdlib/stdlib_compat.html) pour plus de détails sur les routines disponibles.

### stdlib_core.yab : sous-programmes de base

Des sous-programmes qui peuvent être appelés depuis d'autres routines.

Cliquez [ici](./stdlib/stdlib_core.html) pour plus de détails sur les routines disponibles.

### stdlib_cursor.yab : sous-programmes pour le curseur

Gèrent le curseur dans un programme en ligne de commande.

Ces routines demandent l'utilitaire *tput*. Il fait partie du paquet `ncurses` et devrait déjà être présent dans une installation RenkuOS par défaut.

Cliquez [ici](./stdlib/stdlib_cursor.html) pour plus de détails sur les routines disponibles.

### stdlib_dialog.yab : sous-programmes pour dialog

Affichent divers widgets de texte et prennent des informations auprès de l'utilisateur.

Ces routines demandent l'utilitaire `dialog`. Il ne fait pas partie de l'installation par défaut de RenkuOS et doit être installé avec la commande `pkgman install dialog` ou déclaré comme dépendance dans le `.PackageInfo.` de votre application.

Cliquez [ici](./stdlib/stdlib_dialog.html) pour plus de détails sur les routines disponibles.

### stdlib_figlet.yab : sous-programmes pour figlet

Affichent des messages de texte avec des polices ornées.

Ces routines demandent l'utilitaire `figlet`. Il ne fait pas partie de l'installation par défaut de RenkuOS et doit être installé avec la commande `pkgman install figlet` ou déclaré comme dépendance dans le `.PackageInfo.` de votre application.

Cliquez [ici](./stdlib/stdlib_figlet.html) pour plus de détails sur les routines disponibles.

### stdlib_files.yab : sous-programmes pour les fichiers

Des sous-programmes qui obtiennent des informations sur les fichiers ou les manipulent d'une façon ou d'une autre.

Cliquez [ici](./stdlib/stdlib_files.html) pour plus de détails sur les routines disponibles.

### stdlib_foreign.yab : sous-programmes externes

Utilisent des programmes externes dans le code yabmm.

Ces routines utilisent des utilitaires qui ne sont pas fournis avec une installation par défaut de RenkuOS et ne peuvent pas être installés depuis le dépôt RenkuOSDepot, mais doivent être téléchargés depuis un site externe, ou bien sont fournis avec `yabmm`.

Vous devrez vous assurer que votre utilisateur les a.

Cliquez [ici](./stdlib/stdlib_foreign.html) pour plus de détails sur les routines disponibles.

### stdlib_renkuos.yab : sous-programmes pour RenkuOS

Ces routines utilisent des utilitaires fournis avec une installation par défaut de RenkuOS.

Cliquez [ici](./stdlib/stdlib_renkuos.html) pour plus de détails sur les routines disponibles.

### stdlib_hdialog.yab : sous-programmes pour hdialog

Affichent divers widgets graphiques et prennent des informations auprès de l'utilisateur.

Ces routines demandent l'utilitaire `hdialog`. Il ne fait pas partie de l'installation par défaut de RenkuOS et doit être installé avec la commande `pkgman install hdialog` ou déclaré comme dépendance dans le `.PackageInfo.` de votre application.

Cliquez [ici](./stdlib/stdlib_hdialog.html) pour plus de détails sur les routines disponibles.

### stdlib_kdialog.yab : sous-programmes pour kdialog

Affichent divers widgets graphiques et prennent des informations auprès de l'utilisateur.

Ces routines demandent l'utilitaire `kdialog`. Il ne fait pas partie de l'installation par défaut de RenkuOS et doit être installé avec la commande `pkgman install dialog` ou `pkgman install dialog_kf6`, selon la configuration de vos applications KDE, ou déclaré comme dépendance dans le `.PackageInfo.` de votre application.

Cliquez [ici](./stdlib/stdlib_kdialog.html) pour plus de détails sur les routines disponibles.

### stdlib_menu.yab : sous-programmes pour les menus

Des routines qui créent des menus à l'écran pour votre programme.

Ces routines demandent divers utilitaires externes. Les instructions d'installation sont données dans chaque section.

Cliquez [ici](./stdlib/stdlib_menu.html) pour plus de détails sur les routines disponibles.

### stdlib_native.yab : sous-programmes natifs de RenkuBASIC

Utilisent diverses routines BASIC.

Ces routines sont écrites en BASIC et ne demandent aucun utilitaire externe, sauf dans quelques cas `tput`, qui fait partie de `ncurses` et est installé par défaut sur RenkuOS.

Cliquez [ici](./stdlib/stdlib_native.html) pour plus de détails sur les routines disponibles.

### stdlib_repo.yab : sous-programmes pour RenkuOS

Utilisent divers utilitaires du dépôt Haiports.

Ces routines utilisent des utilitaires qui ne sont pas fournis avec une installation par défaut de RenkuOS, mais peuvent être installés depuis le dépôt RenkuOSPorts. Vous devrez vous assurer que votre utilisateur les a, par exemple en les déclarant comme dépendance dans le `.PackageInfo` de votre application.

Cliquez [ici](./stdlib/stdlib_repo.html) pour plus de détails sur les routines disponibles.

### stdlib_shanty.yab : sous-programmes pour shanty

Affichent divers widgets graphiques et prennent des informations auprès de l'utilisateur.

Ces routines demandent l'utilitaire `shanty`. Il ne fait pas partie de l'installation par défaut de RenkuOS et doit être installé avec la commande `pkgman install shanty` ou déclaré comme dépendance dans le `.PackageInfo.` de votre application.

Cliquez [ici](./stdlib/stdlib_shanty.html) pour plus de détails sur les routines disponibles.

### stdlib_toilet.yab : sous-programmes pour toilet (pas de blagues, s'il vous plaît)

Affichent des messages de texte avec des polices ornées.

Ces routines demandent l'utilitaire `toilet`. Il ne fait pas partie de l'installation par défaut de RenkuOS et doit être installé avec la commande `pkgman install toilet`, ou déclaré comme dépendance dans le `.PackageInfo.` de votre application.

Cliquez [ici](./stdlib/stdlib_toilet.html) pour plus de détails sur les routines disponibles.

---------------------------------------------------------------

[Retour à l'index](./index.html)

