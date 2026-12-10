# 10\. Fenêtres

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](./index.html)

---------------------------------------------------------------

Un programme RenkuBASIC avec une interface graphique ouvre une ou plusieurs
fenêtres, y met des widgets et des dessins, puis lit des messages dans une
boucle.

## window open

`window open x1, y1 to x2, y2, id$, title$` ouvre une fenêtre aux coordonnées
d'écran `(x1, y1)` avec son coin en bas à droite à `(x2, y2)`. `id$` donne un nom
à la fenêtre pour toutes les commandes suivantes ; la fenêtre est aussi une vue
et on peut y dessiner ou la remplir de widgets. `title$` est le texte de
l'onglet et peut être vide.

```basic
window open 100, 100 to 400, 300, "Main", "My first window"
sleep 10
window close "Main"
```
![Ma première fenêtre](../manual-images/10.0.png)

Rien ne s'affiche tant que le programme n'a pas donné à la fenêtre la possibilité
de se dessiner. Appeler `message$` le fait (voir plus bas) ; une commande `sleep`
marche aussi.

Si une fenêtre a beaucoup à dessiner au démarrage, vous pouvez l'ouvrir hors
écran avec des coordonnées négatives, la remplir, puis la déplacer à sa place
avec `window set ..., "MoveTo", x, y`.

## window close

`window close id$` ferme une fenêtre et supprime tout ce qu'elle contient :
widgets, vues et dessins. Leurs id deviennent invalides et les utiliser est une
erreur, donc retirez-les aussi de votre liste.

```basic
window open 300, 300 to 500, 420, "Small", "Small"
window close "Small"
```
## window count

`window count` renvoie le nombre de fenêtres ouvertes de votre application.

```basic
window open 100, 100 to 200, 200, "One", "One"
window open 300, 100 to 400, 200, "Two", "Two"
print window count
```
Affiche `2`.

## window get

`window get id$, option$` renvoie une propriété d'une fenêtre. Les options sont :


|Option                           |Renvoie                                 |
|---|---|
|`"Position-X"`, `"Position-Y"`   |coin en haut à gauche par rapport à l'écran|
|`"Width"`, `"Height"`            |taille actuelle                            |
|`"Minimum-Width"`, `"Minimum-Height"`|taille minimale permise                   |
|`"Maximum-Width"`, `"Maximum-Height"`|taille maximale permise                    |
|`"Exists"`                       |1 si la fenêtre existe, 0 sinon        |
|`"Minimized-To-Deskbar"`         |1 si la fenêtre est réduite            |

```basic
window open 100, 100 to 300, 300, "Main", "Main"
print window get "Main", "Width"
print window get "Main", "Exists"
```
## window set

`window set id$, option$`, avec des nombres ou une valeur facultatifs, change
l'aspect et le comportement d'une fenêtre.

Options sans arguments :


|Option                             |Effet                                       |
|---|---|
|`"Activate"`, `"Deactivate"`       |met la fenêtre au premier plan ou la renvoie derrière|
|`"Minimize"`                       |réduit, ou rétablit une fenêtre réduite      |
|`"Maximize"`                       |agrandit la fenêtre                              |
|`"Enable-Updates"`, `"Disable-Updates"`|active ou désactive les mises à jour du dessin               |

Options avec `x, y` : `"ResizeTo"`, `"MoveTo"`, `"MinimumTo"`, `"MaximumTo"`.

```basic
window set "Main", "MinimumTo", 200, 150
window set "Main", "MoveTo", 50, 50
```
Options avec une valeur de chaîne :

- `"Look"` : `"Document"`, `"Titled"` (par défaut), `"Floating"`, `"Modal"`,
  `"Bordered"`, `"No-Border"` ;
- `"Feel"` : `"Normal"` (par défaut), `"Modal-App"`, `"Modal-All"`,
  `"Floating-App"`, `"Floating-All"` ;
- `"Flags"` : une combinaison quelconque de `"Not-Closable"`, `"Not-Zoomable"`,
  `"Not-Minimizable"`, `"Not-H-Resizable"`, `"Not-V-Resizable"`,
  `"Not-Resizable"`, `"Accept-First-Click"`, ou `"Reset"` ;
- `"Workspace"` : `"Current"` (par défaut) ou `"All"` ;
- `"Title"` : le nouveau titre.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
window set "Main", "Look", "Document"
window set "Main", "Flags", "Not-Resizable"
window set "Main", "Title", "Renamed"
```
Une fenêtre `"Modal-All"` bloque tout le système ; évitez-la sauf si le programme
en a vraiment besoin.

## pcworkspaces

`pcworkspaces` renvoie le nombre d'espaces de travail configurés dans le système.

```basic
print "You have ", pcworkspaces, " workspaces"
```
## Messages

### message$

`message$` renvoie les messages arrivés depuis le dernier appel, comme une seule
chaîne dont les parties sont séparées par `|`. Elle ne se bloque jamais ; quand
rien ne s'est passé elle renvoie `""`. L'appel vide la file, donc un message ne
se voit qu'une fois - gardez-le ou découpez-le tout de suite.

Les messages que vous devriez gérer :


|Message                         |Signification                                          |
|---|---|
|`_QuitRequested`                |on a demandé à l'application de quitter                |
|`id$:_QuitRequested`            |le bouton de fermeture de la fenêtre a été pressé            |
|`id$:_Activated`, `id$:_Deactivated`|la fenêtre a pris ou perdu le focus                  |
|id et valeur d'un widget             |un widget a été utilisé (voir les chapitres 12 et 13)       |
|`_Scripting:...`                |un message d'un autre programme (voir `message send`)|

Voici la boucle recommandée : découpez la chaîne entière en jetons et traitez
chaque partie.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
dim m$(8)
while (not quitting)
    for i = 1 to token(message$, m$(), "|")
        if (m$(i) = "Main:_QuitRequested" or m$(i) = "_QuitRequested") quitting = true
    next i
wend
window close "Main"
```
`message$` donne aussi aux fenêtres et aux widgets le temps dont ils ont besoin
pour se dessiner, donc un programme graphique devrait l'appeler régulièrement
même quand les messages ne l'intéressent pas.

