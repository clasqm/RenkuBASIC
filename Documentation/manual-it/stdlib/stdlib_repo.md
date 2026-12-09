# Sottoprogrammi per RenkuOS

**Usano varie utilità del repository Haiports.**

Queste routine usano utilità che non sono incluse in un'installazione
predefinita di RenkuOS, ma si possono installare dai
repository. Dovete assicurarvi che il vostro utente
le abbia, per esempio impostandole come dipendenza nel `.PackageInfo` della vostra app.

Notate che questo cambia tra le versioni di RenkuOS e le routine possono spostarsi tra
`stdlib_renkuos` e `stdlib_repo` per seguire questo movimento.

Tendono a essere cavalli da un solo trucco: un'utilità con un
ventaglio d'usi più ampio molto probabilmente finirà con una libreria propria.

Per usare questa libreria mettete questi comandi presto nel vostro codice:

`import stdlib_core`  
`import stdlib_repo`

----------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](../indice.html)

---------------------------------------------------------------


## Weather$()

Ottiene il tempo in qualsiasi località

Weather usa l'utilità `ansiweather`, che si può installare con il
comando `pkgman install ansiweather` o impostare come dipendenza nel `.PackageInfo` della vostra app.

Il codice sorgente originale è [qui](https://github.com/fcambus/ansiweather).

**Uso**: `a$ = Weather$(location$, measure)`

- **location$**: Città e codice paese, separati da una virgola (per esempio "Pretoria,ZA"). Il valore predefinito è `Rzeszów, PL`.
- **measure**: 0 per il sistema metrico (predefinito), 1 per quello imperiale.

**Esempio**:

```
#!  renkubasic
import stdlib_core: import stdlib_repo: clear screen
print Weather$("London,UK", 1)
print Weather$("Auckland,NZ", 0)
print Weather$("Osaka, JP")
```

![](imgs/repo_weather.png)


---------------------------------------------------------------

[Ritorno all'indice](../indice.html)

