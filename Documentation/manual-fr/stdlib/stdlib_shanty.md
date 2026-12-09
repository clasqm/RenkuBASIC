# Sous-programmes pour shanty

**Affichent divers widgets graphiques et prennent des informations auprès de l'utilisateur.**

Ces routines demandent l'utilitaire *shanty*. Il ne fait pas partie de
l'installation par défaut de RenkuOS et doit être installé avec la commande
``pkgman install shanty``
ou déclaré comme dépendance dans le ``.PackageInfo.`` de votre application.
Ces routines ne vérifient PAS que *shanty* est disponible.

Pour utiliser cette bibliothèque, mettez ces commandes tôt dans votre code :

`import stdlib_core`  
`import stdlib_shanty`

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](../index.html)

---------------------------------------------------------------

## ShantyCalendar$()
Choisit une date dans un widget calendrier

**Usage** : `a$ = ShantyCalendar$(Title$,Text$, year$, month$, day$)`

- `Title$` : Texte à afficher dans la barre de titre
- `Text$` : Texte à afficher dans le widget
- `year$` : Année par défaut, par exemple "1960"
- `month$` : mois par défaut, par exemple "2" ou "02"
- `day$` : jour par défaut, par exemple "11"

Tous peuvent être donnés comme chaînes vides, et dans ce cas les valeurs par
défaut internes sont utilisées. La date de départ est aujourd'hui

Renvoie la date choisie au format américain MM/DD/YY  
`--date-format` semble ne pas fonctionner

**Exemple**

```
#!  renkubasic
import stdlib_shanty: clear screen
print ShantyCalendar$ ("Date selector", "Pick a date", "1960", "2", "11")
```

![](imgs/shanty_date.png)

## ShantyColor$()

Affiche un sélecteur de couleur

**Usage** : `a$ = ShantyColor$(Title$)`

- `Title$` : Texte à afficher dans la barre de titre (peut être une chaîne vide)

Renvoie une chaîne hexadécimale avec le code de la couleur choisie

**Exemple** : `Print ShantyColor$("Pick a colour")`

## ShantyError()

Crée une boîte de dialogue avec l'icône « Error » et un seul bouton

**Usage** : `ShantyError (Text$)`

- Text$ :	Texte à afficher dans la boîte

**Exemple** : `ShantyError ("This is an example of a Shanty error box\nNote how we can break it up with a LF")`

![](imgs/shanty_error.png)

## ShantyInfo()

Crée une boîte de dialogue avec l'icône « info » et un seul bouton

**Usage** : `ShantyInfo (Text$)`

- Text$ :	Texte à afficher dans la boîte

**Exemple** : `ShantyInfo ("This is an example of a Shanty info box\nNote how we can break it up with a LF")`

![](imgs/shanty_info.png)

## ShantyNotify()

Affiche une notification dans le coin en bas à gauche

**NE L'UTILISEZ PAS TANT QUE SHANTY N'EST PAS CORRIGÉ**

Pour information, cela fonctionne sans défaut dans Boxer

**Usage** : `ShantyNotify(Title$, Text$)`

DOCU - `Title$` : Texte à afficher dans la barre de titre
DOCU - `Text$` : Texte à afficher dans le widget

## ShantyOpenFile$()

Ouvre le panneau de fichiers de Shanty en mode ouverture de fichier. Un seul élément peut être choisi.

**Usage** : `a$ = ShantyOpenFile$(Title$)`

- `Title$` - Le texte à afficher dans l'onglet du titre.

**Renvoie** : Le nom du fichier choisi sous forme de chaîne

**Exemple** :

```
#!  renkubasic
import stdlib_core: import stdlib_shanty:clear screen
FTitle$ = "Pick a file"
print ShantyOpenFile$(FTitle$)
```

![](imgs/shanty_openfile.png)

## ShantyOpenFolder$()

Ouvre le panneau de fichiers de Shanty en mode ouverture de dossier. Un seul élément peut être choisi.

**Usage** : `a$ = ShantyOpenFolder$(Title$)`

- `Title$` - Le texte à afficher dans l'onglet du titre.

**Renvoie** : Le nom du dossier choisi sous forme de chaîne

**Exemple** :

```
#!  renkubasic
import stdlib_core: import stdlib_shanty:clear screen
DTitle$ = "Pick a folder"
print ShantyOpenFolder$(DTitle$)
```

![](imgs/shanty_openfolder.png)

## ShantyQuestion()

Affiche une boîte de dialogue avec deux boutons

**Usage** : `a= ShantyQuestion(text$, yes$, no$)`

- `text$` : Le texte à afficher
- `yes$` : Le texte du bouton Oui/OK (par défaut : Yes)
- `no$` : Le texte du bouton Non/Cancel (par défaut : No)

