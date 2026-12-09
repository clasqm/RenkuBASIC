# Sous-programmes natifs de RenkuBASIC

**Utilisent diverses routines BASIC**

Ces sous-programmes sont écrits en BASIC et ne demandent aucun utilitaire
externe, sauf dans quelques cas `tput`, qui fait partie de `ncurses` et qui est
installé par défaut sur RenkuOS, et quelques autres utilitaires GNU courants.

Pour utiliser cette bibliothèque, mettez ces commandes tôt dans votre code :  
`import stdlib_core`  
`import stdlib_native`

--------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](../index.html)

---------------------------------------------------------------
## ArraySort()
Trie un tableau numérique à UNE dimension

**Usage** : `ArraySort(a())`

N'essayez pas a() = ArraySort(a()), cela ne marchera pas.  
Votre tableau devrait être global - j'ai eu des résultats incohérents avec des tableaux locaux.

## ArraySort$()
Trie un tableau de chaînes à UNE dimension (sans distinguer les majuscules)

**Usage** : `ArraySort$(a$())`

N'essayez pas a$() = ArraySort$(a$()), cela ne marchera pas.  
Votre tableau devrait être global - j'ai eu des résultats incohérents avec des tableaux locaux.

## BoxHat (Kolumn, Row, Label$)

Dessine un « chapeau » (en général) au-dessus d'un `box` qui ressemble à l'onglet
de titre de RenkuOS - il sera toujours noir sur jaune, pour s'harmoniser avec les
onglets de RenkuOS eux-mêmes.

Cette routine est déjà comprise dans les commandes « box » natives de cette
bibliothèque, mais elle est disponible pour vos propres constructions.

**Usage** : `BoxHat (Kolumn, Row, Label$)`  
- *Row* : Où commencer le chapeau depuis le haut, à partir de 1  
- *Kolumn* : Où commencer le chapeau depuis la gauche, à partir de 1  
- *Label$* : Texte à afficher  

## Capitalize$()

Met en majuscule la première lettre de chaque mot d'une chaîne, après avoir
d'abord tout converti en minuscules

Adapté d'une routine QBASIC de Matthew R. Usner

**Usage :** Capitalize$(Orig$)

**Exemple**

```
import stdlib_native
print Capitalize$("this is a CLEAR case of capitalization")
```

Accepte aussi `Capitalise$()` mais seulement en CamelCase.

## ColorSelector()

Affiche une boîte native de choix de couleur.

À la différence des sélecteurs de couleur de Kdialog, Shanty etc., ce sélecteur
natif ne gère que les couleurs que `RenkuBASIC` sait gérer. Les combinaisons
absurdes comme du texte noir sur fond noir ne sont PAS acceptées.

La routine produit un code que vous pouvez ensuite passer à `PrintInColor()`
ou à `PrintAtInColor()`.

**Usage :** `a = ColorSelector()`

**Renvoie :** une variable numérique que d'autres routines peuvent interpréter

**Exemple**

```
import stdlib_core: import stdlib_native
clear screen
a = ColorSelector()
b$ = LoremIpsum$()
clear screen
PrintInColor(a, b$) 
PrintAtInColor(0,10, 32, b$) 
inkey$
```

![](imgs/native_color_selector.png)

Si vous connaissez déjà le code, ou si votre utilisateur l'a choisi,
vous pouvez le passer à la routine et sauter le sélecteur :

`a = ColorSelector(32)`

Dans ce cas, passer 0 relance le sélecteur

Vous pouvez aussi utiliser `ColourSelector()`, mais seulement en CamelCase.

## CountIn()

Renvoie combien de fois une sous-chaîne `LookFor$` se trouve dans la chaîne `String$`.

**Usage :** CountIn(Search$, LookFor$, ignorecase)

`ignorecase` : 1 pour une recherche sans distinguer les majuscules, 0 (ou omis) pour la distinguer.

**Exemple**

```
import stdlib_native
print CountIn("AbracadabraABRACADABRA", "ra") // case-sensitive
print CountIn("AbracadabraABRACADABRA", "ra",1) // case-insensitive
```

Adapté d'une routine QuickBASIC de Matthew R. Usner

## Dissolve()

Un autre moyen de nettoyer l'écran

**Usage :** Dissolve(waitfor)

* `waitfor` : un facteur de ralentissement, en dix-millièmes de seconde. Valeur minimale 1, par défaut 5.

**Exemple :**

```
import stdlib_core: import stdlib_native: clear screen
for f = 1 to 5: LoremIpsum(): next f: wait 2
Dissolve(4): inkey$: exit
```
Inspiré d'une routine QuickBASIC de Matthew R. Usner, même s'il ne reste pas
beaucoup de son code ici.

