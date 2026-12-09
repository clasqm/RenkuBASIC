# Sous-programmes de base

**Sous-programmes liés au système**

Pour utiliser cette bibliothèque, mettez cette commande tôt dans votre code :
`import stdlib_core`

Il y a un certain recouvrement entre cette bibliothèque et `stdlib_renkuos`.
Ces routines sont plus liées au système, tandis que `stdlib_renkuos` est plus
liée à l'interface graphique et propre à RenkuOS. La situation reste fluide et
les routines peuvent passer d'une bibliothèque à l'autre dans les premières
phases du développement de RenkuBASIC.

Pour utiliser cette bibliothèque, mettez cette commande tôt dans votre code :  
`import stdlib_core`  

----------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](../index.html)

---------------------------------------------------------------
## BrightnessDown()

Réduit la luminosité de l'écran de 10 %

**Usage** : `BrightnessDown()`

## BrightnessMid()

Fixe la luminosité de l'écran à 50 %

**Usage** : `BrightnessMid()`

## BrightnessUp()

Augmente la luminosité de l'écran de 10 %

**Usage** : `BrightnessUp()`

## CatTextfile$()

Prend le contenu d'un fichier texte et l'affecte à une variable

Une alternative à l'ouverture d'un fichier avec OPEN, à sa lecture ligne par ligne
puis à sa fermeture avec CLOSE.

**Usage** : a$ = `CatTextfile$(filename$)`

## ClearKeyboard()
Vide le tampon du clavier pour aider à éviter les frappes accidentelles.
Adapté d'une routine QuickBASIC de Matthew R. Usner

**Usage** : `ClearKeyboard()`

CLEAR SCREEN requis

## DateISO$()

Renvoie la sortie de la commande `date` de RenkuOS au format ISO8601,
qui diffère du format natif de RenkuBASIC.

Notez que cela renvoie l'heure de votre **horloge matérielle**.
Si elle est réglée sur GMT/UTC plutôt que sur l'heure locale, c'est ce que vous
obtiendrez.

**Usage :** a$ = DateISO$()

**Exemple**

```
import stdlib_core: clear screen
print date$
print DatePosix$()
print DateISO$()
inkey$
```

![](imgs/core_date.png)

## GetKey$()

Remplacement de INKEY$
INKEY$ ne fonctionne pas dans la version actuelle de RenkuBASIC.
Il y a une incompatibilité entre la version actuelle de
ncurses et le code yab. L'enquête continue, mais en attendant
vous pouvez utiliser ceci. Les touches détectables sont :
ABCDEFGHIJKLMNOPQRSTUVWXYZ abcdefghijklmnopqrstuvwxyz
1234567890 ~`!@#$%^&*()_+{}[]|\:";'<>,.?/
f1 .. f12 (peut demander la touche Fn sur certains claviers)
esc tab scrndown (soit PgDown) scrnup (soit PgUp) enter

**Usage** : `a$ = GetKey$(timeout)`

## GetLanguage$()

Récupère la langue actuelle du système, par exemple en, de, fr ... .

**Usage** : `a$ = GetLanguage()`

## DatePosix$(), DATEPOSIX$(), dateposix$()

Renvoie la sortie par défaut de la commande `date` de RenkuOS, qui
est dans un format différent du format natif de RenkuBASIC.

**Usage :** a$ = DatePosix$()

**Exemple :** voir `DateISO$()` ci-dessus

## FindTempDir$()

Trouve le dossier TMP de RenkuOS (il a été déplacé au fil du temps)

**Usage** : `a$ = FindTempDir$()`

D'autres dossiers standard qu'on peut trouver en adaptant cette
routine sont visibles ici :  
[file:///boot/system/documentation/BeBook/BDirectory.html#Constants_directory_which](file:///boot/system/documentation/BeBook/BDirectory.html#Constants_directory_which)  
ou  
[https://www.RenkuOS-os.org/legacy-docs/bebook/BDirectory.html#Constants_directory_which](https://www.RenkuOS-os.org/legacy-docs/bebook/BDirectory.html#Constants_directory_which)

## FreeFile()

Renvoie le plus petit numéro de fichier libre

**Usage** : `handle = FreeFile() : open file.txt for writing as #handle`

