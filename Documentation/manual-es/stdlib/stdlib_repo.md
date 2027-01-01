# Subrutinas relacionadas con RenkuOS

**Usan utilidades varias del repositorio de Haiports.**

Estas subrutinas utilizan utilidades que no vienen con una instalación
predeterminada de RenkuOS, pero que se pueden instalar desde los repositorios.
Tendrá que asegurarse de que su usuario las tiene, p. ej. fijándolas como
dependencia en el `.PackageInfo` de su aplicación.

Tenga en cuenta que esto varía entre versiones de RenkuOS y las rutinas pueden
moverse entre `stdlib_renkuos` y `stdlib_repo` para seguir este movimiento.

Estas tenderán a ser de un solo truco: una utilidad con una gama más amplia de usos
lo más probable es que acabe con una biblioteca propia.

Para usar esta biblioteca, ponga los siguientes comandos al principio de su código:

`import stdlib_repo`

----------------------------------------------

**Tabla de contenido**

{{TOC}}

[Volver al índice](../index.html)

---------------------------------------------------------------


## Weather$()

Obtiene el tiempo en cualquier lugar.

Weather usa la utilidad `ansiweather`, que se puede instalar con el comando
`pkgman install ansiweather` o fijar como dependencia en el `.PackageInfo` de su
aplicación.

Puede encontrar el código fuente original
[aquí](https://github.com/fcambus/ansiweather).

**Uso**: `a$ = Weather$(location$, measure)`

- **location$**: ciudad y código de país, separados por una coma (p. ej., "Pretoria,ZA"). El predeterminado es `Rzeszów, PL`.
- **measure**: 0 para métrico (predeterminado), 1 para imperial.

**Ejemplo**: 

```
#!  renkubasic
import stdlib_repo: clear screen
print Weather$("London,UK", 1)
print Weather$("Auckland,NZ", 0)
print Weather$("Osaka, JP")
```

![](imgs/repo_weather.png)


---------------------------------------------------------------

[Volver al índice](../index.html)

