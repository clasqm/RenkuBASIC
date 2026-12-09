# Manuel de l'utilisateur de RenkuBASIC

RenkuBASIC est un interpréteur BASIC pour RenkuOS. Il dérive de yab, qui
dérive lui-même de yabasic ; le langage est en grande partie compatible avec
les deux, et ce manuel décrit RenkuBASIC tel qu'il est aujourd'hui.

Chaque chapitre explique un groupe de mots-clés et de fonctions liés. Chaque
entrée donne la syntaxe, ce que fait la commande, et un petit programme que
vous pouvez enregistrer dans un fichier `.yab` et exécuter avec `renkubasic`.
Les exemples n'utilisent que des fonctions expliquées plus tôt dans le manuel
quand c'est possible ; quand ce ne l'est pas, le texte renvoie au chapitre qui
les explique.

## Chapitres

1.  [Introduction](01-Introduction.html) \- exécuter des programmes, le langage
    en bref, les commentaires, les variables, le mode direct.
2.  [Nombres](02-Nombres.html) \- arithmétique, fonctions numériques, opérations
    sur les bits, nombres aléatoires et conversion des nombres.
3.  [Chaînes de caractères](03-Chaines.html) \- variables de chaîne, joindre et
    comparer des chaînes, extraire et chercher du texte, conversion et mise en
    forme.
4.  [Boucles, conditions et sous-programmes](04-Boucles_et_conditions.html) \-
    `if`, `switch`, les instructions de boucle, `goto`, `gosub`, `sub` et les
    bibliothèques.
5.  [Tableaux et données](05-Tableaux.html) \- `dim`, références de tableaux,
    `data`/`read`, bornes des tableaux et effacement des tableaux.
6.  [Gestion des fichiers](06-Gestion_des_fichiers.html) \- ouvrir, lire et
    écrire des fichiers, `eof`, `seek`, `tell` et les attributs de fichier.
7.  [Affichage sur la console et saisie](07-Affichage_sur_la_console.html) \-
    `print`, `input`, la mise en forme avec `using`, les couleurs de l'écran et
    la position du curseur, `inkey$`.
8.  [Interactions avec le système](08-Interactions_avec_le_systeme.html) \-
    exécuter d'autres programmes, date et heure, attente, `peek`/`poke`, le
    presse-papiers, les fonctions de fichier, la localisation et la
    documentation incluse.
9.  [Alertes et panneaux de fichiers](09-Alertes_et_panneaux_de_fichiers.html)
    \- `alert` et `filepanel`.
10. [Fenêtres](10-Fenetres.html) \- ouvrir, fermer et contrôler les fenêtres de
    l'application, et recevoir leurs messages.
11. [Vues et dessin](11-Vues.html) \- vues, boxviews, canvas, vues divisées et à
    onglets, et les commandes `draw`.
12. [Widgets](12-Widgets.html) \- boutons, cases à cocher, curseurs, contrôles
    de texte et les autres contrôles simples.
13. [Widgets de liste](13-Widgets_de_liste.html) \- listbox, dropbox, columnbox
    et treebox.
14. [Menus](14-Menus.html) \- barres de menus, sous-menus et menus contextuels.
15. [Gestion des médias](15-Gestion_des_medias.html) \- bitmaps, son et
    impression.
16. [Divers](16-Divers.html) \- exécuter du code, mots réservés, séquences
    d'échappement et autres bricoles.
17. La [bibliothèque standard](17-Bibliotheques_standard.html) \- un nom bien
    pompeux pour une collection de routines

## Annexes

- [Annexe A](Annexe-A.html) \- toutes les commandes et fonctions, par ordre
  alphabétique, avec les liens vers le chapitre qui en parle.
- [Annexe B](Annexe-B.html) \- commandes et fonctions propres à RenkuBASIC.
- [Annexe C](Annexe-C.html) \- commandes et fonctions de yab supprimées de
  RenkuBASIC.
- [Annexe D](Annexe-D.html) \- le lanceur `rkb_launcher`.
