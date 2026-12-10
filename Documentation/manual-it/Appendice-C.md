# Appendice C. Comandi rimossi da RenkuBASIC

[Ritorno all'indice](./index.html)

---------------------------------------------------------------

Questi comandi e opzioni di yab non esistono più in RenkuBASIC. Un programma che
ne usa uno va modificato: `bind` si ferma con un errore di sintassi e `-bind` è
un'opzione sconosciuta. `peek("isbound")` è l'unica eccezione - è ancora accettato
così i vecchi programmi funzionano senza modifiche, e restituisce sempre 0.

## bind

`bind interpreter$` trasformava un programma yab in un eseguibile autonomo che
portava con sé la propria copia dell'interprete. RenkuBASIC non lo fa. Per dare a
un programma un'icona e una voce nella Deskbar, costruite invece intorno ad esso
uno stub di avvio; vedete l'[Appendice D](Appendice-D.html).

```basic
rem this is a syntax error in RenkuBASIC
rem bind "/boot/system/bin/renkubasic"
```

## peek("isbound")

`peek("isbound")` indicava se il programma girava da un eseguibile collegato. La
chiamata è ancora accettata così i vecchi programmi girano senza modifiche, ma
restituisce sempre 0.

```basic
print peek("isbound")
```

## L'opzione della riga di comando -bind

L'interprete non ha più un'opzione `-bind`, e non cerca più un programma
incorporato nell'eseguibile da cui è stato avviato. Niente la sostituisce:
eseguite direttamente il file `.yab`, oppure tramite uno stub di avvio.

## Rimozioni collegate senza parola chiave

- L'interprete non ha una risorsa di firma propria, quindi un programma senza una
  riga `#mimetype` viene registrato come `application/x-vnd.renkubasic-app`
  invece che come `application/x-vnd.yab-app` di yab. I programmi che indicano la
  propria firma non sono toccati. Un programma trascinato sull'interprete viene
  semplicemente eseguito.
- La proprietà di scripting `YabSendString` e i nomi delle classi `Yab*` della
  libreria condivisa sono conservati, così gli script RenkuOS esistenti che
  pilotano un programma RenkuBASIC in esecuzione continuano a funzionare.

---------------------------------------------------------------

[Ritorno all'indice](./index.html)