## InCount()

Renvoie combien de fois une sous-chaîne se trouve dans une chaîne.

Alors que `INSTR()` vous dit si (et où) une sous-chaîne se trouve,
`InCount` vous dit combien de fois elle se trouve.

**Usage** : `a = InCount(Searchthis$, LookForThis$)`

**Exemple** : `print InCount("abracadabra", "bra")`

Adapté d'une routine QuickBASIC de Matthew R. Usner

## InTerminal()

Détermine si votre programme tourne dans un Terminal ou non

**Usage** : `a = InTerminal()`

Renvoie 1 s'il tourne dans un Terminal, 0 sinon

Utilisez ceci **AVANT** `CLEAR SCREEN` pour savoir si votre programme tourne dans
un terminal. `CLEAR SCREEN` fera tomber votre programme s'il tourne sans
terminal.

## KillProgram()

Pour nos besoins, cela tue un programme entier, par
exemple MediaPlayer ou WebPositive, et TOUTES ses fenêtres,
même si la commande kill sous-jacente sait descendre plus finement.

**Usage** : `KillProgram(Program$)`

## LaunchMe()

Ouvre n'importe quel programme de votre système, ou n'importe quel fichier dans
son programme par défaut.

(On ne peut pas l'appeler OPEN : RenkuBASIC l'utilise déjà)

**Usage** : `LaunchMe(pathname$)`

**Exemple** : `LaunchMe("/boot/system/apps/Otter-Browser/Otter-Browser")`

## LoremIpsum()

Affiche du texte de remplissage. Note : pas de LF à la fin

**Usage** : `LoremIpsum()`

## LoremIpsum$()

Enregistre le texte de remplissage dans une variable de chaîne

**Usage** : `a$ = LoremIpsum$()`

## MkTempDir$()
Crée un dossier temporaire avec l'utilitaire standard `mktemp` de RenkuOS, et en renvoie le nom.

Le dossier temporaire aura la forme /tmp/tmp.XXXXXXXXXX,
où XXXXXXXXXX est une suite alphanumérique aléatoire.

**Usage** : `a$ = MkTempDir$()`

## MkTempFile$()
Crée un fichier temporaire avec l'utilitaire standard `mktemp` de RenkuOS, et en renvoie le nom.

Le fichier temporaire aura la forme /tmp/tmp.XXXXXXXXXX,
où XXXXXXXXXX est une suite alphanumérique aléatoire.

**Usage** : `a$ = MkTempFile$()`

## MountAllVolumes()

Monte en lecture et écriture tous les volumes montables

**Usage** : `MountAllVolumes()`

## MountVolume()

Monte en lecture et écriture un volume indiqué

**Usage** : `MountVolume(vol$)`

## MountVolumeRO()

Monte en lecture seule un volume indiqué

**Usage** : `MountVolumeRO(vol$)`

## NetworkIsUp()

Fait un ping au serveur DNS de Google pour voir si le réseau fonctionne.

Cela échouera si Google est en panne, mais dans ce cas la civilisation s'est
effondrée et vous avez des problèmes plus graves ! Profitez de l'apocalypse.

Si votre réseau est vraiment en panne, cela peut bloquer votre programme quelques
secondes.

**Usage** : `if NetworkIsUp() do something ...`

Renvoie 1 si le réseau fonctionne, 0 sinon.
## ReadLink$()

Donne le chemin réel d'un lien symbolique

**Usage** : `a$ = ReadLink$(link$)`

**Exemple**

```
import stdlib_core: clear screen
print ReadLink$("/boot/system/lib/libamd.so.2")

Output is: /boot/system/lib/libamd.so.2.4.6
```
## ScreenMode$()

Obtient les propriétés de l'écran de l'espace de travail actuel de RenkuOS