## HollowBox ()

Dessine à l'écran une boîte vide de style RenkuOS.

**Usage** : `HollowBox (Kolumn, Row, Width, Height, BoxColor$, Bordercolor$, Label$)`
- *Row* : 			Où commencer la boîte depuis le haut, à partir de 1 - laissez de la place pour l'onglet jaune !
- *Kolumn* :		Où commencer la boîte depuis la gauche, à partir de 1
- *Width* :		Largeur de la boîte - utilisez TerminalWidth pour être sûr de ne pas
					écrire au-delà du bord droit du terminal
- *Height* :		Hauteur de la boîte - utilisez TerminalHeigh pour être sûr de ne pas
					écrire au-delà du bord inférieur du terminal
- *BoxColor$* :		La couleur de la boîte
- *BorderColor$* :	La couleur de la bordure - Ces couleurs sont disponibles : "black", "blue", "green", "cyan", "red", "magenta", "white" et "reverse".
- *Label$* :  		L'étiquette de l'onglet jaune. Mettez une chaîne vide si vous ne voulez pas d'onglet.

Exemple :

```
#!  renkubasic
clear screen:import stdlib_native
SolidBox (5,5,50,8,"whi", "An example"): inkey$
HollowBox (25, 12, 40,10,"blue", "red", "Another example") : inkey$
```
![](imgs/native_hollowbox.png)

## InfoBox()

Affiche une boîte avec un texte informatif

Le texte est toujours coupé à 45 colonnes et centré sur le Terminal.
Le widget se redimensionne en hauteur selon le contenu, mais le Terminal de votre
utilisateur peut n'être que 80x25. Vous avez environ 900 caractères à votre
disposition - n'y mettez pas Guerre et Paix !

**Usage** : `InfoBox(text$, label$)`

- `text$` : Le texte à mettre en forme
- `label$` : L'étiquette de l'onglet de titre du widget. Mettez une chaîne vide si vous ne voulez pas d'onglet.

**Exemple :**

```
import stdlib_native: clear screen
a$ = "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum."
InfoBox(a$, "Lorem Ipsummmmm...")
inkey$ : exit
```

![](imgs/native_infobox.png)

## InvertString$()

"12345" renvoie "54321"

Adapté d'une routine QuickBASIC de Matthew R. Usner

**Usage** : `a$ = InvertString$(StringToInvert$)`

**Exemple** : `clear screen: print InvertString$ ("abcdefghijklmnopqrstuvwxyz")`

## PrintAtInColor()

Affiche une chaîne avec les couleurs indiquées à un endroit précis

Cette routine utilise le code de couleur obtenu de `ColorSelector()`
ou vous pouvez donner le code à la main à ce moment

**Usage :** PrintAtInColor(x,y, code, text$)

**Exemple :** voir `ColorSelector()`

Vous pouvez aussi utiliser `PrintAtInColour()`, mais seulement en CamelCase.

## PrintCentered()

Affiche une chaîne centrée horizontalement sur l'écran, à la position verticale
actuelle du curseur.

Cela suppose que votre curseur est sur la marge de gauche.

Notez que toute la ligne sera écrasée.

**Usage :** `PrintCentered(astring$, revprint)`

* `revprint` : 0 (ou omis) pour un affichage normal, 1 pour un affichage inversé

Tout autre code pour `revprint` sera interprété comme un code de couleur obtenu de `ColorSelector()`.

Accepte aussi `PrintCentred()` mais seulement en CamelCase.

**Exemple**

```
clear screen: import stdlib_native
PrintCentered("Abracadabra ABRACADABRA",0)
PrintCentered("Abracadabra ABRACADABRA",1)
PrintCentred("Abracadabra ABRACADABRA",32)

```

![](imgs/native_printcentered.png)

## PrintInColor()

Affiche une chaîne avec les couleurs indiquées à la position actuelle du curseur

Cette routine utilise le code de couleur obtenu de `ColorSelector()`
ou vous pouvez donner le code à la main à ce moment

**Usage :** PrintInColor(code, text$)

**Exemple :** voir `ColorSelector()`

Vous pouvez aussi utiliser `PrintInColour()`, mais seulement en CamelCase.

## PrintRight()

Affiche une chaîne alignée à droite sur l'écran, à la position verticale actuelle
du curseur.

Cela suppose que votre curseur est sur la marge de gauche.

Notez que toute la ligne sera écrasée.

**Usage :** `PrintRight(thestring$, revprint)`

* `revprint` : 0 (ou omis) pour un affichage normal, 1 pour un affichage inversé

