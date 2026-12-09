# 2\. Numeri

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](./indice.html)

---------------------------------------------------------------


RenkuBASIC ha un solo tipo di variabile numerica: un valore in virgola mobile a
doppia precisione (che cosa significhi lo potete cercare in un manuale del C.
Diciamo solo che è più che sufficiente per i nostri scopi). L'aritmetica intera,
le frazioni, la trigonometria e le operazioni sui bit lavorano tutti sugli stessi
valori; le funzioni che hanno bisogno di un intero (le funzioni sui bit, per
esempio) convertono il loro argomento in silenzio.

Ne segue che non ha molto senso forzare i numeri in formato intero: il programma
non risparmia memoria e non diventa più veloce. Se siete abituati a indicare le
variabili intere con il simbolo %, potete farlo, ma sarà solo un piccolo promemoria
per voi stessi. Una divisione disattenta può togliere la parte intera alla
variabile lasciando il % al suo posto.

## Operatori aritmetici


|Operatore|Significato              |Esempio        |
|---|---|---|
|`\+`   |addizione             |`print 2 + 3`  |
|`\-`   |sottrazione, negazione|`print 5 - 2, -7`|
|`*`    |moltiplicazione       |`print 3 * 4`  |
|`/`     |divisione             |`print 7 / 2`  |
|`^` o `**`|elevamento a potenza       |`print 2 ^ 10` |

`/` produce sempre una frazione: `7/2` è 3.5, non 3. Usate `int()` o `floor()` per
ottenere un numero intero.

```basic
print 2 + 3, 10 - 4, 6 * 7, 7 / 2, 2 ^ 8
```
Il risultato è `5 6 42 3.5 256`.

L'elevamento a potenza dà un risultato solo quando quel risultato è un numero
reale: la potenza di un numero negativo con esponente frazionario non viene
calcolata. Gli esponenti frazionari servono a estrarre le radici, quindi `x ^ 0.5`
è la radice quadrata di `x`:

```basic
print 9 ^ 0.5, 27 ^ (1/3)
```
Vale la precedenza usuale: prima l'elevamento a potenza, poi la negazione, poi `*`
e `/`, poi `\+` e `\-`; le parentesi la cambiano.

```basic
print 2 + 3 * 4, (2 + 3) * 4
```
## Operatori di confronto

I confronti producono 1 quando sono veri e 0 quando sono falsi, e si possono
usare ovunque si possa usare un numero.


