# Sous-programmes pour RenkuOS

**Utilisent divers utilitaires du dépôt Haiports.**

Ces routines utilisent des utilitaires qui ne sont pas fournis avec une
installation par défaut de RenkuOS, mais peuvent être installés depuis les
dépôts. Vous devrez vous assurer que votre utilisateur
les a, par exemple en les déclarant comme dépendance dans le `.PackageInfo` de
votre application.

Notez que cela varie entre les versions de RenkuOS et que les routines peuvent
passer de `stdlib_renkuos` à `stdlib_repo` pour suivre ces changements.

Ce seront plutôt des chevaux à un seul tour : un utilitaire aux usages plus
larges finira très probablement avec sa propre bibliothèque.

Pour utiliser cette bibliothèque, mettez ces commandes tôt dans votre code :

`import stdlib_core`  
`import stdlib_repo`

----------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](../index.html)

---------------------------------------------------------------


## Weather$()

Obtient la météo à n'importe quel endroit

Weather utilise l'utilitaire `ansiweather`, qui peut être installé avec la
commande `pkgman install ansiweather` ou déclaré comme dépendance dans le
`.PackageInfo` de votre application.

Le code source original est [ici](https://github.com/fcambus/ansiweather).

**Usage** : `a$ = Weather$(location$, measure)`

- **location$** : Ville et code pays, séparés par une virgule (par exemple "Pretoria,ZA"). La valeur par défaut est `Rzeszów, PL`.
- **measure** : 0 pour le système métrique (par défaut), 1 pour le système impérial.

**Exemple** :

```
#!  renkubasic
import stdlib_core: import stdlib_repo: clear screen
print Weather$("London,UK", 1)
print Weather$("Auckland,NZ", 0)
print Weather$("Osaka, JP")
```

![](imgs/repo_weather.png)


---------------------------------------------------------------

[Retour à l'index](../index.html)

