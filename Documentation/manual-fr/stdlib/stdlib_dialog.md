# Sous-programmes pour dialog

**Affichent divers widgets de texte et prennent des informations auprès de l'utilisateur.**

Ces routines demandent l'utilitaire *dialog*. Il ne fait pas partie de
l'installation par défaut de RenkuOS et doit être installé avec la commande
`pkgman install dialog`
ou déclaré comme dépendance dans le `.PackageInfo.` de votre application.
Les routines ne vérifient PAS que `dialog` est disponible.

Malheureusement, la version RenkuOS de dialog a un défaut qui crée une ligne noire
juste après le dessin du widget, et parfois une ligne blanche en plus.
Le seul moyen de l'éviter est de rendre tout le
widget plein écran, ce qui ne marche pas pour tous. Si vous pouvez vivre avec
cela, `dialog` est le jeu de widgets le plus rapide à utiliser (sauf ceux de
`stdlib_native`, coude à coude, clin d'œil clin d'œil).

Si vous voulez changer les couleurs des widgets de `dialog`, vous devrez
écrire votre propre fichier `dialogrc`.

Les widgets de dialog connaissent la souris !

Les sous-programmes de `RenkuBASIC` distinguent les majuscules, mais cette
bibliothèque accepte NOMDU SOUS-PROGRAMME, nomdusousprogramme ou NomDuSousProgramme.
Cette dernière forme, dite CamelCase, est l'originale et sera la plus rapide,
les deux autres renvoient en général vers elle. Cette situation ne durera que
pendant cette période d'introduction - quand nous arriverons à `RenkuBASIC` 1.0,
l'optimisation des bibliothèques sera une priorité et seule la forme CamelCase
survivra.

Pour utiliser cette bibliothèque, mettez ces commandes tôt dans votre code :  
`import stdlib_core`  
`import stdlib_dialog`

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](../index.html)

---------------------------------------------------------------
## DialogClear()
Nettoie l'écran avec les couleurs par défaut de `dialog`.

Déjà compris dans beaucoup de ces routines, mais le faire deux fois ne fait pas
de mal.

## DialogEditBox$()
Ouvre une interface de lecture et de modification de texte sur tout le Terminal

Renvoie une chaîne avec le texte modifié (l'utilisateur a pressé OK) ou
une chaîne vide (l'utilisateur a annulé).

*Usage* : `a$ = DialogEditBox$(FileToEdit$, Title$, editable)`

- `FileToEdit$` doit déjà exister, sinon cela donne une erreur.
- `Title$` peut être une chaîne vide
- editable : 1 pour oui, 0 pour non

**Exemple**

```
#!  renkubasic
import stdlib_core: import stdlib_dialog: clear screen
a$ =  DialogEditBox$("testdialog.bas", "testing 1 2 3", 0)
```

![](imgs/dialog_editbox.png)

## DialogInfoBox()

Affiche un message et sort tout de suite.

**Usage** : `DialogInfoBox(text$)`

**Renvoie** : rien

## DialogInputBox$()

Affiche une boîte avec un message et une zone de 1 ligne pour écrire une réponse.

**Usage** : `a$ = DialogInputBox$(text$, ok$, cancel$)`

- `text$` : texte à écrire dans le widget
- `ok$` : texte du bouton OK (par défaut OK)
- `cancel$` : texte du bouton Cancel (par défaut Cancel

**Exemple**

```
import stdlib_core: import stdlib_dialog: clear screen
print DialogInputBox$("Write a line of text here.")
```

![](imgs/dialog_inputbox.png)

## DialogMsgBox()

Affiche une boîte de message

**Usage** : `DialogMsgBox(text$, ok$)`

- `text$` : La question
- `ok$` : Libellé du bouton OK (par défaut "Yes")
 
**Exemple**

```
import stdlib_core: import stdlib_dialog: clear screen
DialogMsgBox("Help, I am being kept prisoner in a dialog factory!", "So what?")
```

![](imgs/dialog_msgbox.png)

## DialogPasswordBox$()

Affiche une boîte avec un message et une zone de 1 ligne pour écrire une réponse masquée.

**Usage** : `a$ = DialogPasswordBox$(text$, ok$, cancel$)`

- `text$` : texte à écrire dans le widget
- `ok$` : texte du bouton OK (par défaut OK)
- `cancel$` : texte du bouton Cancel (par défaut Cancel

**Exemple**

```
import stdlib_core: import stdlib_dialog: clear screen
print DialogPasswordBox$("Type your password (will not be displayed):")
```

![](imgs/dialog_passwordbox.png)

## DialogTailBox()

Affiche les dix dernières lignes d'un fichier et suit les changements de ce fichier

Cette routine affiche les dix dernières lignes d'un fichier texte dans une boîte
et, si des lignes sont ajoutées à la FIN de ce fichier, elle montre les
changements. En pratique, l'équivalent `dialog` de la commande `tail -s`.

Peut être utile si votre programme tient un fichier journal ou produit d'autres
sortes d'informations internes sur son avancement.

RenkuBASIC n'a pas de routine équivalente pour `dialog --tailboxbg`, mais
en construire une à partir de ce code ne devrait pas être trop difficile.

**Usage** : `DialogTailBox(filename$)`

**Exemple**

```
import stdlib_core: import stdlib_dialog: clear screen
DialogTailBox("/boot/home/Desktop/readme.md")
```

![](imgs/dialog_tailbox.png)

## DialogTextBox()

Affiche une boîte avec le contenu d'un fichier texte

**Usage** : `DialogTextBox(filename$)`

**Exemple**

```
import stdlib_core: import stdlib_dialog: clear screen
DialogTextBox("/boot/home/Nextcloud/RenkuBASIC/data/RenkuBASIC/libs/stdlib_native.yab")
```

![](imgs/dialog_textbox.png)

## DialogYesNo()

Affiche une boîte de dialogue avec un texte (en général une question) et les
options pour répondre oui ou non.

**Usage** : `a = DialogYesNo(text$, yes$, no$)`

- `text$` : La question
- `yes$` : Libellé du bouton Yes (par défaut "Yes")
- `no$` : Libellé du bouton No (par défaut "No")

La première lettre MAJUSCULE des variables yes$ et no$ devient la touche de
raccourci de ces boutons, donc assurez-vous qu'elles sont différentes.

**Renvoie** : 1 pour Oui, 0 pour Non

**Exemple** :

```
#!  renkubasic
import stdlib_core: import stdlib_dialog: clear screen
print DialogYesNo("Will you help me escape from captivity in the dialog factory?", "Don't think so", "Yeah, OK")

```

![](imgs/dialog_yesno.png)


---------------------------------------------------------------

[Retour à l'index](../index.html)

