# Apéndice C. Comandos eliminados de RenkuBASIC

[Volver al índice](./index.html)

---------------------------------------------------------------

Estos comandos y opciones de yab ya no existen en RenkuBASIC. Un programa que use
uno de ellos debe cambiarse: `bind` se detiene con un error de sintaxis y `-bind`
es una opción desconocida. `peek("isbound")` es la única excepción: todavía se
acepta para que los programas antiguos se ejecuten sin cambios, y siempre devuelve
0.

## bind

`bind interpreter$` convertía un programa de yab en un ejecutable independiente que
llevaba su propia copia del intérprete. RenkuBASIC no hace esto. Para dar a un
programa un icono y una entrada en el Deskbar, construya en su lugar un stub de
lanzador a su alrededor; vea el [Apéndice D](Appendix-D.html).

```basic
rem this is a syntax error in RenkuBASIC
rem bind "/boot/system/bin/renkubasic"
```

## peek("isbound")

`peek("isbound")` informaba de si el programa se ejecutaba desde un ejecutable
bound. La llamada todavía se acepta para que los programas antiguos se ejecuten sin
cambios, pero siempre devuelve 0.

```basic
print peek("isbound")
```

## La opción de línea de comandos -bind

El intérprete ya no tiene una opción `-bind`, y ya no busca un programa incorporado
dentro del ejecutable desde el que se inició. Nada la reemplaza: ejecute el
archivo `.yab` directamente, o a través de un stub de lanzador.

## Eliminaciones relacionadas sin palabra clave

- El intérprete no tiene recurso de firma propio, así que un programa sin una línea
  `#mimetype` se registra como `application/x-vnd.renkubasic-app` en lugar de
  `application/x-vnd.yab-app` de yab. Los programas que nombran su propia firma no
  se ven afectados. Un programa soltado sobre el intérprete simplemente se ejecuta.
- Se conservan la propiedad de scripting `YabSendString` y los nombres de clase
  `Yab*` de la biblioteca compartida, para que los scripts existentes de RenkuOS
  que controlan un programa de RenkuBASIC en ejecución sigan funcionando.

---------------------------------------------------------------

[Volver al índice](./index.html)