**Usage** : `a$ = ScreenMode$()`

**Renvoie** : une chaîne avec les informations suivantes, séparées par des espaces :

dimension x, dimension y, profondeur de couleur, fréquence

Utilisez TOKEN ou SPLIT pour prendre le morceau qui vous faut, puis VAL pour le
transformer en valeur numérique.

## SetType()
Fixe le type MIME d'un fichier

**Usage** : SetType (type$, file$)

## ShutDown()

Éteint ou redémarre l'ordinateur

Montre une boîte de dialogue éteindre/redémarrer/annuler

**Usage :** `ShutDown()`

## StripLF$()

Si une fonction ou un sous-programme renvoie une chaîne avec un LF indésirable à
la fin (il ne devrait pas, mais ...) ceci le retire.
Cela vérifie aussi les fins CR si vous lisez des données de fichiers
DOS/Windows. Le STRIP (ou RSTRIP) intégré le fait aussi, mais peut-être voulez-vous
garder les espaces et les tabulations ?

**Usage** :	`a$ = StripLF$(Other_Function)`  
ou  
`a$ = Other_Function(parameters)`  
`a$ = StripLF$(a$)`

Cette routine est beaucoup utilisée dans les autres bibliothèques.

## SwitchToWorkspace()

Passe à l'espace de travail indiqué (de 0 à 31, PAS de 1 à 32)

**Usage** : `SwitchToWorkspace(space)`

si vous essayez de passer à un espace de travail qui n'existe pas, cela n'a aucun
effet

## SysInfo$()

Obtient des informations sur le système.

Obtient des informations sur le système depuis l'utilitaire `sysinfo`, en une
seule très grande chaîne délimitée par des LF.

**Usage** : a$ = SysInfo$()

## TermHeight()

Une alternative à `peek("screenheight")`

Je la trouve un peu plus fiable, surtout avec Konsole

**Usage** : `a = TermHeight()`

## TermSizeWarning()

Avertit l'utilisateur si le Terminal est trop petit.

Une fenêtre de Terminal ou de Konsole peut être redimensionnée jusqu'à des tailles
vraiment ridicules. Certaines commandes de RenkuBASIC (en particulier les
commandes « box » de `stdlib_native`) supposent un Terminal d'au moins 80x25. Ce
ne sont que des valeurs par défaut raisonnables.

Cette routine, si vous l'appelez tôt dans le programme (mais après
`clear screen`), demande à l'utilisateur de redimensionner son Terminal au moins à
cette taille.

**Usage :** `TermSizeWarning()`

**Exemple :**

```
import stdlib_core: clear screen
TermSizeWarning()
```

## TermWidth()

Une alternative à `peek("screenwidth")`

Je la trouve un peu plus fiable, surtout avec Konsole

**Usage** : `a = TermWidth()`

## UnmountVolume()

Démonte un volume indiqué

**Usage** : `UnmountVolume(vol$)`

## Vmstat$()

Obtient des informations sur le système.

Obtient des informations sur le système depuis l'utilitaire `vmstat`, en une
grande chaîne délimitée par des LF, dans cet ordre :

- mémoire maximale
- mémoire libre
- mémoire nécessaire
- mémoire du cache de blocs
- espace de swap maximal
- espace de swap libre
- défauts de page

**Usage** : a$ = Vmstat$()

## Uname$()

Obtient des informations sur le système.

Obtient des informations sur le système depuis l'utilitaire `uname`, en une grande
chaîne, dans cet ordre :

- nom du noyau
- nom du nœud réseau
- version du noyau
- version du noyau
- machine
- processeur
- système d'exploitation

Sur ma machine, cela donne :  
`RenkuOS shredder 1 hrev57937+129 Dec 10 2024 21:49 x86_64 x86_64 RenkuOS`

Un peu répétitif, mais vous pouvez utiliser SPLIT ou TOKEN pour prendre les
morceaux qui vous intéressent vraiment.


---------------------------------------------------------------

[Retour à l'index](../index.html)

