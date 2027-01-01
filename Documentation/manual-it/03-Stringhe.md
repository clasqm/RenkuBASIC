# 3\. Stringhe

---------------------------------------------------------------

**Indice**

{{TOC}}

[Ritorno all'indice](./index.html)

---------------------------------------------------------------


Una stringa è un pezzo di testo. Le variabili di stringa finiscono in `$`, i
valori letterali di stringa sono racchiusi tra virgolette doppie, e le funzioni di
stringa finiscono in `$` quando restituiscono una stringa.

Una stringa è una sequenza di byte, senza limite di lunghezza sotto la memoria
disponibile. Non c'è un tipo carattere separato: una funzione come `len()` conta i
byte, e la maggior parte delle funzioni di questo capitolo lavora sui byte, quindi
un testo UTF-8 si misura in byte e non in caratteri. Usate `ulen()` quando vi
serve il numero di caratteri Unicode in un testo UTF-8. Quando diciamo testo,
intendiamo ASCII a 7 bit
- le lettere e i numeri che vedete su una tastiera inglese. Per ora RenkuBASIC
non va d'accordo con i caratteri Unicode. È una cosa che intendiamo correggere
nelle versioni future.

## Unire le stringhe

L'operatore `\+` unisce le stringhe:

```basic
name$ = "Renku"
print "Hello, " + name$ + "!"
```
`\+` non mescola mai un numero e una stringa: la conversione si fa con `str$()` e
`val()`.

## Confrontare le stringhe

Le stringhe si confrontano lettera per lettera. `=`, `<>`, `<`, `>`, `<=` e `>=`
funzionano tutti e restituiscono 1 o 0:

```basic
if ("apple" < "banana") print "apple comes first"
```
Il confronto distingue le maiuscole dalle minuscole, perché le lettere maiuscole
vengono prima delle minuscole; `lower$()` e `upper$()` aiutano quando il caso non
deve contare.

## Lunghezza e conversione

### len()

`n = len(s$)` restituisce il numero di byte di `s$`.

```basic
print len("RenkuBASIC"), len("")
```
Stampa `10 0`.

### ulen()

`n = ulen(s$)` restituisce il numero di caratteri Unicode di `s$`. La stringa
viene letta come testo UTF-8, quindi i caratteri fuori ASCII contano uno per uno.

```basic
print len("café"), ulen("café")
```
Stampa `5 4`.

### str$()

`s$ = str$(n)` converte un numero in una stringa. Un secondo argomento facoltativo
è un formato, nello stile di `printf` del C oppure come immagine dell'output
voluto con `\#` per le cifre.

```basic
print str$(42), str$(pi, "%2.3f"), str$(1000*pi, "##,###.##")
```
Stampa `42 3.142 3,141.59`. Nelle forme in stile C, `%f` e `%g` con una larghezza
e una precisione si comportano come in C. Nelle forme a immagine, `\#` sta per una
cifra, il punto decimale è un `.` letterale, e le virgole raggruppano le cifre. Un
terzo argomento sostituisce la virgola e il punto, per esempio
`str$(x, "##,###.##", ".,")` per le lingue che scrivono `3.141,59`.

Se il numero non entra nell'immagine - troppe cifre prima del punto - viene
restituita invariata la stringa di formato stessa, quindi controllate i vostri
formati.

### val()

`n = val(s$)` restituisce il numero all'inizio di `s$`. Gli spazi iniziali sono
ammessi; se la stringa non comincia con un numero, `val()` restituisce 0.

```basic
print val("12.5"), val(" 7 apples"), val("none")
```
Stampa `12.5 7 0`.

### asc()

`n = asc(s$)` restituisce il codice del carattere iniziale di `s$`.

```basic
print asc("A"), asc("a")
```
### uasc() e utf8()

`n = uasc(s$)` restituisce il punto di codice Unicode del primo carattere di `s$`.
La stringa viene letta come testo UTF-8. `utf8()` è un sinonimo di `uasc()`.

```basic
print uasc("A"), uasc("葉")
```
Stampa `65 33865`.

### chr$()

`s$ = chr$(n)` restituisce il carattere con codice `n`. I caratteri di controllo
si possono anche scrivere con le sequenze di escape dentro un valore letterale
(vedi il [capitolo 16](16-Miscellanea.html#sequenze-di-escape)).

**Tabella dei codici dei caratteri:**

```
    0 NUL    16 DLE    32      48 0    64 @    80 P    96 `   112 p 
    1 SOH    17 DC1    33 !    49 1    65 A    81 Q    97 a   113 q 
    2 STX    18 DC2    34 "    50 2    66 B    82 R    98 b   114 r 
    3 ETX    19 DC3    35 #    51 3    67 C    83 S    99 c   115 s 
    4 EOT    20 DC4    36 $    52 4    68 D    84 T   100 d   116 t 
    5 ENQ    21 NAK    37 %    53 5    69 E    85 U   101 e   117 u 
    6 ACK    22 SYN    38 &    54 6    70 F    86 V   102 f   118 v 
    7 BEL    23 ETB    39 '    55 7    71 G    87 W   103 g   119 w 
    8 BS     24 CAN    40 (    56 8    72 H    88 X   104 h   120 x 
    9 HT     25 EM     41 )    57 9    73 I    89 Y   105 i   121 y 
   10 LF     26 SUB    42 *    58 :    74 J    90 Z   106 j   122 z 
   11 VT     27 ESC    43 +    59 ;    75 K    91 [   107 k   123 { 
   12 FF     28 FS     44 ,    60 <    76 L    92 \   108 l   124 | 
   13 CR     29 GS     45 -    61 =    77 M    93 ]   109 m   125 } 
   14 SO     30 RS     46 .    62 >    78 N    94 ^   110 n   126 ~ 
   15 SI     31 US     47 /    63 ?    79 O    95 _   111 o   127 DEL 

print "a", chr$(10), "b"
```
Stampa `a` e `b` su righe separate perché il carattere 10 è LF, che sta per Line
Feed (avanzamento di riga). Dei primi 32 caratteri, 10 e 27 sono i soli che
probabilmente interessano ai programmatori RenkuBASIC.

### uchr$()

`s$ = uchr$(n)` restituisce il carattere UTF-8 con punto di codice Unicode `n` in
decimale. Per esempio, `uchr$(33865)` restituisce `葉`. Per la tabella dei punti
di codice, vedi la
[tabella dei caratteri UTF-8](https://www.w3schools.com/charsets/ref_html_utf8.asp).

```basic
print uchr$(33865)
```
Stampa `葉`.

## Scomporre le stringhe

Le posizioni nelle stringhe contano da 1, non da 0.

### left$()

`s$ = left$(text$, n)` restituisce i primi `n` caratteri di `text$`. Si può anche
assegnare ad essa, il che sovrascrive quei caratteri sul posto:

```basic
a$ = "Heiho World!"
left$(a$, 5) = "Hello"
print a$
```
Stampa `Hello World!`. L'assegnazione non cambia mai la lunghezza della stringa.

### right$()

`s$ = right$(text$, n)` restituisce gli ultimi `n` caratteri, e si può assegnare
ad essa come a `left$`.

```basic
print right$("RenkuBASIC", 5)
```
Stampa `BASIC`.

### mid$()

`s$ = mid$(text$, start, n)` restituisce `n` caratteri che cominciano dalla
posizione `start`. Senza il terzo argomento restituisce tutto fino alla fine della
stringa. Si può assegnare anche a `mid$`.

```basic
a$ = "Hello World!"
mid$(a$, 7, 5) = "there"
print a$
```
Stampa `Hello there!`.

### uleft$(), uright$() e umid$()

Queste sono le versioni Unicode di `left$()`, `right$()` e `mid$()`. Contano
posizioni e lunghezze in caratteri Unicode, non in byte. Senza il terzo argomento,
`umid$()` restituisce tutto da `start` alla fine della stringa.

```basic
print uleft$("café", 3), uright$("café", 2), umid$("café", 2, 2)
```
Stampa `caf fé af`.

### instr()

`p = instr(text$, find$)` restituisce la posizione della prima occorrenza di
`find$` in `text$`, oppure 0 se non c'è. Un terzo argomento imposta la posizione
da cui comincia la ricerca.

```basic
print instr("abcabc", "bc"), instr("abcabc", "bc", 3), instr("abc", "z")
```
Stampa `2 5 0`.

### rinstr()

`p = rinstr(text$, find$)` restituisce la posizione dell'ultima occorrenza. Un
terzo argomento imposta da dove comincia la ricerca.

```basic
print rinstr("foofoofoobar", "foo"), instr("foofoofoobar", "foo")
```
Stampa `7 1`.

### token()

`n = token(text$, array$())` divide `text$` in parole e le mette in un array di
stringhe, che viene ridimensionato se serve (vedi il [capitolo 5](05-Array.html)
per gli array). Senza un terzo argomento, spazi e tabulazioni separano le parole;
un terzo argomento è un insieme di caratteri separatori. `token()` non produce mai
token vuoti e restituisce il loro numero. L'elemento 0 dell'array non si usa.

```basic
dim w$(8)
n = token("one,two;three", w$(), ",;")
for i = 1 to n : print w$(i) : next i
```
### split()

`n = split(text$, array$())` è come `token()`, ma tiene i token vuoti: ogni
separatore produce un nuovo token. Restituisce il numero di token.

```basic
dim w$(8)
n = split("a,,b", w$(), ",")
print n, " tokens"
```
Stampa `3 tokens`.

## Cambiare il caso e i bordi

### upper$() e lower$()

`upper$(s$)` restituisce la stringa in maiuscolo, `lower$(s$)` in minuscolo.
Cambiano solo le lettere ASCII. `ucase$()` e `lcase$()` sono sinonimi di `upper$()`
e `lower$()`.

```basic
print upper$("Renku"), lower$("BASIC")
print ucase$("Renku"), lcase$("BASIC")
```
### uupper$(), uucase$(), ulower$() e ulcase$()

Queste sono le versioni Unicode di `upper$()`, `lower$()` e dei loro sinonimi.
Cambiano il caso anche delle lettere Unicode fuori ASCII. `uucase$()` è un
sinonimo di `uupper$()`, e `ulcase$()` è un sinonimo di `ulower$()`.

```basic
print uupper$("café"), ulower$("CAFÉ")
print uucase$("café"), ulcase$("CAFÉ")
```
Stampa `CAFÉ café` su entrambe le righe.

### ltrim$(), rtrim$() e trim$()

Queste tolgono gli spazi bianchi (spazi e tabulazioni) dall'inizio, dalla fine, o
da entrambe le estremità di una stringa.

```basic
a$ = "  Hello  "
print "[" + trim$(a$) + "]", "[" + ltrim$(a$) + "]", "[" + rtrim$(a$) + "]"
```
### chomp$()

`chomp$(s$)` toglie un carattere di nuova riga finale, se c'è. È utile per
l'output di `system$()`, che finisce con una nuova riga (vedi il
[capitolo 8](08-Interazioni_con_il_sistema.html)).

```basic
print "Hello " + chomp$("world\n") + "!"
```
## Cercare con i modelli

### glob()

`glob(text$, pattern$)` restituisce 1 se tutto `text$` corrisponde a `pattern$`. In
un modello, `*` corrisponde a un numero qualsiasi di caratteri (anche nessuno) e
`?` corrisponde a esattamente uno. La corrispondenza distingue le maiuscole dalle
minuscole.

```basic
print glob("abc", "a*"), glob("abc", "a?"), glob("abc", "A*")
```
Stampa `1 0 0`.

## Sostituire il testo

### htm2utf$()

`s$ = htm2utf$(text$)` converte ogni token numerico di carattere HTML in `text$`
nel carattere UTF-8 che rappresenta. I token possono essere decimali (`&#233;`) o
esadecimali (`&#xE9;`). Il resto del testo non cambia.

```basic
print htm2utf$("Caf&#233;")
```
Stampa `Café`.

### utf2htm$()

`s$ = utf2htm$(text$)` converte ogni carattere non ASCII in `text$` in un token
decimale di carattere HTML, usando il punto di codice Unicode. I caratteri ASCII
restano invariati.

```basic
print utf2htm$("Café")
```
Stampa `Caf&#233;`.

### str_replace$()

`str_replace$(text$, find$, replace$)` restituisce `text$` con ogni occorrenza di
`find$` sostituita da `replace$`.

```basic
print str_replace$("one fish, two fish", "fish", "cat")
```
Stampa `one cat, two cat`. La funzione non cambia i suoi argomenti; assegnate il
risultato a una variabile se volete conservarlo.

## Stringhe che cambiano se stesse

`left$()`, `right$()` e `mid$()` sono le sole funzioni che possono stare a
sinistra di un'assegnazione. Non cambiano mai la lunghezza della stringa: la
sostituzione viene scritta sopra i caratteri esistenti, e l'eccesso è scartato (o
la stringa viene riempita con spazi se la sostituzione è più corta, e in quel caso
potete vedere spazi finali).

```basic
s$ = "12345678"
mid$(s$, 3, 4) = "abcd"
print s$
```
Stampa `12abcd78`.

Un altro modo di fare la stessa cosa sarebbe

```basic
s$ = "12345678"
print left$(s$, 2) + "abcd" + mid$(s$, 7)
```
Usate la forma che trovate più comoda.

## Funzioni di stringa con supporto Unicode

I comandi classici per le stringhe sono probabilmente più veloci dei nuovi comandi
Unicode, ma i comandi con supporto Unicode funzionano altrettanto bene su stringhe
puramente ASCII, e il programmatore non deve preoccuparsi se una stringa Unicode
si è intrufolata nei dati. Finché manteniamo entrambi gli insiemi, è probabile che
in una versione futura di RenkuBASIC i comandi classici sopravvivano solo come
sinonimi dei comandi con supporto Unicode.

---------------------------------------------------------------

[Ritorno all'indice](./index.html)
