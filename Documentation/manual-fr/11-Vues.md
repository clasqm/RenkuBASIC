# 11\. Vues et dessin

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](./index.html)

---------------------------------------------------------------

Les vues divisent une fenêtre en zones. Chaque vue a un id, son propre système de
coordonnées partant de 0,0 dans son coin en haut à gauche, et peut contenir des
dessins, des widgets et d'autres vues. La fenêtre elle-même est une vue, et
beaucoup de programmes simples se contentent de dessiner les widgets directement
sur la fenêtre, mais utiliser des vues comme structure intermédiaire a des
avantages. Vous pouvez détruire une vue, avec tous ses widgets, quand vous n'en
avez plus besoin.

## view

`view x1, y1 to x2, y2, id$, parent$` crée une vue simple dans `parent$`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
view 10, 10 to 190, 180, "Area", "Main"
draw set "bgcolor", 220, 220, 255, "Area"
```
C'est le type de vue le plus élémentaire - elle ne donne aucune indication
visuelle de son existence.

**view get**

`view get id$, option$` renvoie une propriété : `"Position-X"`, `"Position-Y"`,
`"Width"`, `"Height"`, `"Exists"` ou `"Focused"`. Les deux dernières renvoient 1
ou 0.

```basic
print view get "Area", "Width"
print view get "Area", "Focused"
```
### view remove

`view remove id$` supprime une vue et tout ce qu'elle contient. La fenêtre
elle-même ne peut pas être retirée ainsi ; utilisez `window close`. Retirer des
vues alors que des menus ou des dropbox existent ailleurs peut effacer leurs
informations internes, et une vue qui porte un raccourci de menu ne doit jamais
être retirée. À la différence d'un id$ de fenêtre, un id$ de vue peut être
réutilisé après la suppression.

```basic
view 10, 10 to 100, 100, "Temp", "Main"
view remove "Temp"
```
### view dropzone

`view dropzone id$` fait accepter à une vue les fichiers déposés sur elle. Les
chemins déposés arrivent comme message, dans l'ordre inverse quand plusieurs
fichiers sont déposés.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
view 10, 10 to 190, 190, "Drop", "Main"
view dropzone "Drop"
if (instr(message$, "Drop")) print "a file was dropped on Drop"
```
### view scale

`view scale id$, option$, factor` met à l'échelle une vue et tout ce qui y est
dessiné. Le facteur 1.0 est la taille normale.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
view 10, 10 to 190, 180, "Area", "Main"
draw rect 0, 0 to 100, 100, "Area"
view scale "Area", "Scale", 0.5
```
### view replicant

`view replicant id$` fait de la vue `id$` un conteneur de replicants. Un
replicant peut alors être glissé sur la vue. Le replicant reste dans les limites
de la vue. La vue doit déjà exister.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
view 10, 10 to 190, 190, "Shelf", "Main"
view replicant "Shelf"
```
## boxview

`boxview x1, y1 to x2, y2, id$, label$, lineType, parent$` crée une vue avec un
bord étiqueté. Le type de ligne 0 est pas de bord, 1 une ligne simple et 2 une
ligne ouvragée. Si l'étiquette est vide, aucune étiquette n'est affichée. La zone
utilisable de la boxview commence un peu à l'intérieur de son cadre pour que le
dessin ne puisse pas couvrir le bord, et les enfants utilisent des coordonnées
relatives à cette zone intérieure.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
boxview 10, 10 to 190, 190, "Box", "Options", 0, "Main"
```
### boxview set

`boxview set id$, option$, value$` change l'étiquette ou le type de ligne
(`"Label"` ou `"Line"`).

```basic
boxview set "Box", "Label", "Settings"
boxview set "Box", "Line", "1"
```
![boxview](../manual-images/11.0.png)

Une boxview se retire avec `view remove`.

## canvas

`canvas x1, y1 to x2, y2, id$, parent$` est une vue qui dessine dans une bitmap,
donc elle ne scintille jamais et n'a pas besoin de `draw flush`. Elle a une
taille fixe, ne peut pas être redimensionnée, et part blanche, avec le noir comme
couleur de dessin par défaut. `draw flush` ne peut pas nettoyer un canvas : le
dessin va droit dans la bitmap, donc il n'y a pas de file à vider.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
canvas 10, 10 to 190, 190, "Pad", "Main"
draw circle 90, 90, 60, "Pad"
```
![canvas](../manual-images/11.14.png)

