# Sous-programmes pour hdialog

**Affichent divers widgets graphiques et prennent des informations auprès de l'utilisateur.**

Ces routines demandent l'utilitaire *hdialog*. Il ne fait pas partie de
l'installation par défaut de RenkuOS et doit être installé avec la commande
`pkgman install hdialog`
ou déclaré comme dépendance dans le `.PackageInfo.` de votre application.
Les routines ne vérifient PAS que *hdialog* est disponible.

Dans cette bibliothèque, nous laissons `hdialog` décider tout seul de la largeur
et de la hauteur les plus adaptées, mais si vous voulez intervenir vous-même,
vous pouvez adapter ces routines.

Pour utiliser cette bibliothèque, mettez ces commandes tôt dans votre code :  
`import stdlib_core`  
`import stdlib_hdialog`

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](../index.html)

---------------------------------------------------------------

## HD_Checkbox$()

Affiche une case à cocher avec des options

**Usage** :	a$ = `HD_CheckBox$(tab, Msg$, Options$, Title$)`

- *tab :*         1 pour afficher un onglet, 0 pour pas d'onglet (aspect modal, mais comportement non modal)
- *Msg$ :*     Le message que vous voulez que la boîte affiche
- *Options$ :*     Une chaîne d'options parmi lesquelles vous devez en choisir UNE.
                  Ce doivent être des mots simples (sans espaces), mais vous pouvez utiliser
                  un trait de soulignement ou un espace insécable (Unicode U+00A0). Notez que
                  les espaces insécables sont aussi renvoyés, donc préparez-vous à les retirer ! À
                  bien y réfléchir, restez sur des options d'un seul mot.
- *Title$ :*       Ce qui est affiché dans l'onglet, s'il y en a un. Peut être une chaîne vide. Est ignoré
                  dans une boîte sans onglet.

**Renvoie** :      L'option choisie sous forme de chaîne. Si plusieurs sont choisies, elles sont renvoyées séparées par un LF.

**Exemple** :
```
import stdlib_core: import stdlib_hdialog
print HD_Checkbox$(1, "How good is RenkuBASIC?\nSelect one or more options", "Great! Good Okay Meh Terrible", "RenkuBASIC opinion poll")
```

![](imgs/hdialog_checkbox.png)

Remarquez comment nous pouvons couper Msg$ sur 2 lignes en insérant un LF (\n).

## HD_Color$()

Affiche un sélecteur de couleur de RenkuOS.
 
**Usage** : `a$ = HD_Color$ (tab, Msg$, Title$)`

- *tab :* 1 pour afficher un onglet, 0 pour pas d'onglet (aspect modal, mais comportement non modal)
- *Msg$ :* Le message que vous voulez que la boîte affiche
- *Title$ :* Ce qui est affiché dans l'onglet, s'il y en a un. Peut être vide. Est ignoré
dans une boîte sans onglet.

**Renvoie** : Le code de couleur choisi sous forme de chaîne RGB, en hexadécimal.

**Exemple** :
```
import stdlib_core: import stdlib_hdialog
print HD_Color$(0, "Pick a colour","")
```

![](imgs/hdialog_color.png)

## HD_Info()

Affiche un message (un peu comme l'`alert` à un bouton de RenkuOS)

**Usage** : HD_Info(tab, Msg$, Title$)
- 			*tab :* 		1 pour afficher un onglet, 0 pour pas d'onglet (aspect modal, mais comportement non modal)
- 			*Msg$ :* 	Le message que vous voulez que la boîte affiche
- 			*Title$ :* 		Ce qui est affiché dans l'onglet, s'il y en a un. Peut être vide. Est ignoré
							dans une boîte sans onglet.

**Renvoie** : Rien

**Exemple** :
```
import stdlib_core: import stdlib_hdialog
HD_Info(1, "This is a hdialog Info widget\nNote how we can split the\ntext with a linefeed","Info!")
```

![](imgs/hdialog_info.png)

## HD_Input$()

Affiche un widget de saisie de texte sur une ligne.

**Usage** :	a$ = HD_Input(tab, Msg$, Title$)

- 			*tab :* 			1 pour afficher un onglet, 0 pour pas d'onglet (aspect modal, mais comportement non modal)
- 			*Msg$ :* 	Le message que vous voulez que la boîte affiche
- 			*Title$ :* 		Ce qui est affiché dans l'onglet, s'il y en a un. Peut être vide. Est ignoré
							dans une boîte sans onglet.

**Renvoie** : Le texte saisi sous forme de chaîne.

**Exemple** :
```
import stdlib_core: import stdlib_hdialog
print HD_Input$(1, "Send us your honest opinion of RenkuBASIC","RenkuBASIC customer feedback")
```

![](imgs/hdialog_input.png)

## HD_Radiobox$()

Affiche une boîte d'options avec des choix. Très proche de HD_Checkbox, mais permet de choisir UNE seule option.

**Usage** :	a$ = `HD_RadioBox$(tab, Msg$, Options$, Title$)`

- *tab :*         1 pour afficher un onglet, 0 pour pas d'onglet (aspect modal, mais comportement non modal)
- *Msg$ :*     Le message que vous voulez que la boîte affiche
- *Options$ :*     Une chaîne d'options parmi lesquelles vous devez en choisir UNE.
                  Ce doivent être des mots simples (sans espaces), mais vous pouvez utiliser
                  un trait de soulignement ou un espace insécable (Unicode U+00A0). Notez que
                  les espaces insécables sont aussi renvoyés, donc préparez-vous à les retirer ! À
                  bien y réfléchir, restez sur des options d'un seul mot.
- *Title$ :*       Ce qui est affiché dans l'onglet, s'il y en a un. Peut être vide. Est ignoré
                  dans une boîte sans onglet.

**Renvoie** :      L'option choisie sous forme de chaîne.

**Exemple** :
```
import stdlib_core: import stdlib_hdialog
print HD_Radiobox$(1, "How good is RenkuBASIC? Select one option", "Great! Good Okay Meh Terrible", "RenkuBASIC opinion poll")
```

![](imgs/hdialog_radiobox.png)

## HD_YesNo()

Affiche une boîte avec une question et les options oui ou non.

**Usage** : 				a = HD_YesNo(tab, Msg$, Title$)
- 			*tab :* 			1 pour afficher un onglet, 0 pour pas d'onglet (aspect modal, mais comportement non modal)
- 			*Msg$ :* 	Le message que vous voulez que la boîte affiche
- 			*Title$ :* 		Ce qui est affiché dans l'onglet, s'il y en a un. Peut être une chaîne vide. Est ignoré
							dans une boîte sans onglet.

**Renvoie** : 1 pour Oui, 0 pour Non

**Exemple** :
```
import stdlib_core: import stdlib_hdialog
print HD_YesNo(1, "Do you really, really like  RenkuBASIC?","RenkuBASIC customer feedback")
```

![](imgs/hdialog_yesno.png)


---------------------------------------------------------------

[Retour à l'index](../index.html)

