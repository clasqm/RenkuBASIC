# 6\. Gestione dei file

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](./index.html)

---------------------------------------------------------------


RenkuBASIC legge e scrive testo attraverso file numerati. `open` vi dà un numero,
`print #` e `input #` lo usano, e `close` lo restituisce.

Paragonata ad altri dialetti, la gestione dei file di RenkuBASIC è facile da
imparare. Fidatevi, BaCon è molto più difficile!

Si possono tenere aperti al massimo 124 file contemporaneamente. Per favore non
fatelo.

## open

La forma più semplice apre un file in lettura:

```basic
open 1, "notes.txt"
line input #1 a$
print a$
close 1
```
Il numero di file si può scrivere con il cancelletto, e la modalità si può dare
come stringa o come clausola `for ... as`:

```basic
open "log.txt" for writing as #2
print #2 "a line"
close #2
```

|Modalità                |Significato                                                                 |
|--------------------|------------------------------------------------------------------------|
|`"r"` o `for reading`|solo lettura; il file deve esistere (predefinito)                            |
|`"r+"`              |lettura e scrittura; creato se manca, ma `print #` non funziona, solo `poke`|
|`"w"` o `for writing`|solo scrittura; creato, e un file esistente viene svuotato                    |
|`"a"` o `for appending`|aggiunta alla fine; creato se manca                                              |
|con `b`, per esempio `"rb"`|modalità binaria invece che di testo                                        |

`open` si può usare anche come funzione. In quel caso restituisce il numero di
file, o 0 se il file non si è potuto aprire, quindi funziona in una condizione.
`peek$("error")` vi dice che cosa è andato storto, e i codici sono elencati nel
[capitolo 8](08-Interazioni_con_il_sistema.html#errori-di-open-e-seek):

```basic
f = open("missing.txt", "r")
if (f = 0) print "could not open: ", peek$("error")
```
Se omettete il numero, `open()` ne sceglie uno e lo restituisce:

```basic
f = open("notes.txt")
print eof(f)
close f
```
Però, se lasciate scegliere il numero a `open()`, questo cerca solo da 1 a 123,
quindi il selettore automatico arriva al massimo al canale 123; il canale 124 si
raggiunge solo nominandolo esplicitamente.

**close**

`close n` chiude un file; `close -2` chiude ogni file aperto. Chiudere libera il
numero per riusarlo e scarica l'output in attesa.

```basic
open "data.txt" for writing as 1
print #1 "one"
close -2
```
Chiudere i canali che non servono appena possibile è una delle capacità più
importanti da imparare in RenkuBASIC.

**Scrivere: print**

`print #n` scrive in un file esattamente come `print` scrive sullo schermo: una
virgola separa gli elementi con una tabulazione, un punto e virgola finale
sopprime la nuova riga, e `using` formatta i numeri. Vedete il
[capitolo 7](07-Stampa_sulla_console.html#print).

```basic
open "table.txt" for writing as 1
for i = 1 to 3
    print #1 i, i * i
next i
close 1
```
## freefile

`freefile` restituisce il numero di file più basso che non è in uso. Usatelo
quando prendete in mano un numero di file voi stessi. Il risultato è un numero,
quindi `handle = freefile` funziona anche senza parentesi.

```basic
handle = freefile : open "file.txt" for writing as #handle
print #handle "written through the first free channel"
close #handle
```
Se tutti i canali sono in uso, `freefile` restituisce 0.

## kill, rm e del

`kill filename$` cancella completamente un file. `rm` e `del` sono sinonimi di
`kill`. Il nome deve essere un singolo file: se contiene `*` o `?`, `kill` non
cancella nulla e restituisce 2. `kill` restituisce:

|Codice|Significato|
|---|---|
|0|il file è stato cancellato|
|1|il file non esiste|
|2|il nome contiene `*` o `?`, oppure non è un nome di file singolo|
|4|un altro errore, per esempio una directory o nessun permesso|

Sia `kill "old.txt"` sia `x = kill "old.txt"` sono validi.

```basic
x = kill "old.txt"
if (x = 1) print "no such file"
```

## trash

`trash filename$` sposta un file nel cestino di sistema. Come `kill`, accetta solo
un nome di file. I codici di ritorno sono gli stessi di `kill`: 0 in caso di
successo, 1 se il file non esiste, 2 se il nome contiene `*` o `?`, e 4 per
qualsiasi altro errore. `x = trash "old.txt"` è valido.

```basic
x = trash "old.txt"
if (x <> 0) print "could not move the file to the trash: ", x
```

## Leggere: input # e line input

`line input #n` legge una riga completa, spazi compresi, senza la nuova riga
finale. `input #n` legge un elemento alla volta e si ferma allo spazio bianco,
quindi tre variabili prendono tre parole dalla riga.

```basic
open "table.txt"
line input #1 a$
print a$
close 1
open "words.txt" for writing as 1
print #1 "alpha beta"
close 1
open 1, "words.txt"
input #1 first$, second$
print second$, first$
close 1
```
## eof()

`eof(n)` restituisce 1 quando non resta nulla da leggere, 0 altrimenti. Fate un
ciclo con `while (not eof(n))` per leggere un file intero:

```basic
open 1, "notes.txt"
while (not eof(1))
    line input #1 a$
    print a$
wend
close 1
```
## seek e tell

`seek #n, position` sposta la posizione di lettura e scrittura. Il terzo argomento
facoltativo dice da dove conta la posizione: `"begin"` (predefinito), `"end"` o
`"here"`.

`tell(#n)` restituisce la posizione attuale in byte.

```basic
open 1, "notes.txt"
seek #1, 0, "end"
print "size: ", tell(#1)
close 1
```
Scrivere a una posizione sovrascrive i byte che ci sono; non li inserisce. Per
trovare la dimensione di un file, la combinazione seek alla fine e tell qui sopra è
il modo tradizionale, e `BFile_Size$()` (vedi il
[capitolo 8](08-Interazioni_con_il_sistema.html#bfile_size)) è quello diretto.

## Leggere e scrivere singoli byte

`peek(n)` restituisce il prossimo byte di un file aperto come numero e sposta la
posizione in avanti; alla fine del file produce un errore, quindi controllate con
`eof()`. `poke #n, byte` scrive un byte. Così si gestiscono i file binari;
apriteli con una modalità `b`.

```basic
open 1, "notes.txt", "rb"
while (not eof(1))
    print peek(1), " "
wend
close 1
```
## I file e il resto del manuale

`peek` e `poke` sono descritti nel [capitolo 8](08-Interazioni_con_il_sistema.html#peek),
insieme alle funzioni `BFile_*` per copiare, cancellare, collegare e misurare i
file, e ai comandi `attribute` per gli attributi dei file di RenkuOS. `filepanel`
nel [capitolo 9](09-Avvisi_e_pannelli_dei_file.html#filepanel) chiede un nome di
file all'utente.

---------------------------------------------------------------

[Ritorno all'indice](./index.html)