|Operatore    |Significato                                                        |
|---|---|
|`=`         |uguale (in un'espressione; `=` all'inizio di un'istruzione assegna)|
|`<>`        |diverso                                                      |
|`<`, `>`, `<=`, `>=`|minore, maggiore, minore o uguale, maggiore o uguale                 |

```basic
print 2 = 2, 2 <> 2, 3 < 4, 3 >= 4
```
Questo stampa `1 0 1 0`.

## Operatori logici

`and`, `or` e `not` lavorano su condizioni. `and` e `or` usano scorciatoie
logiche: la valutazione si ferma appena la risposta è nota.

```basic
a = 0
if (a <> 0 and 10 / a > 2) print "impossible"
print "no division by zero happened"
```
RenkuBASIC riconosce la vecchia parola chiave `let`: `a = 0` e `let a = 0` hanno
la stessa funzione. Ma oggi sembra terribilmente antiquato.

Inoltre a tutti noi piace il codice ordinato, ma a RenkuBASIC non importa se ci
sono spazi intorno al simbolo =. I programmatori Bash tirano un enorme sospiro di
sollievo.

**Costanti**

### pi

La costante 3.14159265359. È una costante, non una funzione: scrivete `pi`, non
`pi()`, e non assegnatele valori.

```basic
print "The sine of 30 degrees is ", sin(30 * pi / 180)
```
### euler

La costante 2.71828182864, la base del logaritmo naturale.

```basic
print euler
```
## Arrotondamento e numeri interi

### abs()

`y = abs(x)` restituisce il valore assoluto di `x`.

```basic
print abs(-2), abs(2)
```
Stampa `2 2`.

### sig()

`y = sig(x)` restituisce 1, -1 o 0, secondo il segno di `x`.

```basic
print sig(-3), sig(0), sig(3)
```
### int()

`y = int(x)` restituisce la parte intera di `x`, scartando la frazione e
arrotondando verso lo zero, quindi `int(-2.5)` è -2.

```basic
print int(2.5), int(-2.3)
```
### frac()

`y = frac(x)` restituisce la parte frazionaria di `x`, cioè `x - int(x)`.

```basic
for a = 1 to 3
    print frac(sqr(a))
next a
```
### floor()

`y = floor(x)` restituisce il più grande intero non maggiore di `x`. Per i numeri
negativi questo è diverso da `int()`: `floor(-1.5)` è -2.

```basic
print int(-1.5), floor(-1.5)
```
Stampa `\-1 -2`.

### ceil()

`y = ceil(x)` restituisce il più piccolo intero non minore di `x`.

```basic
print ceil(1.5), ceil(2)
```
Stampa `2 2`.

### round()

`y = round(x)` restituisce l'intero più vicino, con le metà arrotondate lontano
dallo zero, quindi `round(2.5)` è 3 e `round(-2.5)` è -3.

```basic
print round(2.3), round(2.5), round(-2.5)
```
## Potenze e radici

### sqr()

`y = sqr(x)` restituisce il quadrato di `x`, lo stesso di `x ^ 2`.

```basic
for a = 1 to 3
    print a, sqr(a)
next a
```
### sqrt()

`y = sqrt(x)` restituisce la radice quadrata di `x`, lo stesso di `x ^ 0.5`.

```basic
for a = 1 to 3
    print a, sqrt(a)
next a
```
## Trigonometria

Tutte le funzioni trigonometriche prendono e restituiscono radianti, non gradi.
Moltiplicate per `pi / 180` per convertire i gradi in radianti.

### sin() e cos()

`y = sin(angle)` e `y = cos(angle)` restituiscono il seno e il coseno di un angolo
in radianti.

```basic
for d = 0 to 90 step 30
    print d, sin(d * pi / 180), cos(d * pi / 180)
next d
```
### tan()

`y = tan(angle)` restituisce la tangente di un angolo in radianti.

```basic
print tan(45 * pi / 180)
```
### asin(), acos() e atan()

Queste sono le funzioni inverse: restituiscono l'angolo (in radianti) il cui
seno, coseno o tangente è l'argomento.

`atan()` ha una forma a due argomenti. `atan(y, x)` restituisce l'angolo del punto
`(x, y)`, nell'intervallo da `\-pi` a `pi`, mentre `atan(y/x)` è limitato da
`\-pi/2` a `pi/2`.

```basic
print asin(0.5), acos(0.5), atan(1)
print atan(-0, -1), atan(-0, 1)
```
### exp() e log()

`exp(x)` restituisce `e` elevato alla potenza `x`; `log(x)` restituisce il
logaritmo naturale, e `log(x, base)` il logaritmo in un'altra base.

```basic
print exp(1), log(euler), log(8, 2)
```
Stampa `2.71828 1 3`.

## Massimo, minimo e resto

### max() e min()

`max(a, b)` e `min(a, b)` restituiscono il maggiore e il minore dei loro due
argomenti.

```basic
print max(3, 7), min(3, 7)
```
### mod()

`mod(a, b)` restituisce il resto della divisione `a / b`. Per i numeri positivi è
lo stesso di `a - b * int(a / b)`.

```basic
for a = 1 to 6
    print a, mod(a, 3)
next a
```
## Numeri casuali

### ran()

`ran()` restituisce un numero casuale da 0 fino a 1 escluso. `ran(n)` ne
restituisce uno da 0 fino a `n` escluso.

```basic
for a = 1 to 3
    print ran(), int(ran(100))
next a
```
La sequenza è inizializzata dall'orologio quando il programma parte, quindi ogni
esecuzione è diversa.

## Operazioni sui bit

Le funzioni sui bit convertono i loro argomenti in interi a 32 bit e lavorano
sulla loro rappresentazione binaria.

### and(), or(), xor() e eor()

```basic
print and(6, 3), or(6, 3), xor(7, 4)
```
Stampa `2 7 3`. `eor()` è un altro nome di `xor()`.

### bitnot()

`bitnot(x)` inverte ogni bit di `x`.

```basic
print bin$(bitnot(17))
```
### shl() e shr()

`shl(x, n)` sposta `x` di `n` bit a sinistra, riempiendo con zeri, che è una
moltiplicazione per 2^n. `shr(x, n)` sposta a destra, scartando i bit che escono.

```basic
for i = 0 to 5
    print shl(1, i), shr(32, i)
next i
```
## Conversione dei numeri

### bin$()

`bin$(n)` restituisce la rappresentazione binaria di un numero come stringa. I
numeri negativi ricevono un `\-` iniziale.

```basic
for a = 1 to 5
    print a, bin$(a)
next a
```
### hex$()

`hex$(n)` restituisce la rappresentazione esadecimale di un numero.

```basic
print hex$(255), hex$(4095)
```
### dec()

`dec(s$)` converte una stringa esadecimale in un numero, e `dec(s$, 2)` una
stringa binaria. Sono supportate solo le basi 2 e 16.

```basic
print dec("ff"), dec("1010", 2)
```
Stampa `255 10`.

### str$() e val()

`str$(n)` converte un numero in una stringa e `val(s$)` converte in numero il
numero iniziale di una stringa. Sono descritti con le altre funzioni di stringa
nel [capitolo 3](03-Stringhe.html).

## Stampare i numeri

`print` stampa un numero senza zeri finali e con tutte le cifre che il valore
richiede; i valori molto grandi e molto piccoli passano alla notazione con
esponente. Per controllare il formato, usate `print using` (vedi il
[capitolo 7](07-Stampa_sulla_console.html#print-using)).

```basic
print 1/3, 1e20, 1e-20
```

---------------------------------------------------------------
[Ritorno all'indice](./indice.html)

