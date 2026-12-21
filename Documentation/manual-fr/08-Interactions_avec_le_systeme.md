# 8\. Interactions avec le système

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](./index.html)

---------------------------------------------------------------


## Exécuter d'autres programmes

### system()

`system(command$)` passe une commande au shell et renvoie son code de sortie. La
sortie de la commande n'est pas affichée ; utilisez `system$()` si vous la
voulez. `sys()` est un synonyme de `system()`.

```basic
if (system("mkdir " + dir$) <> 0) error "could not create the directory"
```
### system$()

`system$()` exécute une commande et renvoie toute sa sortie comme une seule
chaîne, y compris le saut de ligne final. `shell()`, `sys$()` et `shell$()` sont
des synonymes de `system$()`. `chomp$()` retire ce saut de ligne
(voir le [chapitre 3](03-Chaines.html#chomp)).

```basic
print "Today is ", chomp$(system$("date"))
```
Certaines commandes Posix ont leurs propres options qui suppriment le saut de
ligne.

**launch**

`launch file$` ouvre un fichier avec l'application que RenkuOS associe à son
type. Une URL ou une adresse de courriel marche aussi.

```basic
launch "https://wayofrenkuos.miraheze.org"
```
## Date et heure

### date$

`date$` (sans parenthèses) renvoie une chaîne à largeur fixe de six champs
séparés par des traits d'union : numéro du jour de la semaine (0 = dimanche),
numéro du mois, jour du mois, année sur quatre chiffres, nom abrégé du jour de la
semaine et nom abrégé du mois.

```basic
dim f$(6)
n = split(date$, f$(), "-")
print f$(4), "-", f$(2), "-", f$(3)
```
### time$

`time$` (ou `time$()`) renvoie quatre champs séparés par des traits d'union :
heures, minutes, secondes et le nombre de secondes depuis le démarrage du
programme. Les trois premiers ont deux chiffres, complétés par un zéro.

```basic
print "The time is ", left$(time$, 8)
```
### sleep, pause et wait

`sleep n`, `pause n` et `wait n` sont trois noms de la même commande : attendre
`n` secondes, où `n` peut être fractionnaire. Un `sleep` ne peut pas être
interrompu, mais `inkey$(n)` attend une touche pendant au plus `n` secondes (voir
le [chapitre 7](07-Affichage_sur_la_console.html#inkey)).

```basic
print "Please wait ..."
sleep 1.5
print "done"
```
## Terminer et échouer

### exit

`exit` arrête le programme tout de suite. `exit n` renvoie aussi le code de
sortie `n` au shell.

```basic
print "leaving now"
exit 1
```
### error

`error message$` affiche une erreur RenkuBASIC avec le numéro de ligne actuel et
arrête le programme. Utilisez-la pour refuser une saisie ou un état impossible.

```basic
a = 12
if (a > 10) error "value out of range: " + str$(a)
```
### iscomputeron

`iscomputeron` vaut 1 tant que l'ordinateur est allumé. Elle existe pour les
boucles sans fin qui devraient sembler bizarres ; en pratique, utilisez
`while (1)` à la place.

```basic
while (iscomputeron)
    sleep 1
wend
```
## peek, peek$ et poke

### peek

`peek` lit des nombres dans l'interpréteur et le système. Son argument choisit
quoi lire :


|Argument                       |Renvoie                                            |
|---|---|
|`peek(n)`                      |l'octet suivant du fichier ouvert `n`                     |
|`"screenwidth"`, `"screenheight"`|taille du terminal en caractères, après `clear screen`  |
|`"desktopwidth"`, `"desktopheight"`|taille du bureau en pixels                             |
|`"menuheight"`                 |hauteur de la barre de menus en pixels                          |
|`"scrollbarwidth"`             |largeur d'une barre de défilement verticale en pixels                         |
|`"tabheight"`                  |hauteur d'un onglet dans une vue à onglets en pixels                         |
|`"argument"`                   |nombre d'arguments restants pour le programme           |
|`"isbound"`                    |toujours 0 en RenkuBASIC, qui n'a pas de programmes liés|
|`"version"`                    |le numéro de version principal                           |
|`"loudness"`                   |le volume actuel du système                          |
|`"error"`                      |le numéro de la dernière erreur de `open`/`seek` (voir plus bas)|

```basic
print "Desktop: ", peek("desktopwidth"), "x", peek("desktopheight")
```
### peek$()

`peek$` lit des chaînes :


|Argument             |Renvoie                                  |
|---|---|
|`peek$("os")`        |le nom du système d'exploitation, `RenkuOS`|
|`peek$("version")`   |la chaîne complète de la version                  |
|`peek$("infolevel")` |`debug`, `note`, `warning`, `error` ou `fatal`|
|`peek$("error")`     |une description de la dernière erreur de `open`/`seek`|
|`peek$("library")`   |la bibliothèque où se trouve cette instruction         |
|`peek$("env", name$)`|la valeur d'une variable d'environnement     |
|`peek$("argument")`  |l'argument suivant donné au programme   |
|`peek$("refsreceived")`|le fichier avec lequel un fichier de données a été ouvert     |
|`peek$("loudness")`  |le volume sous forme de chaîne                   |

```basic
while (peek("argument"))
    print peek("argument"), ": ", peek$("argument")
wend
```
Les arguments sont ceux donnés après le fichier du programme : dans
`renkubasic app.yab one two`, `peek$("argument")` renvoie `one` puis `two`, et
`peek("argument")` compte à rebours à partir de 2. Utilisez cela pour les options
de la ligne de commande :

```basic
print "Hello, ", peek$("argument")
```
### poke

`poke` change des choses que `peek` peut lire :

- `poke "infolevel", "debug"` change la quantité de messages de l'interpréteur ;
- `poke #n, byte` écrit un octet dans le fichier ouvert `n`.

```basic
poke "infolevel", "note"
print "notes are now shown"
poke "infolevel", "warning"
```
### peek et poke avec les fichiers

`peek(n)` renvoie l'octet suivant du fichier `n` et avance la position ; `eof(n)`
vous dit quand il ne reste rien. `poke #n, value` écrit un octet. C'est ainsi
qu'on copie un fichier octet par octet, et qu'on gère les fichiers binaires
ouverts avec un mode `b` (voir le [chapitre 6](06-Gestion_des_fichiers.html)).

```basic
open "a.txt" for reading as 1
open "b.txt" for writing as 2
while (not eof(1))
    poke #2, peek(1)
wend
close -2
```
### Erreurs de open et de seek

Quand `open` ou `seek` s'utilisent comme condition, un échec n'arrête pas le
programme, et `peek("error")` (un nombre) ou `peek$("error")` (un message)
l'expliquent.


|Code|Signification                            |
|---|---|
|2   |ce numéro de fichier est déjà utilisé |
|3   |mode de fichier non valide              |
|4   |le fichier n'a pas pu être ouvert            |
|5   |trop de fichiers ouverts                |
|9   |numéro de flux non valide              |
|10  |`seek` n'a pas pu positionner le fichier   |
|11  |`seek` sur un fichier qui n'est pas ouvert    |
|12  |mode de `seek` différent de `begin`, `end` ou `here`|

```basic
if (open(1, "missing.txt") = 0) print peek$("error")
```
## Le presse-papiers

### clipboard copy et clipboard paste$

`clipboard copy text$` met une chaîne dans le presse-papiers du système, en
remplaçant ce qui s'y trouvait. `clipboard paste$` renvoie le contenu du
presse-papiers sous forme de chaîne.

```basic
clipboard copy "written by RenkuBASIC"
print clipboard paste$
```
## Fichiers et dossiers

Ces fonctions travaillent sur les fichiers par leur nom au lieu de flux
numérotés, et elles complètent les commandes du
[chapitre 6](06-Gestion_des_fichiers.html). Toutes renvoient des chaînes.

### Constantes de dossier et currentdir$

RenkuBASIC définit ces constantes de chaîne en lecture seule au démarrage. Le
programme ne peut pas les modifier. Chaque chemin vient sans barre oblique finale
et sans saut de ligne final.

|Constante|Valeur|
|---|---|
|`programdir$`|le dossier qui contient le programme actuel, par exemple `/boot/home/Desktop` ; vide en mode direct|
|`startdir$`|le dossier depuis lequel le programme a été démarré ; vide en mode direct|
|`bindir$`|le dossier qui contient l'exécutable `renkubasic`|
|`syslibdir$`|le dossier qui contient la bibliothèque `librenkubasic.so`|
|`userlibdir$`|le dossier qui contient les bibliothèques RenkuBASIC, comme les bibliothèques standard|
|`desktopdir$`|le dossier du bureau (`B_DESKTOP_DIRECTORY`)|
|`trashdir$`|le dossier de la corbeille du système (`B_TRASH_DIRECTORY`)|
|`tempdir$`|le dossier temporaire du système (`B_SYSTEM_TEMP_DIRECTORY`)|

Le mode direct consiste à lancer RenkuBASIC sans fichier de programme.
`currentdir$` est une variable de chaîne, pas une constante. Elle contient le
dossier actif, comme `chomp$(system$("pwd"))`, et elle est relue à chaque
utilisation. Si un programme lui affecte une valeur, l'utilisation suivante
renvoie quand même le dossier actif. Tous ces noms sont insensibles à la casse.

```basic
print "program: ", programdir$
print "started in: ", startdir$
print "now in: ", currentdir$
print "temp: ", tempdir$
```


|Fonction                          |Renvoie                                                      |
|---|---|
|`BFILE_SIZE$(file$)`              |la taille d'un fichier, par exemple `12.5 KB`                           |
|`BDIR_SIZE$(path$)`               |la taille totale d'un dossier                                |
|`BFILE_COPY$(source$, destination$)`|`3:File copied` en cas de succès, sinon un code d'erreur et un message|
|`BFILE_LINK$(target$, link$)`     |`3:Symlink created: ...`, sinon un code d'erreur et un message|
|`BFILE_DIR_EXISTS$(path$)`        |`1` si le fichier ou le dossier existe, `0` sinon              |
|`BFILE_DELETE$(path$)`            |`1` si le fichier ou le dossier vide a été supprimé, `0` sinon   |

### BFILE\_SIZE$()

```basic
print "size: ", BFILE_SIZE$("/boot/system/bin/renkubasic")
```
### BDIR\_SIZE$()

```basic
print "home directory: ", BDIR_SIZE$("/boot/home")
```
### BFILE\_COPY$()

```basic
print BFILE_COPY$("a.txt", "b.txt")
```
### BFILE\_LINK$()

```basic
print BFILE_LINK$("/boot/home/a.txt", "/boot/home/b.txt")
```
### BFILE\_DIR\_EXISTS$()

```basic
if (BFILE_DIR_EXISTS$("/boot/home") = "1") print "home exists"
```
### BFILE\_DELETE$()

```basic
print BFILE_DELETE$("/boot/home/old.txt")
```
## Attributs de fichier

RenkuOS stocke des attributs à côté du contenu d'un fichier. Les commandes
`attribute` les lisent et les écrivent ; le nom de l'attribut peut contenir un
espace de noms comme `Media:Width`.

### attribute set

`attribute set type$, name$, value$, file$` fixe un attribut, en le remplaçant
s'il existe. Le type est l'un de `String`, `Int`, `i8`, `u8`, `i16`, `u16`,
`i32`, `u32`, `i64`, `u64`, `Double`, `Float`, `Mime`, `Bool` ou `Time`.

```basic
attribute set "String", "MyApp:Comment", "written by RenkuBASIC", "notes.txt"
```
### attribute get$

`value$ = attribute get$ name$, file$` renvoie un attribut sous forme de chaîne.
Un nom vide renvoie la liste de tous les attributs et de leurs types ; un nom
vide et un nom de fichier vide renvoient le dossier du programme.

```basic
print attribute get$ "", "notes.txt"
```
### attribute get

`value = attribute get name$, file$` renvoie la valeur numérique d'un attribut,
qui vaut 1 ou 0 pour les attributs `Bool`.

```basic
if (attribute get "BEOS:PREF_APP", "notes.txt") print "has a preferred app"
```
### attribute clear

`attribute clear name$, file$` supprime un attribut.

```basic
attribute clear "MyApp:Comment", "notes.txt"
```
## Threads

### thread get

`id = thread get option$, program$` trouve un programme en cours d'exécution.
Avec `"teamid"`, le programme est une ligne de commande complète ; avec
`"threadid"`, c'est un nom de programme. La fonction renvoie -1 si rien ne
correspond.

```basic
print thread get "teamid", "/boot/system/bin/renkubasic"
```
### thread remove

`thread remove option$, id` tue un team ou un thread et renvoie 1 en cas de
succès. Cela peut faire tomber votre système : ne l'utilisez que si vous savez ce
que vous faites.

```basic
id = thread get "teamid", "/boot/home/kamikaze.yab"
print thread remove "teamid", id
```
## Localisation

Ces commandes traduisent les chaînes de votre programme dans la langue de
l'utilisateur à l'aide de fichiers de catalogue.

### localize

`localize` active la traduction automatique pour les chaînes des fenêtres, des
widgets et des menus ; `localize catalog$` indique le catalogue à utiliser, par
exemple `x-vnd.myprogram`.

```basic
localize "x-vnd.myprogram"
window open 100,100 to 300,200, "Win", "Win"
window close "Win"
```
Les catalogues se trouvent dans `/boot/system/data/locale/catalogs` (installés)
ou dans `/boot/home/config/non-packaged/data/locale/catalogs` (pendant le
développement), dans un dossier portant le nom du catalogue, avec un fichier par
langue comme `en.catalog` et `de.catalog`. Chaque ligne d'un catalogue contient
la chaîne d'origine et sa traduction, toutes deux entre guillemets :

```
# English        German
"File"           "Datei"
"Quit"           "Beenden"
```
### localize stop

`localize stop` désactive de nouveau la traduction automatique. Les widgets
peuvent ne pas fonctionner correctement tant que la localisation n'est pas
réactivée, donc n'utilisez ceci que pour une bonne raison.

```basic
localize stop
print "untranslated from here on"
```
### translate$()

`translate$(text$)` traduit une chaîne avec le catalogue actif. Utilisez-la pour
les messages qui vous reviennent déjà traduits, comme les messages de menu.

```basic
print translate$("File")
```
### language$

`language$` renvoie la langue actuelle du système sous forme de code à deux
lettres, par exemple `en`, `de` ou `fr`. Utilisez-le pour choisir des messages
ou des fichiers traduits.

```basic
a$ = language$
if (a$ = "de") print "Hallo"
```
### LANGUAGE_AVAILABLE$()

`LANGUAGE_AVAILABLE$(option$)` liste les langues installées. `"code"` donne des
codes comme `en-EN`, `"realname"` donne des noms comme `English (Europe)`, et
`"CD_with_index"` ou `"RN_with_index"` mettent un numéro devant chaque entrée.

```basic
print LANGUAGE_AVAILABLE$("code")
```
### TIMEZONES_AVAILABLE$ et DEFAULTTIMEZONE

`TIMEZONES_AVAILABLE$` liste les fuseaux horaires connus du système.
`DEFAULTTIMEZONE` renvoie le fuseau horaire actuel sous forme de nombre.

```basic
print DEFAULTTIMEZONE
```
## Documentation incluse

### doc

`doc` commence un commentaire qui est recueilli au lieu d'être ignoré : le texte
finit dans le tableau `docu$()`, et `renkubasic -doc program.yab` l'affiche.
`docu` et `documentation` sont aussi acceptés.

```basic
doc  This program adds two numbers.
doc  It is an example of embedded documentation.
input "First: ", a
input "Second: ", b
print a + b
```
### docu$()

`docu$()` contient la documentation recueillie, une ligne par entrée, à partir de
l'indice 1. `arraysize(docu$(), 1)` donne le nombre de lignes.

```basic
for i = 1 to arraysize(docu$(), 1)
    print docu$(i)
next i

docu  A line of documentation.
```

---------------------------------------------------------------

[Retour à l'index](./index.html)

