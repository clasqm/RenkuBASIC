# Sous-programmes pour les fichiers

**Des sous-programmes qui obtiennent des informations sur les fichiers ou les manipulent.**

Gardez en tête que s'il y a la moindre chance que votre nom de fichier contienne
des espaces, vous devez l'entourer de guillemets, par exemple
`a$ = chr$(34) + "/boot/home/Desktop/New text file" + chr$(34)`.

Pour utiliser cette bibliothèque, mettez cette commande tôt dans votre code :  
`import stdlib_files`

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](../index.html)

---------------------------------------------------------------

## BaseName$()

Obtient un nom de fichier en retirant les composants de dossier initiaux.

**Usage :** `a$ = BaseName(filename$)`

**Exemple**

```
import stdlib_files:clear screen
print BaseName$("/boot/home/Nextcloud/RenkuBASIC/data/RenkuBASIC/libs/stdlib_files.yab")
```

## ByteCount()

Renvoie un nombre contenant le nombre d'octets d'un fichier

**Usage** : `a = ByteCount(File$)`

## CharCount()

Renvoie un nombre contenant le nombre de caractères d'un fichier

**Usage** : `a = CharCount(File$)`

## DirectoryExists()

Teste l'existence d'un dossier.

**Usage** : DirectoryExists(File$)

Renvoie : 1 pour oui, 0 pour non

## ExecutableFileExists()

Teste l'existence d'un fichier exécutable.

**Usage** : ExecutableFileExists(File$)

Renvoie : 1 pour oui, 0 pour non

## FileExists()

Teste l'existence d'un fichier.

**Usage** : FileExists(File$)

Renvoie : 1 pour oui, 0 pour non

## Killfile()

Supprime un fichier

**Usage** : KillFile(filename$)

Non, je ne ferai pas de version pour supprimer un tas de fichiers. La possibilité
de rencontrer des espaces dans les noms de fichiers est trop lourde à gérer.
Essayez une boucle FOR...NEXT.

## LineCount()

Renvoie un nombre contenant le nombre de lignes d'un fichier

**Usage** : `a = LineCount(File$)`

## MakeFileExecutable()
Rend un fichier exécutable

**Usage** : `MakeFileExecutable(File$)`

## MakeFileReadable()
Rend un fichier exécutable

**Usage** : `MakeFileReadable(File$)`

## MakeFileWritable()
Rend un fichier exécutable

**Usage** : `MakeFileWritable(File$)`

## MakeFileUnUnExecutable()
Rend un fichier exécutable

**Usage** : `MakeFileUnUnExecutable(File$)`

## MakeFileUnUnReadable()
Rend un fichier exécutable

**Usage** : `MakeFileUnUnReadable(File$)`

## MakeFileUnUnWritable()
Rend un fichier exécutable

**Usage** : `MakeFileUnUnWritable(File$)`

## RemoveExtension$()

Retire l'extension d'un fichier

Cela peut servir de premier pas quand vous voulez changer l'extension d'un
fichier, même si vous ne savez pas laquelle c'est.

Les fichiers cachés (les fichiers qui commencent par un point, utilisés en
général pour la configuration et les réglages) et les fichiers sans point dans
leur nom ne seront PAS changés, car dans les deux cas vous obtiendriez une chaîne
vide.

Notez que cette routine ne renomme pas vraiment le fichier : c'est votre code qui
le fait. Elle vous donne seulement le nom du fichier sans l'extension.

**Usage** `a$ = RemoveExtension$(filename$)`

**Renvoie :** `filename$` sans l'extension.

**Exemple**

```
import stdlib_files:clear screen
print RemoveExtension$("stdlib_files.yab")
print RemoveExtension$("stdlib_files.yab") + ".bas"
print RemoveExtension$("/boot/home/RenkuBASIC/data/RenkuBASIC/libs/stdlib_files.yab")
```

## SymlinkExists()

Teste l'existence d'un lien symbolique.

**Usage** : SymlinkExists(File$)

Renvoie : 1 pour oui, 0 pour non

## WordCount()

Renvoie un nombre contenant le nombre de mots d'un fichier

**Usage** : `a = WordCount(File$)`


---------------------------------------------------------------

[Retour à l'index](../index.html)

