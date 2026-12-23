# 16\. Divers

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](./index.html)

---------------------------------------------------------------

## Caractères spéciaux [caracteres-speciaux]

Dans un littéral de chaîne, une barre oblique inverse introduit un caractère
spécial. Ces séquences sont remplacées quand le programme est lu, donc
`len("\n")` vaut 1.


|Séquence|Caractère                              |
|---|---|
|`\n`   |saut de ligne                                |
|`\t`   |tabulation                                    |
|`\v`   |tabulation verticale                           |
|`\b`   |retour arrière                              |
|`\r`   |retour chariot                        |
|`\f`   |saut de page                                   |
|`\a`   |cloche                                   |
|`\\`  |barre oblique inverse                              |
|`\'`   |apostrophe                           |
|`\"`   |guillemet                           |
|`\xHEX`|le caractère de code hexadécimal HEX|

```basic
print "two\nlines"
print "a\ttab"
print "\x41 is A"
```
Comme `\` est un caractère d'échappement, une barre oblique inverse dans un
chemin doit être doublée. Les chemins de RenkuOS utilisent `/`, donc cela compte
surtout pour du texte qui n'est pas un chemin.

La saisie lue avec `input` ou `line input` n'est pas touchée par les séquences
d'échappement : seules les chaînes littérales le sont.

![échappements](../manual-images/16.0.png)

## Séparateurs et commentaires

`:` sépare des instructions sur une ligne :

```basic
a = 1 : b = 2 : print a + b
```
Il existe quatre styles de commentaire : `rem` et `//` n'importe où sur une
ligne, et `\#` et `'` seulement comme tout premier caractère d'une ligne. Un `\#`
ailleurs est un numéro de fichier ou une erreur de syntaxe, et un `'` ailleurs
rend la ligne une erreur de syntaxe.

