# 12\. Widgets

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](./index.html)

---------------------------------------------------------------


Les widgets sont les contrôles d'une fenêtre : boutons, cases à cocher, curseurs
et ainsi de suite. Chaque widget se crée avec ses coordonnées, un id et l'id de
la vue où il vit, et chacun envoie des messages qui portent son id.

## Comment les widgets parlent à votre programme

Un widget signale son utilisation en envoyant un message qui contient son id, et
la boucle de messages (voir le [chapitre 10](10-Fenetres.html#messages)) le
prend :

```basic
window open 100, 100 to 300, 200, "Main", "Main"
button 20, 40 to 180, 60, "MyButton", "Hello", "Main"
while (not quitting)
    m$ = message$
    if (m$ = "MyButton|") alert "You pressed the button", "Ok", "info"
    if (instr(m$, "_QuitRequested")) quitting = true
wend
window close "Main"
```
Les messages finissent par `|` et plusieurs peuvent arriver ensemble, donc la
boucle recommandée découpe la chaîne avec `token()` (voir le
[chapitre 10](10-Fenetres.html#messages)). Le message exact de chaque widget est
donné avec le widget ci-dessous.

Les widgets ne peuvent pas se placer sur un canvas, seulement sur des fenêtres et
des vues.

## Boutons

### button

`button x1, y1 to x2, y2, id$, label$, view$` crée un bouton qui envoie son id
quand on le presse.

```basic
window open 100, 100 to 300, 200, "Main", "Main"
button 20, 40 to 180, 60, "Ok", "OK", "Main"
```
### ![button](../manual-images/12.0.png)

**button image**

Malgré son nom, ce widget n'affiche pas vraiment un bouton. Il affiche une image
et la rend cliquable. Si vous voulez qu'elle ressemble à un bouton, vous devez
dessiner l'image ainsi.

`button image x, y, id$, pressed$, normal$, disabled$, view$` crée un bouton dont
les faces sont des fichiers image. La taille de la première image sert pour le
bouton. `disabled$` peut être `""`. Les chemins relatifs peuvent échouer quand le
programme est lancé depuis le Tracker, donc préférez les chemins absolus.

```basic
button image 10, 10, "IconButton", "/boot/home/pressed.png", "/boot/home/normal.png", "", "Main"
```
## Cases à cocher

### checkbox

`checkbox x, y, id$, label$, selected, view$` crée une case à cocher qui envoie
`id$:ON` et `id$:OFF`.

```basic
window open 100, 100 to 400, 200, "Main", "Main"
checkbox 10, 10, "Check", "Select me", false, "Main"
if (message$ = "Check:ON|") print "selected"
```
### ![checkbox](../manual-images/12.1.png)

**checkbox image**

`checkbox image x, y, id$, on$, off$, disabledOn$, disabledOff$, selected, view$`
utilise des images au lieu d'une case et d'une étiquette. Les deux dernières
peuvent être `""`.

```basic
checkbox image 10, 10, "Check", "on.png", "off.png", "", "", false, "Main"
```
### checkbox set

`checkbox set id$, selected` coche ou décoche une case à cocher depuis le code.

```basic
checkbox set "Check", true
```
## Boutons radio

### radiobutton

`radiobutton x, y, id$, label$, activated, view$` crée un bouton radio. Tous les
boutons radio d'une vue forment un groupe, dont l'utilisateur ne peut choisir
qu'un seul. Chacun envoie son propre id.

```basic
window open 100, 100 to 200, 200, "Main", "Main"
radiobutton 10, 10, "Radio1", "Classic", true, "Main"
radiobutton 10, 30, "Radio2", "Jazz", false, "Main"
```
### ![radiobutton](../manual-images/12.3.png)

**radiobutton set**

`radiobutton set id$, activated` sélectionne ou désélectionne un bouton radio
depuis le code. Le code peut en sélectionner plusieurs à la fois, ce qui sert
rarement.

```basic
radiobutton set "Radio2", true
```
## Curseurs

### slider

`slider x1, y1 to x2, y2, id$, label$, min, max, view$` crée un curseur
horizontal ; une chaîne d'option `"block, vertical"` ou `"triangle, horizontal"`
(et ainsi de suite) change sa forme et sa direction.

```basic
window open 100, 100 to 300, 160, "Main", "Main"
slider 10, 10 to 190, 60, "Level", "Volume", 0, 10, "Main"
```
![slider](../manual-images/12.4.png)

Gardez l'étiquette courte : une longue étiquette fait élargir le curseur pour la
contenir.

### slider get

`slider get id$` renvoie la valeur actuelle.

```basic
print slider get "Level"
```
### slider set

`slider set id$, value` déplace le curseur. `slider set id$, location$, count`
ajoute des graduations, où location est `"none"`, `"bottom"`, `"top"` ou `"both"`
(`"left"`, `"right"` pour les curseurs verticaux).

```basic
slider set "Level", 5
slider set "Level", "both", 5
```
### slider label

`slider label id$, start$, end$` étiquette les deux extrémités du curseur.

```basic
slider label "Level", "quiet", "loud"
```
### slider color

`slider color id$, part$, r, g, b` colore le `"barcolor"` (la partie remplie) ou
le `"fillcolor"` (le reste).

```basic
slider color "Level", "barcolor", 0, 128, 255
```
## Contrôles numériques

### spincontrol

`spincontrol x, y, id$, label$, min, max, step, view$` crée un champ numérique
avec des flèches haut et bas.

```basic
window open 100, 100 to 300, 160, "Main", "Main"
spincontrol 10, 10, "Spin", "Count", 0, 100, 5, "Main"
```
### ![spin control](../manual-images/12.5.png)

**spincontrol get et spincontrol set**

`spincontrol get id$` renvoie la valeur actuelle ; `spincontrol set id$, value`
la fixe.

```basic
spincontrol set "Spin", 25
print spincontrol get "Spin"
```
## Barres d'état

### statusbar

`statusbar x1, y1 to x2, y2, id$, left$, right$, view$` crée une barre de
progression avec une étiquette à chaque extrémité.

```basic
window open 100, 100 to 300, 150, "Main", "Main"
statusbar 10, 10 to 190, 40, "Bar", "Start", "End", "Main"
statusbar set "Bar", "Start", "End", 40
```
### ![status bar](../manual-images/12.6.png)

**statusbar set**

`statusbar set id$, left$, right$, value` remplit la barre jusqu'à `value`, qui
va de 0 à 100. `statusbar set id$, r, g, b` la colore.

```basic
statusbar set "Bar", "half way", "done", 50
statusbar set "Bar", 0, 160, 0
```
## Texte statique

### text

`text x, y, id$, text$, view$` place une étiquette de texte. Avec une deuxième
paire de coordonnées, l'étiquette peut s'aligner dans cette zone. À la différence
de `draw text`, `text` ne scintille jamais, peut changer son contenu, et sa
coordonnée y est le haut du texte, pas la ligne de base.

```basic
window open 100, 100 to 300, 160, "Main", "Main"
text 10, 10, "Label", "Hello World", "Main"
```
### ![text](../manual-images/12.7.png)

**text set**

`text set id$, alignment$` aligne une étiquette dans la zone donnée à sa
création : `"Align-Left"`, `"Align-Center"` ou `"Align-Right"`.

```basic
text 10, 20 to 190, 40, "Label", "Centred", "Main"
text set "Label", "Align-Center"
```
## Contrôles de texte

### textcontrol

`textcontrol x1, y1 to x2, y2, id$, label$, text$, view$` crée un champ de saisie
de texte sur une ligne. Il envoie `id$:text` quand l'utilisateur appuie sur
Entrée.

```basic
window open 100, 100 to 400, 160, "Main", "Main"
textcontrol 10, 10 to 190, 35, "Name", "Name:", "", "Main"
if (instr(message$, "Name")) print textcontrol get$ "Name"
```
### ![textcontrol](../manual-images/12.8.png)

**textcontrol get$**

`textcontrol get$ id$` renvoie le texte, même si Entrée n'a pas été pressée.

```basic
print textcontrol get$ "Name"
```
### textcontrol clear

`textcontrol clear id$` vide le champ.

```basic
textcontrol clear "Name"
```
### textcontrol set

`textcontrol set id$, block$` cache la saisie avec `*` (`true`) ou la montre
(`false`). `textcontrol set id$, text$` remplace le texte.
`textcontrol set id$, option$, value$` fixe `"align"` (`left`, `center`,
`right`), `"exclude"` ou `"include"` (caractères permis), `"length"` (nombre
maximal de caractères), `"type"` (`"number"` permet les chiffres et un point,
`"alphanumeric"` tout), `"focus"` (`true`/`false`) et `"cursor"` (une position,
qui donne aussi le focus au champ).

```basic
textcontrol set "Name", true
textcontrol set "Name", "length", "20"
textcontrol set "Name", "type", "number"
```
## Éditeurs de texte

### textedit

`textedit x1, y1 to x2, y2, id$, scrollbarType, view$` crée un éditeur
multiligne. Le type de barre de défilement 0 est aucune, 1 verticale, 2
horizontale, 3 les deux. Il suit tous les côtés dans la disposition standard.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
textedit 10, 10 to 290, 190, "Edit", 3, "Main"
textedit add "Edit", "first line"
```
### ![textedit](../manual-images/12.9.png)

**textedit add**

`textedit add id$, text$` ajoute du texte. `textedit clear id$` retire tout le
texte. Les deux fonctionnent même quand l'éditeur n'est pas modifiable.

```basic
textedit add "Edit", "another line"
```
### textedit get$ et textedit get

`textedit get$ id$` renvoie tout le texte ; `textedit get$ id$, line` renvoie une
ligne. `textedit get id$, option$` renvoie des nombres : `"countlines"`,
`"countphysicallines"`, `"currentline"`, `"textlength"`, `"cursor-position"`,
`"vertical-scrollbar"`, `"horizontal-scrollbar"` et `"hasChanged"`. Les options
`"Line-Width"` et `"Line-Height"` prennent un numéro de ligne.

`textedit get id$, "Find", text$` (ou `"Case-Sensitive-Find"`) renvoie le numéro
de la ligne qui contient le texte, ou 0.

```basic
print textedit get$ "Edit"
print textedit get "Edit", "countlines"
```
### textedit set

Avec deux arguments, `textedit set` exécute des commandes d'édition : `"cut"`,
`"copy"`, `"paste"`, `"clear"`, `"select-all"` et `"undo"`.

Avec une valeur vrai/faux, elle fixe `"editable"`, `"wordwrap"`, `"autoindent"`,
`"changed"` (remettez-la à zéro après avoir enregistré), `"has-autocompletion"`,
`"color-case-sensitive"` et `"focus"`.

Avec un nombre, elle fixe `"autocomplete-start"` (caractères avant le début du
complètement), `"Cursor"` (décalage), `"gotoline"`, `"select"` (ligne),
`"tabwidth"` et `"textwidth"` (les deux en pixels).

Avec une chaîne, elle fixe `"font"` (comme dans `draw set`), `"autocomplete"`
(ajoute un mot), `"align"` (`left`, `center`, `right`), ou `"plain"`, `"fixed"`
et `"bold"` avec une taille en points comme chaîne.

```basic
textedit set "Edit", "editable", false
textedit set "Edit", "font", "system-fixed"
textedit set "Edit", "gotoline", 1
```
### textedit color

`textedit color id$, part$, r, g, b` fixe `"bgcolor"`, `"textcolor"`, de
`"color1"` à `"color4"` ou `"char-color"`. `textedit color id$, part$, command$`
ajoute un mot à la coloration syntaxique ; `"char-color"` ne colore que son
premier caractère.

```basic
textedit color "Edit", "color1", 0, 0, 200
textedit color "Edit", "color1", "print"
```
## Liens hypertexte

### texturl

`texturl x, y, id$, label$, address$, view$` place un lien cliquable qui lance le
gestionnaire du système pour l'adresse (web, courriel ou FTP) et offre un menu
contextuel et le glisser-déposer.

```basic
window open 100, 100 to 400, 160, "Main", "Main"
texturl 10, 10, "Link", "RenkuOS wiki", "https://wayofrenkuos.miraheze.org", "Main"
```
![hyperlink](../manual-images/12.10.png)

**texturl color**

`texturl color id$, part$, r, g, b` fixe la couleur `"Label"`, `"Click"` ou
`"Mouse-over"`.

```basic
texturl color "Link", "Label", 0, 0, 200
```
## Sélecteur de couleur

### colorcontrol

`colorcontrol x, y, id$, view$` crée le sélecteur de couleur standard, de 276 par
54 pixels. Il n'envoie aucun message ; lisez-le avec `colorcontrol get` et
fixez-le avec `colorcontrol set`.

```basic
window open 100, 100 to 426, 176, "Main", "Main"
colorcontrol 10, 10, "Picker", "Main"
colorcontrol set "Picker", 255, 255, 255
print colorcontrol get "Picker", "red"
```
![colorcontrol](../manual-images/12.11.png)

`colorcontrol get id$, part$` renvoie `"red"`, `"green"` ou `"blue"`, chacun de 0
à 255.

## Calendrier

### calendar

`calendar x, y, id$, format$, date$, view$` crée un champ de date avec un
calendrier déroulant. Le format est `"DDMMYYYY"` ou `"MMDDYYYY"` suivi de `.`,
`/` ou `\-`, par exemple `"DDMMYYYY."`. Une date vide veut dire aujourd'hui. Le
calendrier n'envoie aucun message.

```basic
window open 100, 100 to 300, 200, "Main", "Main"
calendar 10, 10, "Cal", "DDMMYYYY.", "", "Main"
```
### ![calendar](../manual-images/12.12.png)

**calendar get$ et calendar set**

`calendar get$ id$` renvoie la date choisie dans le format du calendrier
lui-même ; `calendar set id$, date$` la fixe avec le même format.

```basic
calendar set "Cal", "07.12.2026"
print calendar get$ "Cal"
```
## Options et infobulles

### option set

`option set id$, option$` et `option set id$, option$, value` règlent un
contrôle :


|Option       |Valeur      |Effet                                                |
|---|---|---|
|`"Auto-Resize"`|`\-`         |redimensionne la vue à sa taille préférée                 |
|`"Focus"`    |vrai/faux |donne ou retire le focus du clavier                     |
|`"Enabled"`  |vrai/faux |active ou désactive un contrôle                           |
|`"Label"`    |texte       |change l'étiquette d'un contrôle                              |
|`"Visible"`  |vrai/faux |montre ou cache un contrôle                                |
|`"Bgcolor"`  |nom de couleur| change le fond, par exemple `"B_PANEL_BACKGROUND_COLOR"`|

Les contrôles ici sont les cases à cocher, les boutons radio, les curseurs, les
contrôles de texte, les boutons, les sélecteurs de couleur, les contrôles
numériques et les calendriers.

```basic
option set "Ok", "Enabled", false
option set "Ok", "Label", "Not now"
option set "Name", "Focus", true
```
### option color

`option color view$, "BGColor", r, g, b` fixe le fond de n'importe quelle vue. À
la différence de `draw set`, cela change la vue elle-même et résiste au dessin.

```basic
option color "Main", "BGColor", 240, 240, 240
```
### tooltip

`tooltip id$, text$` montre une infobulle d'une ligne quand la souris s'arrête
sur une vue ou un widget ; un texte vide retire l'infobulle.

```basic
tooltip "Ok", "Save the file and close the window"
```
### tooltip color

`tooltip color "bgcolor"|"textcolor", r, g, b` change les couleurs de toutes les
infobulles du programme.

```basic
tooltip color "bgcolor", 0, 0, 0
tooltip color "textcolor", 255, 255, 255
```
---------------------------------------------------------------
[Retour à l'index](./index.html)