Tout autre code pour `revprint` sera interprété comme un code de couleur obtenu de `ColorSelector()`.

**Exemple**

```
clear screen: import stdlib_native
PrintRight("Abracadabra ABRACADABRA",0)
PrintRight("Abracadabra ABRACADABRA",1)
PrintRight("Abracadabra ABRACADABRA",32)

```

![](imgs/native_printright.png)

## Reverse$()

Inverse une chaîne

ABCDE renvoie EDCBA

**Usage :** a$ = Reverse$(Text$)

**Exemple**

```
import stdlib_native
print Reverse$("this is a CLEAR case of reversion")
```

Adapté d'une routine QuickBASIC de Matthew R. Usner

## RotateLeft$()

"1234567890" renvoie "2345678901"

Adapté d'une routine QuickBASIC de Matthew R. Usner

**Usage** : a$ = RotateLeft$(text$)

## RotateRight()

"1234567890" renvoie "0123456789"

Adapté d'une routine QuickBASIC de Matthew R. Usner

**Usage** : a$ = RotateRight$(text$)

## SolidBox()

Dessine à l'écran une boîte pleine de style RenkuOS

**Usage** : `SolidBox (Kolumn, Row, Width, Height, BoxColor$, Label$)`

- *Row* : 			Où commencer la boîte depuis le haut, à partir de 1 - laissez de la place pour l'onglet jaune !
- *Kolumn* :	Où commencer la boîte depuis la gauche, à partir de 1
- *Width* :	Largeur de la boîte - utilisez TerminalWidth pour être sûr de ne pas
				écrire au-delà du bord droit du terminal
- *Height* :	Hauteur de la boîte - utilisez TerminalHeight pour être sûr
- *BorderColor$* :	La couleur de la bordure - Ces couleurs sont disponibles : "black", "blue", "green", "cyan", "red", "magenta", "white" et "reverse".
- *Label$* :  		L'étiquette de l'onglet jaune. Mettez une chaîne vide si vous ne voulez pas d'onglet.

ÉCHOUE si le terminal est plus petit que 80x25. Désolé, mais je dois supposer des
dimensions raisonnables ici. Vous voudrez peut-être afficher un avis demandant à
l'utilisateur de redimensionner son terminal.

Exemple :

```
#!  renkubasic
clear screen:import stdlib_native
SolidBox (5,5,50,8,"whi", "An example"): inkey$
```
![](imgs/native_solidbox.png)

## ShadowBox()

Une boîte sans chapeau en couleur INVERSE, utilisée pour créer une « ombre ».

J'aime la mienne une cellule plus bas et deux à droite de la boîte normale qui
sera dessinée par-dessus, mais expérimentez et voyez ce qui marche pour vous.

Rend mieux sur les fonds clairs

**Usage** : `ShadowBox(Kolumn, Row, Width, Height)`

**Exemple**

```
#!  renkubasic
import stdlib_native: clear screen
ShadowBox (7,6,50,8)
SolidBox (5,5,50,8,"cyan", "An example"): inkey$
```

![](imgs/native_shadowbox.png)

## SlideL2RBottom()

Fait glisser du texte de gauche à droite en partant du bas à gauche

**Usage :** `SlideL2RBottom(text$, inverse, delay)`

`text$` : texte à faire glisser
`inverse` : 0 pour un texte normal, 1 pour des couleurs inversées
`delay` : attente entre les lettres. Par défaut : 0,1 seconde

**NOTE** : Cette routine ne glisse pas jusqu'à la toute dernière cellule en bas à
droite, pour éviter que la ligne de texte ne défile vers le haut

## SlideL2RTop()
Fait glisser du texte de gauche à droite en partant du haut à gauche
## TeleType()

Écrit le texte lentement

Affiche le texte un caractère à la fois en partant de la position actuelle du
curseur. L'attente entre deux caractères se mesure en millisecondes (millièmes de
seconde (une attente de 1000 = 1 seconde). Si une valeur de zéro ou moins est
donnée, l'attente par défaut est de 50/1000 de seconde. Si une touche est pressée
pendant le SUB, le reste de la chaîne est affiché sans attente.

**Usage :** TeleType(Text$, Delay)

+ `Text$` : texte à écrire
+ `Delay` : attente en millisecondes (par défaut 50)


**Exemple**

```
import stdlib_core: import stdlib_native: clear screen
a$ = LoremIpsum$()
TeleType(a$, 200)
TeleTypePlus(a$, 200)
inkey$
```
Adapté d'une routine QuickBASIC de Matthew R. Usner

## TeleTypePlus()

Écrit le texte lentement

