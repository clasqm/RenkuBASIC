# 5\. Array e dati

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](./indice.html)

---------------------------------------------------------------


Un array contiene molti valori sotto un solo nome. Gli array numerici si scrivono
`a(...)`, quelli di stringa `a$(...)`.

## dim

`dim` crea un array, o ne ingrandisce uno esistente. I suoi argomenti sono
l'indice massimo di ogni dimensione, e gli indici partono da 0, quindi `dim a(5)`
vi lascia gli elementi da `a(0)` a `a(5)` - sei elementi. Gli elementi partono da
0 o da `""`.

```basic
dim a(5)
for i = 1 to 5
    a(i) = i * i
next i
print a(1), a(5)
```
Si possono creare più array su una riga, e gli array possono avere fino a dieci
dimensioni:

```basic
dim a(10, 20), names$(5)
a(3, 4) = 12
names$(0) = "zero"
print a(3, 4), names$(0)
```
Consigliamo di non usare troppe dimensioni. I computer non hanno problemi con
molte dimensioni, ma gli esseri umani sì.

Questo rappresenta un array a una dimensione: `dim a(12)`

![Un array a una sola dimensione](../manual-images/5.0.png)

Il nostro vecchio amico foglio di calcolo illustra l'array a due dimensioni:
`dim a(1000, 3000)`

![array a 2 dimensioni](../manual-images/5.1.png)

Anche tre dimensioni le possiamo gestire: `dim a(6,10,5)`

![un foglio di calcolo a tre dimensioni](../manual-images/5.2.png)

Ma dopo, che aspetto hanno le cose? Se non riuscite a visualizzarlo, non riuscite
a programmarlo. E di sicuro non riuscite a correggerlo. Quindi anche se RenkuBASIC
può gestire array a dieci dimensioni, fidatevi: voi no.

`dim` può solo ingrandire. Chiamarlo di nuovo con una dimensione più grande
conserva i vecchi valori e riempie i nuovi elementi con 0 o `""`; chiamarlo con una
dimensione più piccola non fa nulla. Il numero di dimensioni di un array esistente
non si può cambiare. `redim` è un sinonimo esatto di `dim`.

```basic
dim a(5)
a(3) = 99
dim a(8)
print a(3), a(8)
```
Stampa `99 0`.

Dentro un sottoprogramma, `local a(5)` o `static a(5)` crea un array locale senza
`dim` (vedi il [capitolo 4](04-Cicli_e_condizioni.html#sottoprogrammi)).

## Riferimenti agli array

`a()` con le parentesi vuote si riferisce all'array nel suo insieme. Passate un
riferimento a un array a un sottoprogramma e il sottoprogramma lavora sull'array
di chi ha chiamato, non su una copia, quindi può cambiarne gli elementi. È anche
l'unico modo in cui un sottoprogramma può restituire più valori.

```basic
dim n(5)
fill(n())
print n(1), n(5)

sub fill(arr())
    local i
    for i = 1 to 5 : arr(i) = i : next i
end sub
```
## arraydim()

`n = arraydim(a())` restituisce il numero di dimensioni di un array: 1 per un
vettore, 2 per una matrice, e così via.

```basic
dim a(10, 10), b(10)
print arraydim(a()), arraydim(b())
```
Stampa `2 1`.

## arraysize()

`n = arraysize(a(), d)` restituisce l'indice massimo della dimensione `d`
dell'array. Per `dim a(10, 20)`, `arraysize(a(), 1)` è 10 e `arraysize(a(), 2)` è
20, come i numeri dati a `dim`.

```basic
dim a(10, 20)
for i = 1 to arraysize(a(), 1)
    for j = 1 to arraysize(a(), 2)
        a(i, j) = i * j
    next j
next i
print a(10, 20)
```
## arrayerase()

`arrayerase(a())` cancella un intero array, liberandone la memoria. Segnala
`array 'a()' is Deleted` sull'output standard.

```basic
dim a(5)
a(1) = 1
arrayerase(a())
print "array removed"
```
Solo gli array interi si possono cancellare così; i singoli elementi non si
possono togliere. Mettete un elemento a 0 o a `""` per svuotarlo.

## Dati memorizzati: data e read

`data` memorizza valori letterali nel programma; `read` li riprende, una variabile
alla volta, nell'ordine in cui compaiono. Numeri e stringhe si possono mescolare in
una sola istruzione `data`, e un programma può contenere quante istruzioni `data`
vuole.

```basic
read name$, age
print name$, " is ", age

data "Ada", 36
```
`read` può riempire anche gli elementi di un array. Questo è il modo classico per
caricare una tabella in un array:

```basic
dim prime(5)
for i = 1 to 5 : read prime(i) : next i
print prime(5)

data 2, 3, 5, 7, 11
```
`read` e `data` devono andare d'accordo nel tipo: leggere un numero in una
variabile di stringa o il contrario è un errore. Quando i dati finiscono, `read`
produce un avviso o un errore e la variabile resta a 0 o `""`.

A che cosa può servire? Pensate al formato [Netpbm](https://en.wikipedia.org/wiki/Netpbm).
RenkuOS ha traduttori che scrivono file .pbm e .ppm, file grafici codificati
interamente in ASCII. Si possono memorizzare come istruzioni data, leggere e
ripristinare quando serve, e poi usare come grafica. Così distribuite un solo file
invece di tanti piccoli file grafici che si possono rovinare o perdere. Se volete
vederlo in azione, guardate l'editor di testo Trope negli Esempi.

## restore

`restore` riporta il puntatore dei dati all'inizio, quindi il prossimo `read`
ricomincia dalla prima istruzione `data`. Con un'etichetta, la lettura comincia
dalla prima istruzione `data` dopo quell'etichetta, il che permette più insiemi di
dati indipendenti in un solo programma.

```basic
for pass = 1 to 2
    restore
    read a, b
    print a, b
next pass

data 1, 2
```
Con le etichette:

```basic
restore german
read one, one$
print one, one$
end

label german
data 1, "eins"
```
L'elemento 0 di un array è un elemento normale. Le funzioni di stringa `token()` e
`split()` (vedi il [capitolo 3](03-Stringhe.html#token)) ridimensionano l'array che
ricevono e lasciano inutilizzato l'elemento 0, quindi i cicli sui loro risultati
partono da 1.

Quello che non è possibile (e lo abbiamo provato tante volte) è definire `label1`,
`label2`, `label3` e così via e poi calcolare quale usare: una cosa come
`restore "label" + chr$(choice)` semplicemente non funziona.

Il meglio che potete fare è più o meno

```basic
if choice = 1 then
    restore label1
elsif choice=2 then
    restore label2
else
    restore label3
end if
```
Sì, è goffo. Ma è solo un limite del linguaggio che abbiamo scelto.

---------------------------------------------------------------
[Ritorno all'indice](./indice.html)