### message send

`message send signature$, text$` envoie un message à un autre programme
RenkuBASIC, qui le reçoit comme `_Scripting:text$`. Elle renvoie 0 en cas de
succès, ou 1 si le programme n'a pas été trouvé, 2 si sa file est pleine, 3 pour
un délai dépassé et 4 pour d'autres erreurs.

```basic
r = message send "application/x-vnd.myapp", "hello"
print "result: ", r
```
La signature d'un programme est `application/x-vnd.renkubasic-app`, sauf si un
commentaire près du début du fichier (le premier kilooctet) en fixe une. Le
commentaire doit commencer par `#` comme premier caractère de la ligne, ou par
`//`, et le mot `mimetype` est reconnu quelle que soit sa casse :

```basic
#mimetype "application/x-vnd.Pong.yab"
// mimetype "application/x-vnd.myapp"
```
Deux applications ne peuvent pas partager une signature, donc un seul programme
à la fois peut tourner avec celle par défaut. Donnez à chaque programme sa propre
signature dès qu'il doit tourner à côté d'un autre : la classique paire de
programmes de démonstration Ping et Pong le fait en donnant à `Pong.yab` la
signature `application/x-vnd.Pong.yab` et en lui envoyant des messages depuis
`Ping.yab`.

```basic
#mimetype "application/x-vnd.Pong.yab"
window open 400, 100 to 600, 300, "Pong", "Pong"
while (not quitting)
    m$ = message$
    if (instr(m$, "_Scripting")) print "got ", m$
    if (instr(m$, "Quit")) quitting = true
wend
window close "Pong"
```
## Mouse

### ismousein()

`ismousein(view$)` renvoie 1 tant que le pointeur de la souris est au-dessus de
la vue nommée, même si sa fenêtre n'est pas active.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
print ismousein("Main")
```
### mouse message$()

`mouse message$(view$)` renvoie `"x:y:left:middle:right"` avec les coordonnées
relatives à la vue et 1 ou 0 pour chaque bouton.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
dim p$(5)
token(mouse message$("Main"), p$(), ":")
print "mouse at ", p$(1), ",", p$(2)
```
### mouse message$

`mouse message$` sans vue renvoie les mêmes informations précédées du nom de la
vue sous le pointeur : `"view:x:y:left:middle:right"`.

```basic
print mouse message$
```
### mouse set

`mouse set option$` change le pointeur. `"Hide"` le cache, `"Show"` le ramène,
`"Obscure"` le cache jusqu'à ce qu'il bouge, et les options `"CROSSHAIR"`,
`"CROSSHAIR2"`, `"FACE"`, de `"CLOCK1"` à `"CLOCK6"` et `"WAIT"` changent sa
forme.

```basic
mouse set "Hide"
sleep 2
mouse set "Show"
```
## Clavier

### keyboard message$()

`keyboard message$(view$)` renvoie la touche pressée pendant que la vue avait le
focus, ou `""`. Les touches ordinaires se renvoient elles-mêmes, les touches de
fonction renvoient `f1` à `f24`, et les touches spéciales renvoient `enter`,
`backspace`, `del`, `esc`, `pageup`, `pagedown` et `tab`. Donnez d'abord le focus
à la vue, pour ne pas déranger les widgets de texte.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
option set "Main", "Focus", true
print keyboard message$("Main")
```
### shortcut

`shortcut view$, keys$, message$` envoie un message chaque fois qu'une
combinaison de touches est pressée pendant que la vue a le focus. La dernière
lettre est la touche ; `S`, `C` et `O` devant elle ajoutent Shift, Control et
Option. La touche de commande (Alt, ou Control si l'utilisateur les a échangées)
en fait toujours partie. `"B"` est Alt-B, `"SQ"` est Shift-Alt-Q.

```basic
window open 100, 100 to 300, 200, "Main", "Main"
shortcut "Main", "B", "About"
option set "Main", "Focus", true
if (instr(message$, "About")) alert "About this program", "Ok", "info"
```
Alt-X, Alt-C, Alt-V et Alt-A sont les raccourcis du système pour couper, copier,
coller et tout sélectionner, et Alt-W et Alt-Q ferment la fenêtre et quittent le
programme. Ne donnez pas un autre sens à ces combinaisons : `shortcut` sert aux
touches que le système n'utilise pas déjà. Pour les opérations standard, utilisez
des entrées de menu avec les raccourcis conventionnels (voir le
[chapitre 14](14-Menus.html#raccourcis-et-localisation)), parce que l'utilisateur
peut les voir.

---------------------------------------------------------------

[Retour à l'index](./index.html)

