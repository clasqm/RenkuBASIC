# 2\. Zahlen

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](./index.html)

---------------------------------------------------------------


RenkuBASIC kennt nur eine Art von Zahlenvariablen: eine Gleitkommazahl doppelter
Genauigkeit (Was das bedeutet, können Sie in einem C-Handbuch nachschlagen.
Sagen wir einfach, dass es für unsere Zwecke mehr als genug ist). Ganzzahlige
Arithmetik, Brüche, Trigonometrie und Bitoperationen arbeiten alle mit denselben
Werten; Funktionen, die eine Ganzzahl brauchen (etwa die Bitfunktionen), wandeln
ihr Argument stillschweigend um.

Die Folge ist, dass es wenig Sinn hat, Ihre Zahlen in ein Ganzzahlformat zu
zwängen - Ihr Programm spart weder Speicher noch läuft es schneller. Wenn Sie
gewohnt sind, Ganzzahlvariablen mit dem Symbol % zu kennzeichnen, können Sie das
tun, aber es ist nur eine kleine Erinnerung für Sie selbst. Eine abweichende
Division kann Ihre Variable wieder zur Nicht-Ganzzahl machen und das % bleibt
stehen.

## Rechenoperatoren


|Operator|Bedeutung              |Beispiel        |
|---|---|---|
|`\+`   |Addition             |`print 2 + 3`  |
|`\-`   |Subtraktion, Negation|`print 5 - 2, -7`|
|`*`    |Multiplikation       |`print 3 * 4`  |
|`/`     |Division             |`print 7 / 2`  |
|`^` oder `**`|Potenzierung       |`print 2 ^ 10` |

`/` ergibt immer einen Bruch: `7/2` ist 3.5, nicht 3. Verwenden Sie `int()` oder
`floor()`, um eine ganze Zahl zu erhalten.

```basic
print 2 + 3, 10 - 4, 6 * 7, 7 / 2, 2 ^ 8
```
Das Ergebnis ist `5 6 42 3.5 256`.

Die Potenzierung ergibt nur dann ein Ergebnis, wenn dieses Ergebnis eine reelle
Zahl ist: Die Potenz einer negativen Zahl mit einem Bruchexponenten wird nicht
berechnet. Bruchexponenten sind ein Weg, Wurzeln zu ziehen, daher ist `x ^ 0.5`
die Quadratwurzel aus `x`:

```basic
print 9 ^ 0.5, 27 ^ (1/3)
```
Es gilt die übliche Rangfolge: zuerst Potenzierung, dann Negation, dann `*` und
`/`, dann `\+` und `\-`; Klammern ändern sie.

```basic
print 2 + 3 * 4, (2 + 3) * 4
```
## Vergleichsoperatoren

Vergleiche ergeben 1 bei wahr und 0 bei falsch, und dürfen überall stehen, wo eine
Zahl stehen darf.


|Operator    |Bedeutung                                                        |
|---|---|
|`=`         |gleich (in einem Ausdruck; `=` am Anfang einer Anweisung weist zu)|
|`<>`        |ungleich                                                      |
|`<`, `>`, `<=`, `>=`|kleiner, größer, kleiner oder gleich, größer oder gleich        |

```basic
print 2 = 2, 2 <> 2, 3 < 4, 3 >= 4
```
Das gibt `1 0 1 0` aus.

## Logische Operatoren

`and`, `or` und `not` arbeiten mit Bedingungen. `and` und `or` verwenden logische
Abkürzungen: Die Auswertung endet, sobald die Antwort bekannt ist.

```basic
a = 0
if (a <> 0 and 10 / a > 2) print "impossible"
print "no division by zero happened"
```
RenkuBASIC kennt das alte Schlüsselwort `let`: `a = 0` und `let a = 0` wirken
gleich. Aber das sieht heutzutage schrecklich altmodisch aus.

Außerdem mögen wir alle sauberen, geordneten Code, aber RenkuBASIC ist es egal,
ob um das =-Zeichen Leerzeichen stehen. Bash-Programmierer atmen erleichtert auf.

**Konstanten**

### pi

Die Konstante 3.14159265359. Sie ist eine Konstante, keine Funktion: Schreiben
Sie `pi`, nicht `pi()`, und weisen Sie ihr nichts zu.

```basic
print "The sine of 30 degrees is ", sin(30 * pi / 180)
```
### euler

Die Konstante 2.71828182864, die Basis des natürlichen Logarithmus.

```basic
print euler
```
## Runden und ganze Zahlen

### abs()

`y = abs(x)` gibt den Absolutwert von `x` zurück.

```basic
print abs(-2), abs(2)
```
Gibt `2 2` aus.

### sig()

`y = sig(x)` gibt 1, -1 oder 0 zurück, je nach Vorzeichen von `x`.

```basic
print sig(-3), sig(0), sig(3)
```
### int()

`y = int(x)` gibt den ganzzahligen Teil von `x` zurück, verwirft den Bruchteil
und rundet Richtung null, daher ist `int(-2.5)` gleich -2.

```basic
print int(2.5), int(-2.3)
```
### frac()

`y = frac(x)` gibt den Bruchteil von `x` zurück, also `x - int(x)`.

```basic
for a = 1 to 3
    print frac(sqr(a))
next a
```
### floor()

`y = floor(x)` gibt die größte Ganzzahl zurück, die nicht größer als `x` ist.
Bei negativen Zahlen unterscheidet sich das von `int()`: `floor(-1.5)` ist -2.

```basic
print int(-1.5), floor(-1.5)
```
Gibt `\-1 -2` aus.

### ceil()

`y = ceil(x)` gibt die kleinste Ganzzahl zurück, die nicht kleiner als `x` ist.

