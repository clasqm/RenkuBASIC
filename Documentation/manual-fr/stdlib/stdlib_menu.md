# Sous-programmes pour les menus

**Des routines qui créent des menus à l'écran pour votre programme.**

Ces routines demandent divers utilitaires externes. Les instructions
d'installation sont données dans chaque section.

Pour utiliser cette bibliothèque, mettez cette commande tôt dans votre code :  
`import stdlib_menu`

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](../index.html)

---------------------------------------------------------------

## LotusMenu$()

Crée un menu de style Lotus 1-2-3

Pour les plus jeunes d'entre nous, Lotus 1-2-3 était un tableur de l'époque DOS
qui utilisait un menu horizontal d'une ligne en bas de l'écran. Ce sous-programme
imite cette fonction, mais vous pouvez aussi le placer en haut de l'écran. Ou
vraiment n'importe où.

Ce sous-programme demande l'utilitaire fourni `stdlib_smenu`, un programme qui
crée des menus. Le code source et les conditions de licence sont
[ici](https://github.com/p-gen/smenu).

**Usage** : `a$ = LotusMenu$(Itemlist$)`

- `Itemlist$` :	Une liste d'options de menu d'UN SEUL MOT, séparées par des espaces

Déplacez-vous dans le menu avec les touches flèche gauche et droite,
pressez ENTRÉE pour choisir. L'usage de la souris est désactivé
(le simple clic marchait, le double clic non).

Sinon, pressez / puis tapez le nom de l'entrée jusqu'à ce que la bonne
soit la seule en surbrillance, puis pressez Entrée.

Si les options dépassent la place horizontale disponible, le menu
défile pour compenser.

LotusMenu fonctionne toujours en vidéo inverse, donc la couleur n'est pas une
chose dont vous devez vous soucier.

![](imgs/menu_lotusmenu2.png)

**Exemple** :

```
#!  renkubasic
import stdlib_menu: import stdlib_cursor: clear screen
while(instr(a$,"Exit") = 0)
	CursorHome()
	a$ = LotusMenu$("This is just a demo. Select Exit")
wend
a$ = ""
while(instr(a$,"Exit") = 0)
	CursorBottom()
	a$ = LotusMenu$("This is the second demo. Select Exit")
wend: exit
```

![](imgs/menu_lotusmenu.png)

## Pmenu()

Crée un simple menu déroulant

Ce sous-programme demande l'utilitaire fourni `stdlib_pmenu`, un programme python
qui crée de simples menus déroulants. Le code source et les conditions de licence
sont [ici](https://github.com/sgtpep/pmenu). Utiliser cet utilitaire ajoute
`python3` aux dépendances de votre application.

`Pmenu` nettoie l'écran en affichant son menu, donc préparez-vous à recréer votre
écran.

Une fois créé, l'utilisateur peut se déplacer dans le menu avec les touches
flèche ou simplement taper les options jusqu'à ce qu'il n'en reste qu'une.
ENTRÉE choisit. ESC sort et produit une chaîne vide.

**Usage** : `a$ = Pmenu$ (Title$, Item$)`

- `Title$:` 	Ce qui est affiché au-dessus du menu. Peut contenir plusieurs mots.
- `Item$:` 		Une liste d'entrées de menu d'UN SEUL MOT, séparées par des espaces.

**Exemple** :

```
#!  renkubasic
import stdlib_core: import stdlib_menu: clear screen
print reverse "Press ESC to access the menu": print
for f = 1 to 2: LoremIpsum(): next f
while (m$ <> "esc"): m$ = inkey$ : wend
a$ = Pmenu$( "The Menu!", "File Edit Search View Window Help")
a$ = StripLF$(a$) //get rid of unwanted LF
clear screen: print: print: 
for f = 1 to 2: LoremIpsum(): next f   //recreate screen
Print reverse at (0,0) "   You selected " + a$ + "   "
inkey$: exit
```

![](imgs/menu_pmenu.png)

## PmenuDir()

Crée un simple menu déroulant qui choisit un dossier

Ce sous-programme demande l'utilitaire fourni `stdlib_pmenu`, un programme python
qui crée de simples menus déroulants. Le code source et les conditions de licence
sont [ici](https://github.com/sgtpep/pmenu). Utiliser cet utilitaire ajoute
`python3` aux dépendances de votre application.

`Pmenu` nettoie l'écran en affichant son menu, donc préparez-vous à recréer votre
écran.

Une fois créé, l'utilisateur peut se déplacer dans le menu avec les touches
flèche ou simplement taper les options jusqu'à ce qu'il n'en reste qu'une.
ENTRÉE choisit. ESC sort et produit une chaîne vide.

**Usage** : `a$ = PmenuDir$ (Title$, InitialDir$)`

- `Title$:` 		Ce qui est affiché au-dessus du menu. Peut contenir plusieurs mots.
- `InitialDir$:` 	Le dossier facultatif par où commencer.

**Renvoie** : Le dossier choisi sous forme de chaîne

Malheureusement, nous ne pouvons l'utiliser que pour construire des chemins,
puisque nous n'avons pas de commande CHDIR.

**Exemple**

```
#!  renkubasic
import stdlib_core: import stdlib_menu: clear screen
print reverse "Press ESC to access the menu": print
while (m$ <> "esc"): m$ = inkey$ : wend
d$ = StripLF$(system$("pwd"))
a$ = PmenuDir$( "Directories in " + d$)
clear screen
Print reverse " You selected " + d$ + "/" + a$ : 
print reverse "Press ESC to access the menu again": inkey$
d$ = "/boot/home/Desktop"
a$ = PmenuDir$( "Directories in " + d$, d$)
clear screen
Print reverse " You selected " + d$ + "/" + a$ 
inkey$: exit
```


---------------------------------------------------------------

[Retour à l'index](../index.html)