```basic
# a whole-line comment
' and a second one
rem another one
print "code" // and a trailing comment
```
`doc` (écrit aussi `docu` ou `documentation`) est un commentaire que le
compilateur recueille à part, pour que la documentation puisse vivre dans le
programme ; voir le
[chapitre 8](08-Interactions_avec_le_systeme.html#documentation-incluse).

## Générer du code pendant que le programme tourne

RenkuBASIC peut compiler et exécuter du code qui n'était pas dans le fichier, ce
qui est utile quand le code vient de l'utilisateur.

### compile

`compile(code$)` compile un morceau de code et le rend partie du programme en
cours. Les sous-programmes compilés restent pour toute la vie du programme ; il
n'y a aucun moyen de les retirer.

```basic
compile("sub double(n):return n*2:end sub")
print double(21)
```
### execute et execute$

`execute(name$, args...)` appelle un sous-programme numérique dont le nom est
dans une chaîne ; `execute$()` fait la même chose pour un sous-programme de
chaîne. C'est la seule façon d'appeler un sous-programme dont le nom n'était pas
connu quand le programme a été écrit, par exemple un sous-programme tout juste
créé avec `compile()`.

```basic
compile("sub addit(a,b):return a+b:end sub")
print execute("addit", 2, 3)
print execute$("greet$", "Renku")
sub greet$(name$)
    return "Hello, " + name$ + "!"
end sub
```
Presque toujours, vous devriez simplement écrire le nom du sous-programme ;
utilisez `execute` quand le nom est une donnée.

## nano

`nano file$` ouvre `file$` dans l'éditeur de texte nano dans la fenêtre Terminal
actuelle. Sans argument, `nano` démarre l'éditeur sans fichier chargé. Si le
programme n'a pas de fenêtre Terminal (un programme graphique), une nouvelle
fenêtre Terminal s'ouvre. `nano` renvoie 0 en cas de succès et 1 en cas d'échec ;
`x = nano` est valide.

```basic
x = nano "notes.txt"
if (x <> 0) print "nano did not start"
```

## expander

`expander file$` ouvre `file$` dans Expander, l'outil d'archives de RenkuOS
(`/boot/system/apps/Expander`). Sans argument, il ouvre Expander sans fichier
chargé. `expander` renvoie 0 en cas de succès et 1 en cas d'échec ;
`x = expander` est valide.

```basic
x = expander "archive.zip"
```

## screenblanker

`screenblanker` active tout de suite l'économiseur d'écran actuel de RenkuOS. Il
agit sur tout l'écran, pas seulement sur un Terminal, et l'économiseur d'écran
peut mettre un moment à rendre le contrôle. `screenblanker` renvoie 0 en cas de
succès et 1 en cas d'échec ; `x = screenblanker` est valide.

```basic
x = screenblanker
if (x <> 0) print "could not start the screen saver"
```

## screenshot destination$

`screenshot destination$` fait une capture de tout l'écran et l'enregistre comme
fichier PNG. Le mot-clé renvoie 0 en cas de succès et 1 en cas d'échec ;
`screenshot destination$` et `x = screenshot destination$` sont tous deux valides.

- Si `destination$` vaut `"clipboard"`, la capture va dans le presse-papiers du
  système au format PNG.
- Si `destination$` est un chemin de fichier, la capture est enregistrée dans ce
  fichier. Le format est toujours PNG : une autre extension est retirée et `.png`
  est ajouté au besoin.
- Si `destination$` est vide, un panneau de fichiers s'ouvre. Il commence dans le
  dossier du bureau et propose le nom `screenshot.png`.

```basic
x = screenshot tempdir$ + "/desktop.png"
if (x <> 0) print "screenshot failed"
screenshot "clipboard"
```

La commande `screenshot x1, y1 to x2, y2, bitmap$` du
[chapitre 15](15-Gestion_des_medias.html#screenshot) copie plutôt une partie du
bureau dans une variable bitmap.

## stylededit

`stylededit file$` ouvre `file$` dans StyledEdit
(`/boot/system/apps/StyledEdit`). Sans argument, `stylededit` ouvre StyledEdit
sans fichier chargé. Aucune vérification du type de fichier n'est faite sur
`file$`. StyledEdit démarre comme programme externe, et le contrôle et le focus
reviennent au programme RenkuBASIC. `stylededit` renvoie 0 en cas de succès et 1
en cas d'échec ; `x = stylededit` est valide.

```basic
x = stylededit "notes.txt"
```

## lpe

`lpe file$` ouvre `file$` dans l'éditeur de texte Pe
(`/boot/system/apps/Pe/Pe`). Sans argument, `lpe` ouvre Pe sans fichier chargé.
Aucune vérification du type de fichier n'est faite sur `file$`. Pe démarre comme
programme externe, et le contrôle et le focus reviennent au programme RenkuBASIC.
`lpe` renvoie 0 en cas de succès et 1 en cas d'échec ; `x = lpe` est valide.

```basic
x = lpe "notes.txt"
```

## pdf

`pdf file$` ouvre `file$` dans la visionneuse PDF par défaut du système. Sans
argument, `pdf` ouvre la visionneuse sans fichier chargé. Aucune vérification du
type de fichier n'est faite sur `file$`. La visionneuse démarre comme programme
externe, et le contrôle et le focus reviennent au programme RenkuBASIC. `pdf`
renvoie 0 en cas de succès et 1 en cas d'échec. Il renvoie aussi 1 si aucune
application par défaut n'est définie pour les fichiers PDF ; `x = pdf` est
valide.

```basic
x = pdf "manual.pdf"
```

## html

`html file$` ouvre `file$` dans la visionneuse `text/html` par défaut du
système. C'est l'application définie pour ouvrir les fichiers HTML, pas
l'application définie pour ouvrir les URL. Sans argument, `html` ouvre la
visionneuse sans fichier chargé. Aucune vérification du type de fichier n'est
faite sur `file$`. La visionneuse démarre comme programme externe, et le contrôle
et le focus reviennent au programme RenkuBASIC. `html` renvoie 0 en cas de succès
et 1 en cas d'échec. Il renvoie aussi 1 si aucune application par défaut n'est
définie pour les fichiers HTML ; `x = html` est valide.

```basic
x = html "page.html"
```

Les commandes de documents ci-dessous cherchent un programme dans une liste
fixe. Elles utilisent le programme préféré s'il existe. S'il n'existe pas,
elles essaient secours1, puis secours2, et ainsi de suite. Lancez
`renkubasic --fallbacks` pour afficher la liste de toutes les commandes de
documents et de leurs programmes préférés et de secours.

## docx

`docx file$` ouvre `file$` dans le premier programme de sa liste qui existe :

1. préféré : `/boot/system/apps/LibreOffice/LibreOffice Writer`
2. secours1 : `/boot/system/apps/Calligra/Words`
3. secours2 : `/boot/system/apps/PureWriter/PureWriter`
4. secours3 : `/boot/system/apps/Ixel`

Sans argument, `docx` ouvre le programme sans fichier chargé. Aucune
vérification du type de fichier n'est faite sur `file$`. Le programme démarre
comme programme externe, et le contrôle et le focus reviennent au programme
RenkuBASIC. `docx` renvoie 0 en cas de succès et 1 en cas d'échec. Il renvoie
aussi 1 si aucun programme de la liste n'existe ; `x = docx` est valide.

```basic
x = docx "report.docx"
```

## xlsx

`xlsx file$` ouvre `file$` dans le premier programme de sa liste qui existe :

1. préféré : `/boot/system/apps/LibreOffice/LibreOffice Calc`
2. secours1 : `/boot/system/apps/Calligra/Sheets`
3. secours2 : `/boot/system/apps/Atomo123/Atomo123`

Sans argument, `xlsx` ouvre le programme sans fichier chargé. Aucune
vérification du type de fichier n'est faite sur `file$`. Le programme démarre
comme programme externe, et le contrôle et le focus reviennent au programme
RenkuBASIC. `xlsx` renvoie 0 en cas de succès et 1 en cas d'échec. Il renvoie
aussi 1 si aucun programme de la liste n'existe ; `x = xlsx` est valide.

```basic
x = xlsx "sheet.xlsx"
```

## pptx

`pptx file$` ouvre `file$` dans le premier programme de sa liste qui existe :

1. préféré : `/boot/system/apps/LibreOffice/LibreOffice Impress`
2. secours1 : `/boot/system/apps/Calligra/Stage`

Sans argument, `pptx` ouvre le programme sans fichier chargé. Aucune
vérification du type de fichier n'est faite sur `file$`. Le programme démarre
comme programme externe, et le contrôle et le focus reviennent au programme
RenkuBASIC. `pptx` renvoie 0 en cas de succès et 1 en cas d'échec. Il renvoie
aussi 1 si aucun programme de la liste n'existe ; `x = pptx` est valide.

```basic
x = pptx "slides.pptx"
```

## odt

`odt file$` ouvre `file$` dans le premier programme de sa liste qui existe :

1. préféré : `/boot/system/apps/LibreOffice/LibreOffice Writer`
2. secours1 : `/boot/system/apps/Calligra/Words`
3. secours2 : `/boot/system/apps/PureWriter/PureWriter`
4. secours3 : `/boot/system/apps/Zwriter`

Sans argument, `odt` ouvre le programme sans fichier chargé. Aucune
vérification du type de fichier n'est faite sur `file$`. Le programme démarre
comme programme externe, et le contrôle et le focus reviennent au programme
RenkuBASIC. `odt` renvoie 0 en cas de succès et 1 en cas d'échec. Il renvoie
aussi 1 si aucun programme de la liste n'existe ; `x = odt` est valide.

```basic
x = odt "document.odt"
```

## ods

`ods file$` ouvre `file$` dans le premier programme de sa liste qui existe :

1. préféré : `/boot/system/apps/LibreOffice/LibreOffice Calc`
2. secours1 : `/boot/system/apps/Calligra/Sheets`
3. secours2 : `/boot/system/apps/Atomo123/Atomo123`

Sans argument, `ods` ouvre le programme sans fichier chargé. Aucune
vérification du type de fichier n'est faite sur `file$`. Le programme démarre
comme programme externe, et le contrôle et le focus reviennent au programme
RenkuBASIC. `ods` renvoie 0 en cas de succès et 1 en cas d'échec. Il renvoie
aussi 1 si aucun programme de la liste n'existe ; `x = ods` est valide.

```basic
x = ods "sheet.ods"
```

## odp

`odp file$` ouvre `file$` dans le premier programme de sa liste qui existe :

1. préféré : `/boot/system/apps/LibreOffice/LibreOffice Impress`
2. secours1 : `/boot/system/apps/Calligra/Stage`

Sans argument, `odp` ouvre le programme sans fichier chargé. Aucune
vérification du type de fichier n'est faite sur `file$`. Le programme démarre
comme programme externe, et le contrôle et le focus reviennent au programme
RenkuBASIC. `odp` renvoie 0 en cas de succès et 1 en cas d'échec. Il renvoie
aussi 1 si aucun programme de la liste n'existe ; `x = odp` est valide.

```basic
x = odp "slides.odp"
```

## odg

`odg file$` ouvre `file$` dans le premier programme de sa liste qui existe :

1. préféré : `/boot/system/apps/LibreOffice/LibreOffice Draw`
2. secours1 : `/boot/system/apps/Calligra/Karbon`

Sans argument, `odg` ouvre le programme sans fichier chargé. Aucune
vérification du type de fichier n'est faite sur `file$`. Le programme démarre
comme programme externe, et le contrôle et le focus reviennent au programme
RenkuBASIC. `odg` renvoie 0 en cas de succès et 1 en cas d'échec. Il renvoie
aussi 1 si aucun programme de la liste n'existe ; `x = odg` est valide.

```basic
x = odg "drawing.odg"
```

## xcf

`xcf file$` ouvre `file$` dans GIMP. Sans argument, `xcf` ouvre GIMP sans
fichier chargé. Aucune vérification du type de fichier n'est faite sur `file$`.
GIMP démarre comme programme externe, et le contrôle et le focus reviennent au
programme RenkuBASIC. `xcf` renvoie 0 en cas de succès et 1 en cas d'échec. Il
renvoie aussi 1 si `gimp` ne peut pas démarrer ; `x = xcf` est valide.

```basic
x = xcf "image.xcf"
```

## psd

`psd file$` ouvre `file$` dans GIMP. Sans argument, `psd` ouvre GIMP sans
fichier chargé. Aucune vérification du type de fichier n'est faite sur `file$`.
GIMP démarre comme programme externe, et le contrôle et le focus reviennent au
programme RenkuBASIC. `psd` renvoie 0 en cas de succès et 1 en cas d'échec. Il
renvoie aussi 1 si `gimp` ne peut pas démarrer ; `x = psd` est valide.

```basic
x = psd "image.psd"
```

## Mots réservés [mots-reserves]

Chaque nom de commande et de fonction est un mot-clé et ne peut pas servir de nom
de variable. La liste complète est dans l'[Annexe A](Annexe-A.html) ; les noms
sur lesquels on trébuche le plus facilement sont `to`, `at`, `color`, `count`,
`text`, `line`, `set`, `get`, `send`, `save`, `new`, `add`, `remove`, `sort`,
`select`, `expand`, `collapse` et `scale`, qui ressemblent à des mots ordinaires
jusqu'à ce que le compilateur les refuse comme variables.

Les noms de fonction finissant par `$` sont distincts des noms numériques : `get`
et `get$` sont deux fonctions différentes, et une variable peut s'appeler
`getter$` parce que ce n'est pas un mot-clé.

Certains identificateurs qui ressemblent à des variables sont aussi réservés :
`argument`, `debug`, `fatal`, `infolevel`, `library`, `main`, `note`, `os`,
`screen`, `screenheight`, `screenwidth`, `version`, `warning`, plus les noms de
touches renvoyés par `inkey$` et `keyboard message$()` comme `up`, `down`, `left`,
`right`, `home`, `end`, `ins`, `del`, `esc`, `enter`, `backspace`, `tab`,
`scrnup`, `scrndown` et de `f1` à `f24`.

## Bricoles

- `to` est à la fois la borne supérieure des boucles `for` et le séparateur entre
  deux points dans les commandes de dessin :
  `draw line 10,10 to 100,100, "Main"`.
- `;` à la fin de `print` supprime le saut de ligne ; `,` passe à la tabulation
  suivante.
- `\--` comme seul argument d'une entrée de menu ou de menu contextuel est une
  ligne de séparation.
- Un programme peut commencer par une ligne shebang,
  `\#!/boot/system/bin/renkubasic`, pour être exécuté directement depuis un
  Terminal ; le `\#` doit être le premier caractère.

---------------------------------------------------------------

[Retour à l'index](./index.html)