**layout**

`layout layout$, view$` fixe le comportement au redimensionnement des widgets
créés après cette commande dans la fenêtre de la vue ; les dessins ne sont pas
touchés.

- `"Standard"` : les widgets suivent les bords du bas et de droite, sauf les
  listbox et les champs de texte, qui suivent tous les côtés ;
- `"All"` : ils suivent tous les côtés et se redimensionnent ;
- `"None"` : ils suivent les bords du haut et de gauche ;
- une combinaison d'une partie horizontale et d'une partie verticale, dans cet
  ordre : `"Left"`, `"Right"`, `"Left, Right"`, `"H-Center"`, et `"Top"`,
  `"Bottom"`, `"Top, Bottom"`, `"V-Center"`, par exemple `"Right, Top"`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
layout "All", "Main"
button 10, 10 to 100, 40, "Ok", "Ok", "Main"
```
## Barres de défilement

`scrollbar id$, type, view$` rend une vue défilante. `scrollbar get` renvoie la
position, et `scrollbar set` change le bord, la position, l'intervalle et le pas.

```basic
window open 100, 100 to 300, 300, "MainWindow", "Main"
view 0,0 to 185,200, "Main", "MainWindow"
scrollbar "Box", 1, "Main"
print scrollbar get "Box", "Vertical"
```
![Une vue avec une barre de défilement](../manual-images/11.1.png)

Comme le montre l'exemple ci-dessus, votre vue doit laisser un peu de place
(environ 15 pixels) pour la barre de défilement : elle est collée au côté (ou en
bas) plutôt que de faire partie de la vue elle-même.

`scrollbar set` accepte une option de bord (`"no-border"`, `"plain-border"`,
`"fancy-border"`) ou l'une des options `"Vertical Position"`,
`"Horizontal Position"`, `"Vertical Range"` avec un minimum et un maximum,
`"Horizontal Range"`, `"Vertical Steps"` et `"Horizontal Steps"` avec un petit et
un grand pas. Les valeurs par défaut sont position 0, intervalle 1000 et pas 1 et
10.

```basic
scrollbar set "Box", "plain-border"
scrollbar set "Box", "Vertical Range", 0, 500
scrollbar set "Box", "Vertical Steps", 5, 50
```
Même si une fenêtre est une sorte de vue, vous ne pouvez pas ajouter une barre de
défilement directement à une fenêtre.

Réfléchissez bien avant de vouloir faire défiler votre vue. C'est une chose
difficile à réussir et vous pouvez vous retrouver avec une barre de défilement au
milieu de la fenêtre après que l'utilisateur l'a redimensionnée. Si votre fenêtre
n'est pas assez grande pour tous vos widgets, vous devriez peut-être la diviser en
une vue à onglets (voir plus bas). Beaucoup de widgets ont aussi leurs propres
barres de défilement.

## Vues divisées

`splitview x1, y1 to x2, y2, id$, vertical, normalStyle, parent$` crée deux vues,
`id$1` et `id$2`, séparées par un séparateur qu'on peut faire glisser. `vertical`
choisit un séparateur vertical (côte à côte), `normalStyle` un séparateur épais.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
splitview 10, 10 to 390, 290, "Split", true, true, "Main"
draw set "bgcolor", 220, 220, 255, "Split1"
draw set "bgcolor", 255, 240, 220, "Split2"
```
![splitview](../manual-images/11.2.png)

`splitview get id$, "Divider"` renvoie la position du séparateur ;
`splitview set id$, "Divider", position` le déplace, et
`splitview set id$, "MinimumSizes", a, b` limite de combien il peut se déplacer.

```basic
splitview set "Split", "Divider", 100
print splitview get "Split", "Divider"
```
## Vues empilées

