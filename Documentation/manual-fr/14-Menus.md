# 14\. Menus

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](./index.html)

---------------------------------------------------------------

Une fenêtre peut porter une barre de menus. Les menus se construisent entrée par
entrée : le premier appel à `menu` crée la barre, les appels suivants ajoutent des
entrées au même menu ou à un nouveau, et chaque entrée envoie un message quand on
la choisit.

## menu

`menu head$, item$, shortcut$, view$` ajoute `item$` au menu `head$` sur `view$`.
Une entrée `"--"` est une ligne de séparation. Le raccourci est une lettre,
précédée facultativement de `S` (Shift), `C` (Control) ou `O` (Option) ; la touche
de commande (en général Alt) en fait toujours partie. `"Q"` est Alt-Q et `"SQ"`
est Shift-Alt-Q. Les combinaisons `"SO"`, `"SC"` et `"SCO"` ne sont pas prises en
charge.

Une entrée choisie envoie `view$:head$:item$`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
menu "File", "About...", "", "Main"
menu "File", "--", "", "Main"
menu "File", "Quit", "Q", "Main"
if (message$ = "Main:File:Quit|") print "quit chosen"
```
![menu](../manual-images/14.0.png)

Ce n'est vraiment, vraiment pas le lieu pour réinventer la roue. Utilisez les
têtes de menu conventionnelles (`File`, `Edit`, `View`, `Help`) et les raccourcis
habituels : Alt-N nouveau, Alt-O ouvrir, Alt-S enregistrer, Alt-W fermer, Alt-Q
quitter, Alt-Z annuler, Alt-X couper, Alt-C copier, Alt-V coller, Alt-A tout
sélectionner, Alt-F chercher, Alt-G chercher encore, Alt-H aide et Alt-P
imprimer. Une entrée qui ouvre une boîte de dialogue finit par trois points ; une
entrée qui agit tout de suite non. Le reste de votre programme peut être aussi
novateur et avant-gardiste que vous voulez, mais laissez à l'utilisateur son
système de menus conventionnel.

## menu set

`menu set head$, radio, view$` met tout un menu en mode radio, où une seule entrée
reste marquée. `menu set head$, item$, option$, view$` change une entrée :
`"Disable"`, `"Enable"`, `"Mark"` ou `"Plain"`.

```basic
menu "Tools", "Grid", "", "Main"
menu "Tools", "Rulers", "", "Main"
menu set "Tools", "Grid", "mark", "Main"
menu set "Tools", "Rulers", "disable", "Main"
```
En mode radio, vous devez marquer vous-même la première entrée ; ensuite les
choix de l'utilisateur remplacent la marque.

```basic
menu set "Tools", true, "Main"
```
## submenu

`submenu head$, item$, subitem$, shortcut$, view$` ajoute `subitem$` sous `item$`
dans le menu `head$`, en créant chaque niveau manquant. `"--"` crée un
séparateur. Une sous-entrée choisie envoie `view$:head$:item$:subitem$`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
submenu "File", "Alerts", "Info...", "", "Main"
submenu "File", "Alerts", "Warning...", "", "Main"
if (message$ = "Main:File:Alerts:Info...|") print "info chosen"
```
## ![submenu](../manual-images/14.1.png)

**submenu set**

`submenu set head$, item$, radio, view$` fait du sous-menu un groupe radio ;
`submenu set head$, item$, subitem$, option$, view$` désactive, active, marque ou
démarque une entrée.

```basic
submenu set "File", "Alerts", true, "Main"
submenu set "File", "Alerts", "Warning...", "disable", "Main"
```
## subsubmenu

`subsubmenu head$, item$, subitem$, subsubitem$, shortcut$, view$` ajoute un
troisième niveau. Une entrée choisie envoie
`view$:head$:item$:subitem$:subsubitem$`.

```basic
window open 100, 100 to 400, 300, "Main", "Main"
subsubmenu "File", "Alerts", "Types", "Info...", "", "Main"
if (message$ = "Main:File:Alerts:Types:Info...|") print "info chosen"
```
## ![subsubmenu](../manual-images/14.2.png)

Subsubmenu est un membre assez récent de la famille. Vous voudrez peut-être
l'utiliser avec parcimonie.

**subsubmenu set**

`subsubmenu set head$, item$, subitem$, radio, view$` met le troisième niveau en
mode radio ; la forme à six arguments change une entrée :

```basic
subsubmenu set "File", "Alerts", "Types", true, "Main"
subsubmenu set "File", "Alerts", "Types", "Info...", "mark", "Main"
```
## Raccourcis et localisation

Les raccourcis affichés dans les menus sont ceux qu'on peut découvrir :
l'utilisateur les voit et n'a pas à les retenir. `shortcut` (voir le
[chapitre 10](10-Fenetres.html#shortcut)) sert aux combinaisons de touches sans
entrée de menu.

Quand `localize` est actif (voir le
[chapitre 8](08-Interactions_avec_le_systeme.html#localisation)), les messages de
menu arrivent traduits. Comparez-les avec `translate$()` pour que le programme
fonctionne dans toutes les langues :

```basic
localize
window open 100, 100 to 300, 200, "Main", "Main"
menu "File", "Quit", "Q", "Main"
if (message$ = translate$("Main:File:Quit") + "|") print "quit"
```
Les raccourcis qu'on ne peut pas découvrir peuvent être un cauchemar pour
l'interface. Si vous devez en utiliser, prenez soin d'écrire une bonne
documentation.

**popupmenu**

`popupmenu x, y, items$, view$` ouvre un menu à une position et attend un choix.
Les éléments sont séparés par `|`, et `\--` crée un séparateur. La fonction
renvoie l'entrée choisie ou `""` si l'utilisateur a cliqué ailleurs. Les
sous-menus, le mode radio et les marques ne sont pas disponibles dans un menu
contextuel.

```basic
window open 100, 100 to 300, 300, "Main", "Main"
button 10, 10 to 100, 30, "Popup", "Popup", "Main"
do
    if (instr(message$, "Popup")) chosen$ = popupmenu 10, 31, "About...|--|Quit", "Main"
    print chosen$
loop
```
Donnez à l'utilisateur un indice qu'un menu contextuel existe, par exemple une
petite flèche sur le bouton qui l'ouvre ou, comme dans cet exemple, un vrai
bouton.

![popup](../manual-images/14.3.png)

---------------------------------------------------------------
[Retour à l'index](./index.html)

