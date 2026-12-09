# 4\. Cicli, condizioni e sottoprogrammi

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](./indice.html)

---------------------------------------------------------------


Questo capitolo tratta le istruzioni che decidono che cosa viene eseguito dopo:
i salti condizionali, i cicli, i salti e i sottoprogrammi.

## Condizioni

Una condizione è un'espressione ordinaria. `true` vale 1 e `false` vale 0, e
entrambe le parole si possono usare al posto dei numeri:

```basic
ok = true
if (not ok) print "never"
```
`and`, `or` e `not` combinano le condizioni. Si può scrivere `!` per `not`, e le
parentesi rendono chiaro il raggruppamento. Sia `and` sia `or` smettono di
valutare appena il risultato è noto (vedi il
[capitolo 1](01-Introduzione.html#espressioni-e-condizioni)).


|Parola chiave|Significato|
|---|---|
|`true` |1      |
|`false`|0      |
|`not`, `!`|negozione |

```basic
a = 5
if (a > 0 and a < 10) print "single digit"
if (not (a > 10)) print "smaller than eleven"
```
## if

Ci sono due forme. La forma breve non ha `then` e finisce alla fine della riga,
quindi solo una riga può essere condizionale:

```basic
if (2 < 3) print "the short form"
```
La forma lunga usa `then` e va chiusa con `endif` (o `fi`, o `end if`):

```basic
a = 2
if (a = 1) then
    print "one"
elsif (a = 2)
    print "two"
else
    print "something else"
endif
```
`elsif` si può scrivere anche `elseif`, e ogni `elsif` può avere un `then`
facoltativo. Il ramo `else` è facoltativo. Dopo un `else` non può venire una
condizione; per quello usate `elsif`.

### if ... then su una riga

Dopo `then` possono venire istruzioni sulla stessa riga; in quel caso `endif`
serve ancora se la costruzione deve occupare più righe. Tenete separate le due
forme e la regola è semplice: `then` più nuova riga richiede `endif`; senza `then`
la condizione vale solo per la riga.

## switch

`switch` confronta un'espressione con una serie di valori. Ogni ramo comincia con
`case`, e l'intera istruzione finisce con `end switch`. A differenza di alcuni
dialetti BASIC, un ramo **non** finisce da solo: usate `break`, altrimenti viene
eseguito anche il caso successivo.

```basic
n = 3
switch n
    case 1 : print "one" : break
    case 2 : print "two" : break
    default : print "many"
end switch
```
Più etichette `case` possono condividere un ramo. Un ramo `default` è facoltativo
e prende tutto quello che non ha corrisposto a un `case`.

```basic
switch n
    case 2 : case 3 : print "two or three" : break
    case 4 : print "four" : break
end switch
```
`case` confronta numeri con numeri e stringhe con stringhe; l'espressione dello
`switch` decide quale dei due.

## Cicli

### for ... next

`for` fa contare una variabile attraverso un intervallo. `step` imposta
l'incremento, che può essere negativo; il valore predefinito è 1. `next` può
nominare la variabile o no.

```basic
for a = 1 to 5
    print a
next a
```
I limiti e il passo vengono valutati di nuovo a ogni passaggio, quindi possono
dipendere dalla variabile del ciclo.

```basic
for a = 10 to 1 step -3
    print a
next
```
### while ... wend

`while` verifica la sua condizione prima di ogni passaggio, quindi il corpo può
non essere eseguito mai. `wend` si può scrivere `end while`.

```basic
a = 1
while (a <= 3)
    print a
    a = a + 1
wend
```
### repeat ... until

`repeat` verifica la sua condizione dopo ogni passaggio, quindi il corpo viene
eseguito almeno una volta, e continua a ripetere **finché** la condizione non
diventa vera.

```basic
a = 1
repeat
    print a
    a = a + 1
until (a > 3)
```
### do ... loop

`do` e `loop` creano un ciclo senza fine; uscitene con `break` o `goto`.

```basic
a = 1
do
    print a
    a = a + 1
    if (a > 3) break
loop
```
### break e continue

`break` esce dal ciclo o dallo `switch` più interno. `continue` avvia subito il
passaggio successivo di un ciclo `for`, `while`, `repeat` o `do`; la condizione
del ciclo viene verificata di nuovo per `for` e `while`, ma non per `repeat` e
`do`.

```basic
for a = 1 to 6
    if (mod(a, 2) = 0) continue
    print a
next a
```
Stampa i numeri dispari `1 3 5`.

## Salti

`goto` continua da un'etichetta o da un numero di riga; `gosub` ricorda anche da
dove è venuto, e `return` torna lì.

```basic
goto skip
print "never"
label skip
print "here"
print "before"
gosub hello
print "after"
end
label hello
print "inside"
return
```
Le etichette sono locali al programma o alla libreria in cui appaiono, quindi due
librerie possono usare lo stesso nome di etichetta. `goto` può uscire da un ciclo
ma non va usato per uscire da un sottoprogramma.

`on goto` e `on gosub` scelgono una destinazione da un elenco, per numero. Un
numero di 1 o meno sceglie la prima destinazione; un numero oltre la fine sceglie
l'ultima, quindi la prima e l'ultima voce sono comodi ripieghi.

```basic
choice = 2
on choice goto first, second, first
label first
print "first"
end
label second
print "second"
```
## Sottoprogrammi

`sub` definisce un sottoprogramma con un nome, un elenco di parametri
facoltativo, un corpo e `end sub`. Un nome che finisce in `$` restituisce una
stringa; ogni altro nome restituisce un numero.

```basic
print twice(21)

sub twice(n)
    return n * 2
end sub
```
Un sottoprogramma può essere chiamato prima che compaia la sua definizione, può
usare `return` in qualsiasi punto, e `return` senza un valore dà 0 o la stringa
vuota. Gli argomenti mancanti valgono 0 o `""`.

```basic
print greet$("Renku")

sub greet$(name$)
    return "Hello, " + name$ + "!"
end sub
```
I parametri sono sempre locali. Le altre variabili sono globali se non dichiarate
diversamente:

- `local` rende una variabile locale a questa chiamata, che parte da 0 o da `""`
  ogni volta;
- `static` rende una variabile locale al sottoprogramma ma ne conserva il valore
  tra una chiamata e l'altra;
- gli array si possono dichiarare locali o statici senza `dim`.

```basic
count()
count()


sub count()
    static calls
    calls = calls + 1
    print calls
end sub
```
`numparams` (scritto anche `numparam`) contiene il numero di argomenti
effettivamente passati, il che permette a un sottoprogramma di servire più forme
di chiamata:

```basic
print part$("123456789", 4)
print part$("123456789", 3, 7)

sub part$(a$, startpos, endpos)
    if (numparams = 2) return mid$(a$, startpos)
    return mid$(a$, startpos, endpos - startpos + 1)
end sub
```
`from` e `to` sono parole riservate (vedi il
[capitolo 16](16-Miscellanea.html#parole-riservate)), ed è per questo che i
parametri qui sopra si chiamano `startpos` e `endpos`.

Un sottoprogramma e un array non possono avere lo stesso nome, perché `name(...)`
è ambiguo tra una chiamata e un elemento.

## Librerie e import

Una libreria è un file `.yab` che definisce sottoprogrammi e variabili. `import`
la carica; il nome del file si dà senza `.yab`.

```basic
import mylib

print mylib.square(5)
```
I sottoprogrammi marcati con `export` sono disponibili anche senza il prefisso
della libreria; quelli non marcati solo con il prefisso:

```basic
export sub square(n)
    return n * n
end sub
```
`import` cerca nella directory corrente, poi in `libs` e `subs` sotto di essa,
poi nella directory delle impostazioni di RenkuBASIC
(`/boot/home/config/settings/renkubasic`) o nella directory data con
`\-librarypath` (vedi il [capitolo 1](01-Introduzione.html#opzioni-della-riga-di-comando)).

## Terminare il programma

`end` ferma il programma. Se è stata aperta una finestra o è stato pulito lo
schermo, l'interprete stampa `\---Program done, press RETURN---` e aspetta, così
si può leggere l'output. `exit` ferma subito e può portare un codice di uscita
(vedi il [capitolo 8](08-Interazioni_con_il_sistema.html#exit)).

## Interruzioni

Ctrl-C di solito ferma il programma con un errore. `on interrupt continue` ignora
Ctrl-C finché il programma non finisce o finché `on interrupt break` non ripristina
il comportamento predefinito. Usarlo intorno all'aggiornamento di un file è una
precauzione sensata.

```basic
on interrupt continue
print "critical work"
on interrupt break
```

---------------------------------------------------------------
[Ritorno all'indice](./indice.html)