`stackview x1, y1 to x2, y2, id$, count, parent$` crée `count` vues l'une sur
l'autre, nommées `id$1`, `id$2` et ainsi de suite. Une seule est visible.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
stackview 10, 10 to 390, 290, "Stack", 3, "Main"
draw set "bgcolor", 255, 200, 200, "Stack1"
draw text 20, 40, "first", "Stack1"
```
![stackview](../manual-images/11.3.png)

`stackview set id$, n` montre la vue `n` ; `stackview get id$` renvoie le numéro
de la vue visible, en comptant à partir de 1.

```basic
stackview set "Stack", 2
print stackview get "Stack"
```
## Vues à onglets

`tabview x1, y1 to x2, y2, id$, position$, parent$` crée une vue à onglets ; les
onglets peuvent être en `"top"`, `"bottom"`, `"left"` ou `"right"`. Ajoutez des
onglets avec `tabview add id$, tabName$`, qui crée aussi une vue `id$1`, `id$2`,
... pour le contenu de chaque onglet.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
tabview 10, 10 to 390, 290, "Tabs", "top", "Main"
tabview add "Tabs", "First"
tabview add "Tabs", "Second"
draw text 20, 40, "content", "Tabs1"
```
![tabview](../manual-images/11.4.png)

`tabview set id$, n` sélectionne un onglet, `tabview get id$` renvoie celui en
cours.

```basic
tabview set "Tabs", 2
print tabview get "Tabs"
```
## Dessin

Toutes les commandes de dessin prennent une cible à la fin : une vue, un canvas
ou une bitmap. Les coordonnées sont relatives à la cible.

### draw set

`draw set` change les couleurs, la transparence, le style de remplissage et la
police.

Les couleurs sont `"bgcolor"`, `"lowcolor"` et `"highcolor"`, chacune suivie des
valeurs de rouge, vert et bleu de 0 à 255 :

```basic
window open 100, 100 to 300, 300, "Main", "Main"
draw set "bgcolor", 0, 0, 100, "Main"
draw set "highcolor", 255, 255, 0, "Main"
draw text 20, 80, "yellow on blue", "Main"
```
`draw set alpha, n` (de 0 transparent à 255 opaque) concerne les primitives de
dessin, pas les images ; le dessin transparent ne s'imprime pas correctement.

`draw set stroke, pattern$, target$` choisit contour (`true`) ou remplissage
(`false`) et l'un des motifs `"HighSolidFill"`, `"LowSolidFill"`,
`"CheckeredFill"`, ou un motif personnalisé de 8×8 fait de huit caractères ASCII.

`draw set font$, target$` fixe la police du dessin, soit comme
`"Family, Style, Size, Option, Rotation, Shear"` (option est l'un de `bold`,
`italic`, `outlined`, `underscore`, `strikeout`, `regular` ; la rotation est en
degrés ; le cisaillement va de 45 à 135) soit comme un raccourci de police
système :

- `"system-plain"`, `"system-bold"`, `"system-fixed"`
- `"system-italic"`, `"system-underline"`, `"system-strikeout"`
- `"system-plain-double"`, `"system-bold-double"`, `"system-fixed-double"`
- `"system-italic-double"`, `"system-underline-double"`,
  `"system-strikeout-double"`

Les raccourcis italic, underline et strikeout utilisent la police système simple
avec ce style. Les raccourcis `-double` utilisent le double de la taille de leur
police de base. Les mêmes raccourcis marchent aussi avec `textedit set` pour la
police d'un textedit.

```basic
draw set "bgcolor", 0, 0, 100, "Main"
draw set "lowcolor", 0, 0, 100, "Main"
draw set "highcolor", 255, 255, 0, "Main"
draw set "Zurich, Roman, 25", "Main"
draw text 20, 80, "RenkuBASIC", "Main"
```
### draw dot

`draw dot x, y, target$` dessine un pixel.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
for i = 0 to 280
    draw dot i, 100 + 50 * sin(i / 20), "Main"
next i
```
![draw dot](../manual-images/11.5.png)

### draw line

`draw line x1, y1 to x2, y2, target$` dessine une ligne droite.

```
window open 100, 100 to 400, 300, "Main", "Main"
draw line 10, 10 to 280, 180, "Main"
```
![draw line](../manual-images/11.6.png)

### draw rect et draw roundrect

`draw rect x1, y1 to x2, y2, target$` dessine un rectangle. `draw roundrect x1,
y1 to x2, y2, rx, ry, target$` arrondit ses coins.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw rect 10, 10 to 100, 60, "Main"
draw roundrect 120, 10 to 220, 60, 10, 10, "Main"
```
![draw rect](../manual-images/11.7.png)