```basic
print ceil(1.5), ceil(2)
```
Gibt `2 2` aus.

### round()

`y = round(x)` gibt die nächste Ganzzahl zurück, wobei Hälften von null weg
gerundet werden, daher ist `round(2.5)` gleich 3 und `round(-2.5)` gleich -3.

```basic
print round(2.3), round(2.5), round(-2.5)
```
## Potenzen und Wurzeln

### sqr()

`y = sqr(x)` gibt das Quadrat von `x` zurück, dasselbe wie `x ^ 2`.

```basic
for a = 1 to 3
    print a, sqr(a)
next a
```
### sqrt()

`y = sqrt(x)` gibt die Quadratwurzel von `x` zurück, dasselbe wie `x ^ 0.5`.

```basic
for a = 1 to 3
    print a, sqrt(a)
next a
```
## Trigonometrie

Alle trigonometrischen Funktionen nehmen und liefern Bogenmaß, nicht Grad.
Multiplizieren Sie mit `pi / 180`, um Grad in Bogenmaß umzurechnen.

### sin() und cos()

`y = sin(angle)` und `y = cos(angle)` geben Sinus und Kosinus eines Winkels im
Bogenmaß zurück.

```basic
for d = 0 to 90 step 30
    print d, sin(d * pi / 180), cos(d * pi / 180)
next d
```
### tan()

`y = tan(angle)` gibt den Tangens eines Winkels im Bogenmaß zurück.

```basic
print tan(45 * pi / 180)
```
### asin(), acos() und atan()

Das sind die Umkehrfunktionen: Sie geben den Winkel (im Bogenmaß) zurück, dessen
Sinus, Kosinus oder Tangens das Argument ist.

`atan()` hat eine Form mit zwei Argumenten. `atan(y, x)` gibt den Winkel des
Punktes `(x, y)` im Bereich `\-pi` bis `pi` zurück, während `atan(y/x)` auf
`\-pi/2` bis `pi/2` beschränkt ist.

```basic
print asin(0.5), acos(0.5), atan(1)
print atan(-0, -1), atan(-0, 1)
```
### exp() und log()

`exp(x)` gibt `e` hoch `x` zurück; `log(x)` gibt den natürlichen Logarithmus
zurück und `log(x, base)` den Logarithmus zu einer anderen Basis.

```basic
print exp(1), log(euler), log(8, 2)
```
Gibt `2.71828 1 3` aus.

## Maximum, Minimum und Rest

### max() und min()

`max(a, b)` und `min(a, b)` geben den größeren und den kleineren ihrer beiden
Argumente zurück.

```basic
print max(3, 7), min(3, 7)
```
### mod()

`mod(a, b)` gibt den Rest der Division `a / b` zurück. Bei positiven Zahlen ist
das dasselbe wie `a - b * int(a / b)`.

```basic
for a = 1 to 6
    print a, mod(a, 3)
next a
```
## Zufallszahlen

### ran()

`ran()` gibt eine Zufallszahl von 0 bis ausschließlich 1 zurück. `ran(n)` gibt
eine von 0 bis ausschließlich `n` zurück.

```basic
for a = 1 to 3
    print ran(), int(ran(100))
next a
```
Die Folge wird beim Programmstart aus der Uhr gesetzt, daher ist jeder Lauf
anders.

## Bitoperationen

Die Bitfunktionen wandeln ihre Argumente in 32-Bit-Ganzzahlen um und arbeiten
mit deren Binärdarstellung.

### and(), or(), xor() und eor()

```basic
print and(6, 3), or(6, 3), xor(7, 4)
```
Gibt `2 7 3` aus. `eor()` ist ein anderer Name für `xor()`.

### bitnot()

`bitnot(x)` kehrt jedes Bit von `x` um.

```basic
print bin$(bitnot(17))
```
### shl() und shr()

`shl(x, n)` verschiebt `x` um `n` Bits nach links, füllt mit Nullen auf, was
einer Multiplikation mit 2^n entspricht. `shr(x, n)` verschiebt nach rechts und
verwirft die Bits, die herausfallen.

```basic
for i = 0 to 5
    print shl(1, i), shr(32, i)
next i
```
## Zahlenumwandlung

### bin$()

`bin$(n)` gibt die Binärdarstellung einer Zahl als Zeichenkette zurück. Negative
Zahlen bekommen ein führendes `\-`.

```basic
for a = 1 to 5
    print a, bin$(a)
next a
```
### hex$()

`hex$(n)` gibt die Hexadezimaldarstellung einer Zahl zurück.

```basic
print hex$(255), hex$(4095)
```
### dec()

`dec(s$)` wandelt eine Hexadezimalzeichenkette in eine Zahl um, und `dec(s$, 2)`
eine Binärzeichenkette. Nur die Basen 2 und 16 werden unterstützt.

```basic
print dec("ff"), dec("1010", 2)
```
Gibt `255 10` aus.

### str$() und val()

`str$(n)` wandelt eine Zahl in eine Zeichenkette um und `val(s$)` wandelt die
führende Zahl in einer Zeichenkette in eine Zahl um. Sie werden mit den anderen
Zeichenkettenfunktionen in [Kapitel 3](03-Zeichenketten.html) beschrieben.

## Zahlen ausgeben

`print` gibt eine Zahl ohne abschließende Nullen aus, mit so vielen Stellen, wie
der Wert braucht; sehr große und sehr kleine Werte wechseln in die
Exponentialschreibweise. Um das Format zu steuern, verwenden Sie `print using`
(siehe [Kapitel 7](07-Bildschirmausgabe.html#print-using)).

```basic
print 1/3, 1e20, 1e-20
```

---------------------------------------------------------------

[Zurück zum Inhalt](./index.html)


