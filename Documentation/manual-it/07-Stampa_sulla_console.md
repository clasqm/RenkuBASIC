# 7\. Stampa sulla console e input

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](./index.html)

---------------------------------------------------------------


Tutto quello che c'è in questo capitolo avviene nella finestra del Terminale in
cui il programma è stato avviato. I comandi per lo schermo alla fine del capitolo
richiedono una compilazione con il supporto ncurses, che il pacchetto RenkuBASIC
ha.

## print

`print` scrive i suoi argomenti sullo schermo e poi comincia una nuova riga. Gli
elementi separati da virgole vengono scritti con una tabulazione tra loro; gli
elementi possono essere numeri o stringhe.

```basic
name$ = "Renku"
print "Hello, ", name$, " version ", 1.8
```
Un punto e virgola finale sopprime la nuova riga, quindi il `print` successivo
continua sulla stessa riga:

```basic
print "Hello ";
print "world!"
```
Una virgola finale lascia invece l'output a una tabulazione:

```basic
print 1, 2,
print 3
```
`print` senza argomenti scrive una riga vuota. La stessa istruzione scrive in un
file quando la segue un numero di file con `\#`, come mostra il
[capitolo 6](06-Gestione_dei_file.html), che tratta `print #`.

## print using

`print value using format$` stampa un numero in un formato descritto nel
[capitolo 3](03-Stringhe.html#str). `using` equivale esattamente a formattare il
numero con `str$()`:

```basic
for i = 1 to 3
    print sqrt(i) using "##.###"
next i
```
Un secondo argomento sostituisce il punto decimale e il separatore delle migliaia,
per le lingue che scrivono `3,141.59` come `3.141,59`:

```basic
print 3141.59 using("##,###.##", ".,")
```
## input

`input` chiede un valore all'utente. Il suo primo argomento può essere una stringa
di richiesta; il valore viene messo nella variabile che segue. Senza una richiesta,
viene stampato un `?`.

```basic
input "Your name: ", name$
print "Hello, ", name$
```
`input` divide quello che viene digitato agli spazi bianchi, quindi leggere due
variabili prende due parole da una riga:

```basic
input "Two numbers: ", a, b
print a + b
```
La lettura da un file funziona allo stesso modo con un numero di file dopo `\#`;
vedete il [capitolo 6](06-Gestione_dei_file.html), che tratta `input #`.

## line input

`line input` legge una riga intera, spazi compresi, e toglie la nuova riga finale.
È il comando giusto per i nomi, le frasi e le righe di file.

```basic
line input "Say something: ", text$
print len(text$), " characters"
```
## Lo schermo: clear screen

I comandi avanzati per lo schermo richiedono prima uno schermo pulito. `clear
screen` cancella il terminale e porta RenkuBASIC in modalità a schermo intero, in
cui il cursore può essere messo ovunque. `cls` è un sinonimo di `clear screen`.
Pensatelo come l'equivalente di `tput init` in uno script bash: entrambi servono
ad attivare `ncurses`.

```basic
clear screen
print "The screen is now ours."
```
Dopo un programma che ha pulito lo schermo, l'interprete stampa
`\---Program done, press RETURN---` e aspetta, così si può leggere l'output (vedi
`end` nel [capitolo 4](04-Cicli_e_condizioni.html#terminare-il-programma)).

## print at

`print at(x, y)` stampa a una posizione dello schermo pulito, contando da 0, 0
nell'angolo in alto a sinistra. Si può scrivere `@` per `at`. Le posizioni oltre lo
schermo vengono ridotte al suo bordo. `peek("screenwidth")` e
`peek("screenheight")` danno la dimensione del terminale.

```basic
clear screen
w = peek("screenwidth") - 1
h = peek("screenheight") - 1
print at(w/2, h/2) "middle"
```
La posizione si può combinare con i colori; l'ordine è prima `color`, poi `at`.

## print color

`print color(fore$)` o `print color(fore$, back$)` cambia i colori del testo per
quella stampa. I nomi sono `black`, `white`, `red`, `blue`, `green`, `yellow`,
`cyan` e `magenta`, e si possono abbreviare a tre lettere. `colour` è una grafia
accettata. I colori richiedono `clear screen`.

```basic
clear screen
print color("red") "red text"
print color("black", "yellow") "black on yellow"
```
## print reverse

`print reverse` scambia primo piano e sfondo per quella stampa, il che fa risaltare
il testo. Richiede `clear screen`.

```basic
clear screen
print "normal, "
print reverse "reversed"
```
## inkey$

`inkey$` aspetta la pressione di un tasto e restituisce il tasto come stringa. Con
un argomento aspetta al massimo quel numero di secondi e restituisce `""` se non è
stato premuto nulla. `inkey$` richiede `clear screen`.

I tasti normali restituiscono se stessi; i tasti funzione restituiscono da `f1` a
`f24`, e i tasti speciali restituiscono `enter`, `backspace`, `del`, `esc`, `tab`,
`up`, `down`, `left`, `right`, `home`, `end`, `ins`, `scrnup` e `scrndown`. L'input
del mouse in una finestra grafica è descritto nel
[capitolo 10](10-Finestre.html#mouse).

```basic
clear screen
print "Press a key, or wait three seconds."
k$ = inkey$(3)
print "You pressed: ", k$
```
## getscreen$() e putscreen

`getscreen$(x1, y1, x2, y2)` copia un rettangolo dello schermo in una stringa, e
`putscreen s$, x, y` ridisegna quella stringa a una posizione. Entrambi richiedono
`clear screen`.

```basic
clear screen
print "Hello"
s$ = getscreen$(0, 0, 5, 1)
putscreen s$, 10, 5
```
## peek e il terminale

`peek("screenwidth")` e `peek("screenheight")` restituiscono la dimensione del
terminale in caratteri. La loro controparte `peek$()` e gli altri obiettivi di
`peek` sono descritti nel [capitolo 8](08-Interazioni_con_il_sistema.html#peek).

---------------------------------------------------------------

[Ritorno all'indice](./index.html)