### draw circle et draw ellipse

`draw circle x, y, radius, target$` dessine un cercle autour de `(x, y)`.
`draw ellipse x, y, radiusX, radiusY, target$` dessine une ellipse.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw circle 80, 100, 50, "Main"
draw ellipse 200, 100, 60, 30, "Main"
```
![draw circle](../manual-images/11.8.png)

### **draw arc**

`draw arc x, y, rx, ry, startAngle, span, target$` dessine une partie d'une
ellipse. Les angles sont en degrés, dans le sens inverse des aiguilles d'une
montre, avec 0 à droite.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw arc 140, 100, 80, 80, 270, 90, "Main"
```
![draw arc](../manual-images/11.9.png)

### draw curve

`draw curve x1, y1, x2, y2, x3, y3, x4, y4, target$` dessine une courbe de Bézier
à travers quatre points de contrôle.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw curve 10, 150, 75, 60, 150, 20, 250, 140, "Main"
```
![draw curve](../manual-images/11.10.png)

### draw triangle et draw polygon

`draw triangle x1, y1, x2, y2, x3, y3, target$` dessine un triangle.
`draw polygon x1, y1, x2, y2, x3, y3, x4, y4, target$` dessine un polygone d'au
plus quatre points (les points inutilisés se donnent comme 0, 0).

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw triangle 40, 60, 80, 20, 120, 60, "Main"
draw polygon 150, 60, 190, 20, 230, 60, 190, 100, "Main"
```
![draw triangle](../manual-images/11.11.png)

### draw text

`draw text x, y, text$, target$` dessine du texte avec sa ligne de base à gauche
en `(x, y)`. Le texte est lissé avec le lowcolor, donc mettez le lowcolor à la
couleur de fond pour un texte net.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw set "bgcolor", 255, 200, 200, "Main"
draw set "lowcolor", 255, 200, 200, "Main"
draw set "highcolor", 0, 0, 0, "Main"
draw text 20, 50, "Drawn text", "Main"
```
![draw text](../manual-images/11.12.png)

### draw get et draw get$

`draw get "Text-Width", text$, target$` renvoie la largeur d'une chaîne avec la
police actuelle ; `draw get "Max-Text-Height", target$` la hauteur maximale de la
police, y compris la partie sous la ligne de base.

`draw get$ "FontFamily"` renvoie toutes les familles de polices, séparées par
`|` ; `draw get$ family$` renvoie les styles disponibles pour une famille.

```basic
w = draw get "Text-Width", "Hello", "Main"
h = draw get "Max-Text-Height", "Main"
print w, "x", h
```
### draw flush

`draw flush target$` nettoie tout ce qui est dessiné dans une vue. Cela ne marche
pas sur les canvas ni les bitmaps, et ne touche pas les widgets.

```basic
draw line 0, 0 to 100, 100, "Main"
draw flush "Main"
```
### draw image

`draw image x, y, file$, target$` charge un fichier image et le dessine à sa
taille ; avec `to x2, y2` il est mis à l'échelle pour tenir dans ce rectangle. Une
coordonnée -1 garde les proportions, et -1 pour les deux coordonnées veut dire
aucune mise à l'échelle.

La fonction renvoie 0 en cas de succès, 1 si le fichier n'a pas été trouvé, 2 si
le système n'a pas de traducteur pour le format, 3 si la traduction a échoué, et
4 si la bitmap n'a pas pu être détachée.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
err = draw image 10, 10 to 290,190, "engl_003.jpg", "Main"
if (err) print "could not load the picture: ", err
```
![draw image](../manual-images/11.13.png)

### draw bitmap

`draw bitmap x, y, bitmap$, mode$, target$` dessine une bitmap. `mode$` est
`"Copy"`, qui ignore la transparence, ou `"Alpha"`, qui la respecte. La forme avec
`to x2, y2` met la bitmap à l'échelle, avec les mêmes règles de -1 que
`draw image`.

```basic
draw bitmap 10, 10, "Picture", "Alpha", "Main"
```
Les bitmaps elles-mêmes se créent et se remplissent au
[chapitre 15](15-Gestion_des_medias.html#bitmap).

---------------------------------------------------------------

[Retour à l'index](./index.html)