**Renvoie** : 1 pour Oui, 0 pour Non

**Exemple :**

```
import stdlib_shanty: clear screen
print ShantyQuestion("Is this a question?", "Yes", "No")
```
![](imgs/shanty_question.png)

## ShantySaveFile$()

Ouvre le panneau de fichiers de Shanty en mode enregistrement de fichier. Un seul élément peut être choisi.

**Usage** : `a$ = ShantySaveFile$(Title$, DefName$)`

- `Title$` - Le texte à afficher dans l'onglet du titre.
- `DefName$` - Nom de fichier par défaut à remplir.

**Renvoie** : Le nom du fichier choisi sous forme de chaîne

**Exemple** :

```
#!  renkubasic
import stdlib_core: import stdlib_shanty:clear screen
FTitle$ = "Save a file"
print ShantySaveFile$(FTitle$, "test.txt")
```

![](imgs/shanty_savefile.png)

## ShantySaveFolder$()

Ouvre le panneau de fichiers de Shanty en mode enregistrement de dossier. Un seul élément peut être choisi.

**Usage** : `a$ = ShantySaveFolder$(Title$, DefName$)`

- `Title$` - Le texte à afficher dans l'onglet du titre.
- `DefName$` - Nom de fichier par défaut à remplir.

**Renvoie** : Le nom du dossier choisi sous forme de chaîne

**Exemple** :

```
#!  renkubasic
import stdlib_core: import stdlib_shanty:clear screen
DTitle$ = "Create a folder"
print ShantySaveFolder$(DTitle$, "testing")
```

![](imgs/shanty_savefolder.png)

## ShantyScale10()

Affiche un widget avec une échelle coulissante de 0 à 10

**Usage** : a= ShantyScale10(text$)

- `text$` : Le texte à afficher dans le widget (par défaut : Adjust the scale value)

**Renvoie** : La valeur choisie comme variable numérique

Note : presser Cancel renvoie 0

## ShantyScale100()

Affiche un widget avec une échelle coulissante de 0 à 100

**Usage** : a= ShantyScale100(text$)

**Renvoie** : La valeur choisie comme variable numérique

- `text$` : Le texte à afficher dans le widget (par défaut : Adjust the scale value)

Note : presser Cancel renvoie 0

## ShantyTextInfo()

Affiche un fichier texte. Non modifiable, fait pour montrer des fichiers d'aide et autres

**Usage** : `ShantyTextInfo(FileName$, Title$)`

- `FileName$` : Le fichier à afficher
- `Title$` : Le texte dans la barre de titre

**Exemple**

```
#!  renkubasic
import stdlib_shanty
ShantyTextInfo ("stdlib_shanty.yab", "An Example")
```

![](imgs/shanty_textinfo.png)

## ShantyTextInfo$()

Affiche un fichier texte. Comme ShantyTextInfo(), mais modifiable.

**Renvoie** : le texte modifié sous forme de chaîne.

**Usage** : `a$ = ShantyTextInfo(FileName$, Title$)`

- `FileName$` : Le fichier à modifier
- `Title$` : Le texte dans la barre de titre

## ShantyTextInput$()

Affiche un widget qui permet à l'utilisateur de donner une ligne de texte

**Usage** : `a$ = ShantyTextInput$(Title$, Text$, DefaultText$, hide)`

- `Title$` : Texte à afficher dans la barre de titre
- `Text$` : Texte à afficher dans le widget
- `DefaultText$` : Texte à afficher au départ dans le champ de saisie
- `Hide` : 1 pour cacher le texte saisi, sinon 0

Tous peuvent être donnés comme chaînes vides, et dans ce cas les valeurs par
défaut internes sont utilisées.

**Exemple 1** :

```
#!  renkubasic
import stdlib_shanty: clear screen
print ShantyTextInput$("Text Input Widget", "This is a test of the shanty text input box", "some text")
```

![](imgs/shanty_textinput1.png)

**Exemple 2** :

```
#!  renkubasic
import stdlib_shanty: clear screen
print ShantyTextInput$("Text Input Widget", "Enter a password", "", 1)
```

![](imgs/shanty_textinput2.png)

## ShantyWarning()

Crée une boîte de dialogue avec l'icône « Warning » et un seul bouton

**Usage** : `ShantyWarning (Text$)`

- Text$ :	Texte à afficher dans la boîte

**Exemple** : `ShantyWarning ("This is an example of a Shanty warning box\nNote how we can break it up with a LF")`

![](imgs/shanty_warning.png)


---------------------------------------------------------------

[Retour à l'index](../index.html)

