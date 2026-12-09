# 13\. Widgets de liste

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](./index.html)

---------------------------------------------------------------

Quatre widgets montrent beaucoup d'entrées : la listbox (texte simple), la
dropbox (un champ de choix), la columnbox (un tableau avec icônes facultatives)
et la treebox (entrées imbriquées).

## Listes

### listbox

`listbox x1, y1 to x2, y2, id$, scrollbarType, view$` crée une liste. Le type de
barre de défilement 0 est aucune, 1 verticale, 2 horizontale, 3 les deux. Les
positions comptent à partir de 1.

La liste envoie `id$:_Select:n` quand une entrée est choisie et `id$:_Invoke:n`
quand on double-clique dessus ou qu'on confirme avec Entrée.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
listbox 10, 10 to 290, 200, "List", 1, "Main"
listbox add "List", "Apple"
listbox add "List", "Banana"
if (instr(message$, "_Select")) print listbox get$ "List", listbox get "List"
```
### ![listbox](../manual-images/13.0.png)

**listbox add**

`listbox add id$, item$` ajoute un élément à la fin ; `listbox add id$, position,
item$` l'insère à une position.

```basic
listbox add "List", "Cherry"
listbox add "List", 1, "Apricot"
```
### listbox get et listbox get$

`listbox get id$` renvoie le numéro de l'élément choisi, ou 0.
`listbox get$ id$, position` renvoie le texte d'un élément.

```basic
listbox select "List", 2
print listbox get$ "List", 2
```
### listbox count, remove, clear et sort

`listbox count id$` renvoie le nombre d'éléments. `listbox remove id$, position`
en supprime un, `listbox clear id$` les supprime tous, et `listbox sort id$` les
trie par ordre alphabétique (donc `"10"` vient avant `"2"`). Le tri retire la
sélection.

```basic
listbox sort "List"
print listbox count "List"
```
### listbox select

`listbox select id$, position` choisit un élément ; 0 retire la sélection. Cela
envoie aussi le message de sélection.

```basic
listbox select "List", 1
```
## Listes déroulantes

### dropbox

`dropbox x1, y1 to x2, y2, id$, label$, view$` crée un champ de menu : une
étiquette et un bouton qui ouvre une liste de choix. Choisir une entrée envoie le
texte de l'entrée comme message.

```basic
window open 100, 100 to 400, 200, "Main", "Main"
dropbox 10, 10 to 190, 30, "Category", "Category:", "Main"
dropbox add "Category", "Audio"
dropbox add "Category", "Video"
if (instr(message$, "Category")) print dropbox get$ "Category", dropbox get "Category"
```
### ![dropbox](../manual-images/13.1.png)

**dropbox add, remove, clear et count**

`dropbox add id$, item$` ajoute une entrée à la fin ; `item$` égal à `"--"`
ajoute un séparateur. `dropbox remove id$, position` supprime une entrée,
`dropbox clear id$` les supprime toutes et `dropbox count id$` en renvoie le
nombre. Les positions comptent à partir de **0**.

```basic
dropbox add "Category", "--"
dropbox add "Category", "Graphics"
print dropbox count "Category"
```
### dropbox get et get$

`dropbox get id$` renvoie la position de l'entrée choisie, `dropbox get$ id$,
position` son texte. Une entrée choisie est signalée dans les messages par son
texte, pas par son numéro.

```basic
print dropbox get$ "Category", 0
```
### dropbox select

`dropbox select id$, position` choisit une entrée. Les positions comptent à
partir de 0.

```basic
dropbox select "Category", 1
```
Notez que retirer l'entrée choisie sélectionne sa voisine, et aucun message n'est
envoyé pour ce changement.

## Tableaux à colonnes

Une columnbox est un tableau : des lignes et des colonnes numérotées, avec du
texte, des images ou des icônes dans les cellules. Le programme ne peut pas trier
les lignes et les colonnes ; l'utilisateur peut trier en cliquant sur le titre
d'une colonne, sauf si `"no-sorting"` a été donné.

### columnbox

`columnbox x1, y1 to x2, y2, id$, hasHScrollbar, options$, view$` crée le
tableau. Une columnbox a toujours une barre de défilement verticale. Les options,
qui peuvent se combiner avec des virgules, sont `"movable"`, `"resizable"`,
`"popup"`, `"removable"`, `"no-sorting"` et `"no-border"`. Si les colonnes
peuvent être retirées, permettez `"popup"` pour qu'elles puissent revenir.

Les messages sont `id$:_Select:row` et `id$:_Invoke:row`.

```basic
window open 100, 100 to 400, 400, "Main", "Main"
columnbox 10, 10 to 290, 290, "Table", true, "movable, resizable", "Main"
columnbox column "Table", "Name", 1, 140, 60, 120, "align-left"
columnbox column "Table", "Age", 2, 100, 40, 80, "align-right"
columnbox add "Table", 1, 1, 16, "Ada"
columnbox add "Table", 2, 1, 16, "36"
```
### ![columnbox](../manual-images/13.2.png)

**columnbox column**

`columnbox column id$, name$, number, maxWidth, minWidth, width, alignment$`
ajoute une colonne. L'alignement est `"align-left"`, `"align-center"` ou
`"align-right"`. Les colonnes doivent exister avant qu'on ajoute des éléments.

```basic
columnbox column "Table", "City", 3, 160, 60, 140, "align-left"
```
### columnbox add

`columnbox add id$, column, row, height, item$` met un élément dans une cellule,
en créant la ligne si besoin ; `height` est la hauteur de ligne en pixels (14 ou
16 pour du texte, 18 pour de petites icônes). Un élément existant est écrasé.

Un élément peut aussi être une icône :

- `"__Icon__=file$"` montre un fichier image ;
- `"__Path__=file$"` montre la grande icône du Tracker d'un fichier ;
- `"__Mime__=signature$"` montre la petite icône d'un type MIME.

Ces identificateurs distinguent les majuscules des minuscules.

```basic
columnbox add "Table", 1, 2, 16, "Grace"
columnbox add "Table", 1, 3, 18, "__Mime__=application/x-person"
```
### columnbox get et get$

`columnbox get id$` renvoie le numéro de la ligne choisie ou 0.
`columnbox get$ id$, column, row` renvoie le texte d'une cellule (l'identificateur
et le fichier pour les icônes).

```basic
row = columnbox get "Table"
print columnbox get$ "Table", 1, row
```
### columnbox count et count column

`columnbox count id$` renvoie le nombre de lignes ; `columnbox count column id$`
le nombre de colonnes.

```basic
print columnbox count "Table", columnbox count column "Table"
```
### columnbox remove et remove column

`columnbox remove id$, row` supprime une ligne ; `columnbox remove column id$,
number` supprime une colonne.

```basic
columnbox remove "Table", 2
```
### columnbox clear et select

`columnbox clear id$` retire toutes les lignes. `columnbox select id$, row`
choisit une ligne ; 0 retire la sélection.

```basic
columnbox select "Table", 1
```
### columnbox color

`columnbox color id$, part$, r, g, b` colore une partie : `"text"`,
`"selection"`, `"selection-text"`, `"non-focus-selection"`, `"row-divider"` ou
`"background"`.

```basic
columnbox color "Table", "selection", 200, 200, 255
```
## Arborescences

### treebox

`treebox x1, y1 to x2, y2, id$, scrollbarType, view$` crée une liste qui peut
montrer des éléments imbriqués.

```basic
window open 100, 100 to 400, 400, "Main", "Main"
treebox 10, 10 to 290, 290, "Tree", 1, "Main"
treebox add "Tree", "Fruit"
treebox add "Tree", "Fruit", "Apple", true
```
### ![treebox](../manual-images/13.3.png)

**treebox add**

`treebox add id$, item$` ajoute un élément de premier niveau ;
`treebox add id$, head$, item$, expanded` ajoute un élément sous `head$`, ouvert
ou fermé.

```basic
treebox add "Tree", "Fruit", "Banana", false
```
### treebox remove

`treebox remove id$, position` retire une entrée de premier niveau ;
`treebox remove id$, head$, item$` en retire une imbriquée.

```basic
treebox remove "Tree", "Fruit", "Banana"
```
### treebox get$, count, select et sort

`treebox get$ id$, position` renvoie une entrée ; `treebox count id$` le nombre
d'entrées ; `treebox select id$, position` en choisit une ; `treebox sort id$`
les trie par ordre alphabétique.

```basic
treebox sort "Tree"
print treebox get$ "Tree", 1
```
### treebox expand et collapse

`treebox expand id$, head$` ouvre une branche, `treebox collapse id$, head$` la
ferme.

```basic
treebox collapse "Tree", "Fruit"
treebox expand "Tree", "Fruit"
```
### treebox clear

`treebox clear id$` retire tout l'arbre.

```basic
treebox clear "Tree"
```
---------------------------------------------------------------
[Retour à l'index](./index.html)