Comme TeleType ci-dessus, mais renforce l'illusion qu'un humain écrit à l'autre
bout en ajoutant des attentes supplémentaires pour les espaces et la
ponctuation. C'est une chose subtile.

## TextBox()

Affiche un fichier texte

Cette commande affiche un fichier texte avec
`less`, et `more` comme solution de repli.

Demande que la bibliothèque `stdlib_files` soit chargée

**Usage :** `TextBox(filename$)`

**Exemple**

```
import stdlib_core: import stdlib_native: import stdlib_files: clear screen
TextBox("/boot/home/Nextcloud/RenkuBASIC/data/RenkuBASIC/libs/stdlib_native.yab")
```

## TextInputBottom$()

Crée un widget en bas du terminal où l'utilisateur peut écrire une réponse

**Usage :** a$ = TextInputBottom$(text$, label$)

- `text$` : Le texte ou la question à afficher dans le widget
- `label$` : L'étiquette de l'onglet jaune. Mettez une chaîne vide si vous ne voulez pas d'onglet.

**Exemple**

```
import stdlib_native: clear screen
b$ = "The routines in this library try to provide homegrown equivalents to the shanty or hdialog ones. "
b$ = b$ + "You just suply the prompt and the dialog is created for you. "
b$ = b$ + "How does this way of getting a line of text stack up to Shanty or hdialog?"
a$ = TextInputBottom$(b$, "The question is ...")
print at (0,0) a$
inkey$:exit
```

![](imgs/native_textinputbottom.png)

## TextInputTop$()

Crée un widget en haut du terminal où l'utilisateur peut écrire une réponse.

**Usage :** a$ = TextInputTop$(text$)

- `text$` : Le texte ou la question à afficher dans le widget

Ce widget n'a jamais d'étiquette jaune. J'ai essayé, mais cela avait l'air idiot.

**Exemple**

```
import stdlib_native: clear screen
b$ = "The routines in this library try to provide homegrown equivalents to the shanty or hdialog ones. "
b$ = b$ + "You just suply the prompt and the dialog is created for you. "
b$ = b$ + "How does this way of getting a line of text stack up to Shanty or hdialog?"
a$ = TextInputTop$(b$)
print at (0,20) a$;
inkey$:exit

```

![](imgs/native_textinputtop.png)

## TodaysDate$()

Présente la date actuelle dans un format plus agréable pour les humains.

Désolé, cela ne marche qu'en anglais, mais si vous voulez m'envoyer
des traductions, faites-le.

**Usage** : `TodaysDate$(form)`

Si `form` vaut zéro (ou est omis), le résultat est
dans un format alphanumérique mixte. Cela a probablement
un nom.

```
print TodaysDate$(0)

Sunday, the 3rd of August, 2025
```

Si `form` a une autre valeur, la date est entièrement
traduite en mots. Cela peut être un peu plus lent.

```
Print TodaysDate$(1)

Sunday, the third of August, 2025
```

## TriggerStrip()

Met une bande d'une ligne en bas du Terminal, avec jusqu'à quatre « boutons »

Elle peut aussi avoir une deuxième bande facultative au-dessus, avec des
instructions.

**Usage :** `TriggerStrip(instructions$, trigger1$, trigger2$, trigger3$, trigger4$)`

- `instructions$` : Si elle est présente, elle sert à créer une deuxième bande au-dessus des boutons avec des instructions courtes.
- de `trigger1$` à `trigger4$` : Le texte des `boutons` ; si vous n'en avez pas besoin de quatre, par exemple si vous avez un seul bouton OK, vous pouvez laisser les autres comme chaînes vides, en partant du fond !

**Exemples**

`TriggerStrip()` peut s'utiliser seule

```
import stdlib_native: clear screen
TriggerStrip("How likely are you to use this widget?", "Certain", "Probably", "Possibly", "")
inkey$
```

![](imgs/native_triggerstrip.png)

ou elle peut s'utiliser avec `InfoBox`

```
import stdlib_native: clear screen
abouttstrip$ = "The TriggerStrip routine puts a one-line strip at the bottom of the Terminal, "
abouttstrip$ = abouttstrip$ + "with up to four 'buttons'. It can also have "
abouttstrip$ = abouttstrip$ + "an optional second strip above it with instructions. "
abouttstrip$ = abouttstrip$ + "How likely are you to use this widget?"
InfoBox(abouttstrip$, "About TriggerStrip$")
TriggerStrip("", "Certain", "Probably", "Possibly", "Unlikely")
inkey$
```

![](imgs/native_triggerstripinfobox.png)



---------------------------------------------------------------

[Retour à l'index](../index.html)

