# Annexe C. Commandes supprimées de RenkuBASIC

[Retour à l'index](./index.html)

---------------------------------------------------------------

Ces commandes et options de yab n'existent plus en RenkuBASIC. Un programme qui
en utilise une doit être modifié : `bind` s'arrête sur une erreur de syntaxe et
`-bind` est une option inconnue. `peek("isbound")` est la seule exception - elle
est encore acceptée pour que les anciens programmes tournent sans changement, et
renvoie toujours 0.

## bind

`bind interpreter$` transformait un programme yab en exécutable autonome qui
portait sa propre copie de l'interpréteur. RenkuBASIC ne le fait pas. Pour donner
à un programme une icône et une entrée dans la Deskbar, construisez plutôt un
lanceur autour de lui ; voir l'[Annexe D](Annexe-D.html).

```basic
rem this is a syntax error in RenkuBASIC
rem bind "/boot/system/bin/renkubasic"
```

## peek("isbound")

`peek("isbound")` indiquait si le programme tournait depuis un exécutable lié.
L'appel est encore accepté pour que les anciens programmes tournent sans
changement, mais il renvoie toujours 0.

```basic
print peek("isbound")
```

## L'option de ligne de commande -bind

L'interpréteur n'a plus d'option `-bind`, et il ne cherche plus de programme
intégré dans l'exécutable depuis lequel il a été lancé. Rien ne la remplace :
exécutez directement le fichier `.yab`, ou par un lanceur.

## Suppressions liées sans mot-clé

- L'interpréteur n'a pas de ressource de signature propre, donc un programme sans
  ligne `#mimetype` est enregistré comme `application/x-vnd.renkubasic-app` au
  lieu de `application/x-vnd.yab-app` de yab. Les programmes qui indiquent leur
  propre signature ne sont pas touchés. Un programme déposé sur l'interpréteur
  est simplement exécuté.
- La propriété de script `YabSendString` et les noms de classe `Yab*` de la
  bibliothèque partagée sont conservés, pour que les scripts RenkuOS existants
  qui pilotent un programme RenkuBASIC en cours continuent de fonctionner.
---------------------------------------------------------------
[Retour à l'index](./index.html)

