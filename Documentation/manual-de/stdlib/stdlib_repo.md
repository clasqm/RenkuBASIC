# RenkuOS-Unterprogramme

**Verwenden verschiedene Dienstprogramme aus dem Haiports-Repository.**

Diese Unterprogramme nutzen Dienstprogramme, die nicht mit einer
Standardinstallation von RenkuOS geliefert werden, aber aus den Repositories
installiert werden können. Sie müssen sicherstellen, dass Ihr Benutzer sie hat,
z. B. indem Sie sie als Abhängigkeit im `.PackageInfo` Ihrer Anwendung angeben.

Beachten Sie, dass das zwischen RenkuOS-Versionen variiert und Routinen zwischen
`stdlib_renkuos` und `stdlib_repo` verschoben werden können, um dieser Bewegung
zu folgen.

Das werden eher Einzweck-Programme sein - ein Dienstprogramm mit breiterem
Einsatzbereich bekommt sehr wahrscheinlich eine eigene Bibliothek.

Für diese Bibliothek setzen Sie diese Befehle früh in Ihren Code:

`import stdlib_core`  
`import stdlib_repo`

----------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](../index.html)

---------------------------------------------------------------


## Weather$()


Holt das Wetter an jedem Ort

Weather verwendet das Dienstprogramm `ansiweather`, das mit dem Befehl
`pkgman install ansiweather` installiert oder als Abhängigkeit im `.PackageInfo`
Ihrer Anwendung angegeben werden kann.

Den ursprünglichen Quellcode finden Sie
[hier](https://github.com/fcambus/ansiweather).

**Verwendung**: `a$ = Weather$(location$, measure)`

- **location$**: Stadt und Ländercode, getrennt durch ein Komma (z. B. "Pretoria,ZA"). Standard ist `Rzeszów, PL`.
- **measure**: 0 für metrisch (Standard), 1 für imperial.

**Beispiel**:

```
#!  renkubasic
import stdlib_core: import stdlib_repo: clear screen
print Weather$("London,UK", 1)
print Weather$("Auckland,NZ", 0)
print Weather$("Osaka, JP")
```

![](imgs/repo_weather.png)


---------------------------------------------------------------

[Zurück zum Inhalt](../index.html)

