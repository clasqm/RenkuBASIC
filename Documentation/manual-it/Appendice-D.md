# Appendice D. Lo stub rkb_launcher


[Ritorno all'indice](./index.html)

---------------------------------------------------------------

RenkuBASIC stesso è un'applicazione di sfondo: non ha una finestra propria e
nemmeno una voce nella Deskbar. Un programma avviato da un Terminale sembra quindi
un processo anonimo. Lo stub di avvio, `rkb_launcher`, avvolge un programma in una
piccola applicazione nativa, così compare nella Deskbar e in Applicazioni recenti,
e chiudendo l'una o l'altra parte si chiude anche l'altra.

Lo stub si trova in un file .zip (/boot/system/data/renkubasic/src/cppstub.zip) e
si compila con un semplice Makefile, separatamente dalla compilazione CMake
dell'interprete.

## Compilare un launcher

Prima scompattate cppstub.zip e scompattate i due file che contiene nella
directory dove avete sviluppato il vostro file .yab.

Si compila un launcher per ogni programma. Indicate il nome del programma che
volete avvolgere, poi eseguite `make` con quel nome:

```sh
make AllInOne.yab
```
Questo scrive `./AllInOne`, un semplice eseguibile ELF. Non c'è nulla di fisso
dentro tranne il modo in cui trova l'interprete: il launcher cerca il programma il
cui nome è il nome del proprio eseguibile più `.yab` (`AllInOne` avvia
`AllInOne.yab`), prima nella stessa directory del launcher stesso e poi nella
directory corrente.
`make clean` toglie il launcher e il suo file oggetto.

Un percorso di programma dato sulla riga di comando, o un file trascinato sul
launcher, ha la precedenza sulla regola del nome. Un launcher esegue un solo
programma: un altro trascinamento viene ignorato mentre un programma è in
esecuzione.

Lo stub non porta risorse proprie, quindi è un semplice eseguibile ELF. Si può
compilare ovunque; trova il suo programma accanto a sé o nella directory corrente.
Ogni launcher ha la sua firma di applicazione, fatta dal proprio nome di file: per
esempio `AllInOne` ha `application/x-vnd.renkubasic-launcher.AllInOne`. La Deskbar
raggruppa le applicazioni in esecuzione per firma, quindi ogni launcher ha la sua
voce nella Deskbar e potete avviare più launcher nello stesso momento.

Se il launcher ha una risorsa di firma dell'applicazione, per esempio una
impostata con l'add-on FileTypes del Tracker, il launcher usa quella firma invece
di quella fatta dal suo nome di file. La firma nel file e la firma usata all'avvio
concordano quindi sempre, e non compare nessun avviso. FileTypes può anche dare
un'icona al launcher.

![filetypes addon](../manual-images/d.0.png)

Osservate come ognuna delle vostre applicazioni renkuBASIC abbia la sua voce nella
Deskbar.

![deskbar current](../manual-images/d.1.png)

e come, dopo che avete chiuso il programma, esso compaia nel menu Applicazioni
recenti.

![recent apps](../manual-images/d.2.png)

## Usare un launcher

Mettete il launcher e il file `.yab` nella stessa directory, poi avviate il
launcher dal Tracker, dalla Deskbar o da un Terminale:

```sh
./AllInOne
```
La Deskbar e Applicazioni recenti mostrano il nome del launcher (`AllInOne`).
Poiché il launcher è un'applicazione normale in primo piano, è lui la voce della
Deskbar per il programma; l'interprete continua a girare in sfondo dietro di lui.

## Spegnimento

Ogni parte chiude l'altra. Quando il programma finisce, il launcher esce; quando si
chiude il launcher, all'interprete viene chiesto di uscire e viene ucciso se non
l'ha fatto entro 1,5 secondi. Un programma con dati non salvati dovrebbe quindi
gestire da sé `_QuitRequested` (vedi il [capitolo 10](10-Finestre.html#messaggi))
invece di affidarsi alla chiusura.

## Trovare l'interprete

Lo stub cerca `renkubasic` in questo ordine: la directory indicata dalla variabile
d'ambiente `RENKUBASIC_DIR`, la directory del launcher stesso, le directory in
`PATH`, e infine le directory standard dei binari. Se l'interprete è installato in
un posto insolito, impostate `RENKUBASIC_DIR`.

## Firma dell'applicazione

Tutti gli stub si compilano dallo stesso sorgente, ma ogni launcher ha la sua
firma di applicazione: `application/x-vnd.renkubasic-launcher.` seguito dal nome
di file del launcher. Due launcher con nomi di file diversi hanno quindi firme
diverse e voci Deskbar separate. Due launcher con lo stesso nome di file, in
directory diverse, hanno la stessa firma; date a uno di loro una firma diversa con
FileTypes se dovete tenerli separati.

Un launcher senza risorsa di firma dell'applicazione usa la firma fatta dal suo
nome di file. Un launcher con una risorsa di firma dell'applicazione usa la firma
da quella risorsa. Per impostare una firma a mano, cambiatela nell'add-on
FileTypes del Tracker; il launcher la prende al prossimo avvio senza avviso.

---------------------------------------------------------------

[Ritorno all'indice](./index.html)

