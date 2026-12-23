# Sous-programmes pour kdialog

**Affichent divers widgets graphiques et prennent des informations auprès de l'utilisateur.**

Ces routines demandent l'utilitaire *kdialog*. Il ne fait pas partie de
l'installation par défaut de RenkuOS et doit être installé avec la commande
`pkgman install kdialog` ou `pkgman install kdialog_kf6`, selon la configuration
de vos applications KDE,
ou déclaré comme dépendance dans le `.PackageInfo.` de votre application.
Ces routines ne vérifient PAS que *kdialog* est disponible.

Les boîtes KDE apparaissent sur TOUS les espaces de travail. Si ce comportement
ne vous plaît pas, explorez plutôt d'autres bibliothèques.


Pour utiliser cette bibliothèque, mettez cette commande tôt dans votre code :  
`import stdlib_kdialog`

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](../index.html)

---------------------------------------------------------------

## KdlgErrorBox()

La boîte de message de base de kdialog, avec l'icône STOP

**Usage** : `KdlgErrorBox(Title$, Text$)`
- Title$ Est affiché dans l'onglet du widget. Peut être une chaîne vide.
Text$ Est affiché dans le corps du widget

Ne renvoie rien

**Exemple** : `KdlgErrorBox("Test1", "This is a test of the kdialog\nerror function in RenkuBASIC.")`

![](imgs/kdialog_errorbox.png)

## KdlgImgBox()

Affiche un fichier image dans un widget

**Usage** : `KdlgImgBox (Title$, Picture$)`

- Title$  Est affiché dans l'onglet du widget. Peut être une chaîne vide.
- Picture$  Est affiché dans le corps du widget. Vous devrez donner
le chemin complet. Les extensions sont aussi nécessaires. Testé sur PNG et
JPG. Gardez en tête que c'est la traduction d'images de KDE,
pas celle de RenkuOS. N'abusez pas des formats d'image bizarres.

Redimensionnez vos images avant de les afficher ! C'est une routine simplette qui
affiche votre image pixel par pixel.

Ne renvoie rien

**Exemple** : KdlgImgBox ("This is a test", "/boot/home/Desktop/Documents/Images/CAM_1528.png")

![](imgs/kdialog_imgbox.png)

## KdlgMsgBox()

La boîte de message de base de kdialog, avec l'icône INFO

Usage : `KdlgMsgBox(Title$, Text$)`
- Title$ Est affiché dans l'onglet du widget. Peut être une chaîne vide.
Text$ Est affiché dans le corps du widget

Ne renvoie rien

**Exemple** : `KdlgMsgBox("Test1", "This is a test of the kdialog\nmsgbox function in RenkuBASIC.")`

## KdlgNotify()

Crée une boîte de message temporaire en HAUT À GAUCHE de l'écran,
pour une durée limitée ou jusqu'à ce qu'on clique dessus.

**Usage** : `KdlgNotify (Text$, duration)`

- `Text$` -  Est affiché dans le corps du widget
- `duration` - secondes pendant lesquelles le widget reste, 0 pour rester à l'écran jusqu'au clic.

**Exemple 1** : `KdlgNotify("This is a test", 5)`  
**Exemple 2** : `KdlgNotify("This is a test", 0)`

## KdlgSorrryBox()

La boîte de message de base de kdialog, avec l'icône WARNING

Usage : `KdlgSorrryBox(Title$, Text$)`
- Title$ Est affiché dans l'onglet du widget. Peut être une chaîne vide.
Text$ Est affiché dans le corps du widget

Ne renvoie rien

**Exemple** : `KdlgSorrryBox("Test1", "This is a test of the kdialog\nsorrry function in RenkuBASIC.")`

## KdlgTextBox()

Affiche un fichier texte dans un widget

**Usage** : `KdlgTextBox (Title$, Textfile$)`

- **Title$** - Est affiché dans l'onglet du widget. Peut être une chaîne vide.
- **Textfile$** - fichier qui est affiché dans le widget

**Exemple** : `KdlgTextBox ("Programming Inception", "stdlib_kdialog.yab"))`

![](imgs/kdialog_textbox.png)

## KdlgWarningYesNo()

Affiche un widget avec une question et les boutons Oui et Non. Comme KdlgYesNo(), mais avec une autre icône

**Usage :** `KdlgWarningYesNo(text$, title$, yes$, no$)`

- `text$` : La question affichée sur le widget. Obligatoire
- `title$` : Le texte affiché dans l'onglet du titre (par défaut : Kdialog)
- `yes$` : Le texte du bouton Oui (par défaut : Yes)
- `no$` : Le texte du bouton Non (par défaut : No)

**Renvoie :** 1 pour oui, 0 pour non

## KdlgYesNo()

Affiche un widget avec une question et les boutons Oui et Non

**Usage :** `KdlgYesNo(text$, title$, yes$, no$)`

- `text$` : La question affichée sur le widget. Obligatoire
- `title$` : Le texte affiché dans l'onglet du titre (par défaut : Kdialog)
- `yes$` : Le texte du bouton Oui (par défaut : Yes)
- `no$` : Le texte du bouton Non (par défaut : No)

**Renvoie :** 1 pour oui, 0 pour non

**Exemple**

```
import stdlib_core: import stdlib_kdialog: clear screen
if KdlgYesNo("Do you speak English?", "", "", "") then
    Print "All right!"
else
    Print "Oh well, let's try the next one on the list."
endif
```

![](imgs/kdialog_yesno.png)

Mais comment quelqu'un qui ne parle pas anglais répondrait-il à cela ? Rendons-le
un peu plus facile à utiliser (et amusant !) :

```
import stdlib_core: import stdlib_kdialog: clear screen
if KdlgYesNo("Do you speak English?", "Language check", "Of Course!!", "?????") then
    Print "All right!"
else
    Print "Oh well, let's try the next one on the list."
endif
```

![](imgs/kdialog_yesno1.png)


---------------------------------------------------------------

[Retour à l'index](../index.html)

