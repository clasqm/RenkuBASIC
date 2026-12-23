# 1\. Introduzione

## Che cosa è RenkuBASIC

RenkuBASIC è un interprete BASIC tradizionale con un'interfaccia grafica moderna.
Capisce le costruzioni classiche del BASIC - i numeri di riga, `goto`, `gosub`,
`read`/`data`, le variabili di stringa che finiscono in `$` - e aggiunge
sottoprogrammi e funzioni veri, librerie, array, cicli strutturati e accesso
diretto all'interfaccia utente di RenkuOS.

Deriva da [yab](https://github.com/lorglas/yab), che a sua volta deriva da
[yabasic](https://github.com/marcIhm/yabasic). I programmi scritti per yab di
solito funzionano senza modifiche. I programmi yabasic funzionano se non usano la
"finestra grafica". RenkuBASIC è l'edizione per RenkuOS di questa tradizione di
programmazione: i comandi grafici parlano l'API di RenkuOS, l'interprete si
registra come applicazione di RenkuOS, e un piccolo stub di avvio dà a ogni
programma la sua voce nella Deskbar e in "Applicazioni recenti" (vedi
[Appendice D](Appendice-D.html)).

RenkuBASIC è formato dall'eseguibile `renkubasic` e dalla libreria
`librenkubasic.so`. Non serve altro. C'è un solo interprete per i programmi da
console e per quelli grafici. Un programma che non apre finestre si comporta
come qualsiasi BASIC da terminale; uno che apre una finestra diventa
un'applicazione RenkuOS, qualunque tradizione usi. RenkuBASIC può eseguire questo
codice CLI di 50 anni fa:

![Hammurabi](../manual-images/1.2.png)

e può creare un programma grafico moderno pieno di widget che funzionano:

![AllInOne](../manual-images/1.3.png)

e qualsiasi cosa nel mezzo.

### Eseguire un programma

Scrivete il programma in un editor di testo e salvatelo con l'estensione `.yab`,
per esempio `Hello.yab`. Poi eseguitelo da un Terminale:

```sh
renkubasic Hello.yab
```
Un programma può anche partire dal Tracker, facendo di `renkubasic` il programma
che apre i file `.yab`, oppure creando per esso uno stub di avvio (vedi
[Appendice D](Appendice-D.html)).

L'interprete legge il file, lo compila e lo esegue. Gli errori sono riportati con
il numero di riga e il testo che li ha causati; non parte nulla finché tutto il
programma non è stato letto e compilato, quindi un errore di sintassi in un punto
qualsiasi impedisce al programma di partire.

Un ambiente di sviluppo integrato è un editor di testo più sofisticato, in cui
potete eseguire il programma con la pressione di un tasto. RenkuBASIC non
include un IDE. Questo non vuol dire che non ci sarà mai: vuol dire solo che gli
IDE che svilupperemo per il linguaggio saranno distribuiti in pacchetti separati.

## Un primo programma

Salvate questo come `Hello.yab` (o `test.bas`, o quello che volete), ed
eseguitelo:

```basic
print "Hello, world!"
name$ = "RenkuBASIC"
print "This is " + name$
```
![Il nostro primo programma!](../manual-images/1.0.png)

`print` scrive nella finestra del Terminale (vedi il [capitolo 7](07-Stampa_sulla_console.html)). La seconda riga assegna una stringa alla variabile `name$`; il `$`
indica una variabile di stringa, e una variabile senza di esso contiene un
numero.

Ogni programma RenkuBASIC è un'applicazione RenkuOS, quindi ha una firma MIME:
`application/x-vnd.renkubasic-app`, a meno che il programma non indichi la
propria in un commento vicino all'inizio del file.

```basic
#mimetype "application/x-vnd.Pong.yab"
print "Hello, world!"
name$ = "RenkuBASIC"
print "This is " + name$
```

Gli altri programmi usano la firma per inviare messaggi a questo (vedi
`message send` nel [capitolo 10](10-Finestre.html#message-send)). Due
applicazioni non possono condividere una firma, quindi un programma che deve
girare accanto a un altro ha bisogno di una firma propria. L'interprete non
porta con sé una risorsa di firma, quindi non avverte mai di una differenza.

## Modalità diretta

Avviato senza un nome di file, RenkuBASIC legge un programma dalla tastiera e lo
esegue appena premete Invio due volte:

```sh
renkubasic
```
![modalità diretta](../manual-images/1.1.png)

Serve per esperimenti rapidi: il programma non si può salvare, quindi usate un
editor per tutto quello che volete conservare.

## Opzioni della riga di comando


|Opzione            |Significato                                                                       |
|---|---|
|`\-help`         |breve aiuto; `\-help-usage` e `\-help-license` stampano l'uso e la licenza|
|`\-version`      |stampa la versione ed esce                                                        |
|`\-execute COMMANDS`|esegue i comandi dati come una sola stringa, per esempio `renkubasic -execute "print 2+2"`      |
|`\-check`        |compila soltanto e segnala possibili problemi di compatibilità                           |
|`\-docu NAME`    |stampa la documentazione incorporata di un programma o di una libreria (vedi `doc`)              |
|`\--fallbacks`   |stampa i programmi preferiti e di riserva per i comandi dei documenti ed esce                |
|`\-librarypath DIR`|cerca le librerie in DIR prima della directory delle librerie predefinita                    |
|`\-infolevel LEVEL`|quanto output diagnostico mostrare: `debug`, `note`, `warning` (predefinito), `error` o `fatal`|
|`\-enter`        |aspetta Invio dopo la fine del programma                                    |
|`\--`            |tutto quello che segue appartiene al programma, non all'interprete              |

Le opzioni si possono abbreviare. Una forma breve sceglie la prima opzione
nell'elenco dell'interprete che le corrisponde, quindi `\-e` significa `\-enter`,
non `\-execute`; scrivete `\-ex` o `\-execute` per quest'ultima.

## Struttura del programma

Un programma è una sequenza di righe. I numeri di riga non sono obbligatori, ma
potete usarli, e `goto` e `gosub` accettano sia un numero di riga sia un'etichetta.
Una riga può contenere più istruzioni, separate da due punti:

```basic
a = 1
b = 2
print a + b
```
e

```basic
a = 1 : b = 2 : print a + b
```
sono esattamente lo stesso pezzo di codice. Due punti alla fine di una riga sono
ammessi. Lo è anche una riga che contiene solo due punti.

RenkuBASIC non ha continuazione di riga: tenete ogni istruzione su una riga,
oppure separate più istruzioni con i due punti.

### Etichette

Un'etichetta è un nome su una riga da sola; `goto` e `gosub` saltano ad essa:

```basic
goto skip
print "never printed"
label skip
print "jumped here"
```
**Lo diciamo solo per completezza storica. RenkuBASIC è capace di programmazione
moderna e strutturata, che rende superflui i numeri di riga e il GOTO. Avremmo
eliminato le etichette del tutto se avessimo trovato un altro modo per usare il
comando restore.**

### Commenti

Esistono quattro forme di commento:

- `rem` (seguito da uno spazio) commenta il resto della riga, ovunque si trovi;
- `//` fa lo stesso;
- `#` lo fa pure, ma solo come primissimo carattere di una riga - in qualsiasi
  altro punto `#` è un numero di file;
- `'` funziona come `#` ed è un commento anch'esso solo come primissimo
  carattere di una riga.

`doc` (anche `docu` o `documentation`) segna una riga come documentazione
incorporata invece che come commento (vedi `doc` nel [capitolo 8](08-Interazioni_con_il_sistema.html)).

```basic
rem This whole line is a comment
// This one too
' and this
# and this
print "comments do not run" // trailing comment
print "they are for your eyes only" rem trailing comment
```
![commenti](../manual-images/1.5.png)

**Variabili**

Un nome di variabile può contenere lettere, cifre, punti e caratteri di
sottolineatura, ed è sensibile alle maiuscole. `myvariable`, `MyVariable` e
`MYVARIABLE` sono tre variabili diverse. Ecco, fatemelo dimostrare.

```basic
myvariable = 1: MyVariable = 2 : MYVARIABLE = 3
print myvariable, MyVariable , MYVARIABLE
```
![sensibilità alle maiuscole](../manual-images/1.4.png)

In RenkuBASIC esistono due tipi di variabili:

- le variabili numeriche, come `count` o `total.price`, che contengono un numero
  in virgola mobile a doppia precisione e partono da 0 finché non viene
  assegnato un valore diverso; non c'è una variabile intera separata. Gli interi
  sono solo numeri senza niente dopo il punto, e gli interi grandi perdono
  precisione come qualsiasi double.
- le variabili di stringa, il cui nome finisce in `$`, come `name$` o `line$`,
  che contengono testo e partono vuote.

```basic
count = 3
count = count + 1
name$ = "Renku"
print name$, " ", count
```
Non c'è dichiarazione per le variabili ordinarie: assegnando a una la si crea.
Gli array sono l'eccezione e vanno dimensionati con `dim` (vedi il
[capitolo 5](05-Array.html)). Stringhe e numeri non si mescolano mai
implicitamente: usate `str$()` e `val()` per convertire tra loro (vedi il
[capitolo 3](03-Stringhe.html)).

Detto questo, dichiarare esplicitamente le variabili quando cominciate a usarle è
una buona pratica di programmazione.

## Espressioni e condizioni

Non c'è differenza tra un'espressione e una condizione: un confronto produce
semplicemente 1 per vero e 0 per falso. Questo vuol dire che potete mettere una
condizione in una variabile e usare qualsiasi numero in un `if`:

```basic
a = 5
ok = a > 3 and a < 10
if (ok) print "in range"
```
`and` e `or` smettono di valutare appena il risultato è noto, quindi
`if (a <> 0 and 10/a > 2)` è sicuro anche quando `a` vale zero. `not` inverte una
condizione. Vedete il [capitolo 4](04-Cicli_e_condizioni.html) per l'insieme
completo delle strutture di controllo.

## Valori letterali numerici e di stringa

I numeri si scrivono in decimale (`42`, `\-1.5`), in esadecimale con `0x` (`0xFF`)
o in binario con `0b` (`0b1010`). Le stringhe sono racchiuse tra virgolette
doppie. La barra rovesciata introduce le sequenze di escape dentro le stringhe:

```basic
print "a tab:\there"
print "a quote: \" and a backslash: \\"
print 0xFF, 0b1010
```
L'elenco completo delle sequenze di escape è nel
[capitolo 16](16-Miscellanea.html#sequenze-di-escape).

## Errori

Un errore a tempo di esecuzione stampa un messaggio e ferma il programma. Potete
sollevarne uno voi con `error` (vedi il [capitolo 8](08-Interazioni_con_il_sistema.html)); `exit` termina il programma normalmente, con un codice di uscita
se volete:

```basic
print "before"
error "something went wrong"
print "never reached"
```
## Terminare un programma

`exit n` esce con n. Usate `exit 0` per una fine normale.

Un errore non intercettato - un errore di sintassi, un file mancante, un errore
a tempo di esecuzione come una divisione per zero - stampa il messaggio ed esce
con un codice diverso da zero; gli errori dell'interprete indicano l'istruzione o
la cosa mancante, non un guasto generico.

**Dove andare adesso**

Il capitolo [2](02-Numeri.html) tratta i numeri e l'aritmetica, il capitolo
[3](03-Stringhe.html) le stringhe, il capitolo [4](04-Cicli_e_condizioni.html) le
strutture di controllo e i sottoprogrammi. I capitoli grafici cominciano dal
[capitolo 9](09-Avvisi_e_pannelli_dei_file.html).


---------------------------------------------------------------

[Ritorno all'indice](./index.html)
