# 9\. Alertes et panneaux de fichiers

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](./index.html)

---------------------------------------------------------------


Deux commandes mettent à l'écran une fenêtre standard de RenkuOS sans que vous
gériez vous-même une fenêtre : `alert` et `filepanel`.

## alert

`alert text$, button$, type$` montre un message avec un bouton et attend qu'il
soit fermé. Le type choisit l'icône à gauche : `"none"`, `"info"`, `"idea"`,
`"warning"` ou `"stop"`.

```basic
alert "All your base are belong to us.", "Ok", "warning"
```
La deuxième forme montre jusqu'à trois boutons et renvoie le numéro du bouton
pressé, en comptant depuis la gauche. Passez `""` pour un bouton qui ne doit pas
apparaître ; le bouton le plus à droite a toujours le focus.

```basic
choice = alert "Save before quitting?", "Save", "Discard", "Cancel", "info"
print "You chose button ", choice
```
![alert](../manual-images/9.0.png)

Utilisez `warning` et `stop` pour les choses qui peuvent mal tourner et ont déjà
mal tourné, mettez le choix inoffensif (Cancel) dans le bouton le plus à droite
qui a le focus, et écrivez des phrases entières avec des libellés de bouton
courts et une majuscule initiale.

## filepanel

`filepanel mode$, title$, directory$` ouvre le sélecteur de fichiers standard de
RenkuOS et renvoie le chemin choisi, ou `""` si l'utilisateur a annulé. Il
n'ouvre, ne lit et n'enregistre rien lui-même.

Le mode décide de ce qui peut être choisi :


|Mode                     |Permet                                                                   |
|---|---|
|`"load-file"`            |choisir un fichier                                                         |
|`"load-directory"`       |choisir un dossier                                                    |
|`"load-file-and-directory"`|choisir l'un ou l'autre                                                         |
|`"save-file"`            |choisir un fichier existant ou taper un nouveau nom (demande avant d'écraser)|

Le troisième argument est le dossier où le panneau démarre ; un dossier non
valide fait revenir à `/boot/home`. Pour `"save-file"`, un quatrième argument
peut donner un nom de fichier suggéré, et un quatrième argument vide est
nécessaire pour les modes de chargement afin que la localisation fonctionne.

```basic
file$ = filepanel "load-file", "Open File", "/boot/home", ""
if (file$ <> "") print "You chose ", file$
file$ = filepanel "save-file", "Save File", "/boot/home", "untitled.txt"
```
![filepanel](../manual-images/9.1.png)

Les appels se bloquent jusqu'à ce que l'utilisateur ait fini. Mettez-les dans la
boucle de messages d'une fenêtre, où l'appui sur un bouton demande le fichier :

```basic
window open 100,100 to 300,200, "Panel", "Panel"
button 10,10 to 190,30, "Open", "Open a file...", "Panel"
while (not quitting)
    if (instr(message$, "Open")) file$ = filepanel "load-file", "Open", "", ""
    if (instr(message$, "_QuitRequested")) quitting = true
wend
```

## notify

`notify text$` envoie une notification par le service de notifications de
RenkuOS. Les notifications disparaissent après dix secondes ou quand on clique
dessus. Sans texte, ou si la notification n'a pas pu être envoyée, `notify`
renvoie 1 ; en cas de succès, il renvoie 0. `notify "..."` et
`x = notify "..."` sont tous deux valides.

```basic
x = notify "The download has finished."
```
---------------------------------------------------------------

[Retour à l'index](./index.html)

