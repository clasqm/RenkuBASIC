# 3\. Zeichenketten

---------------------------------------------------------------

**Inhalt**

{{TOC}}

[Zurück zum Inhalt](./index.html)

---------------------------------------------------------------


Eine Zeichenkette ist ein Stück Text. Zeichenkettenvariablen enden auf `$`,
Zeichenkettenliterale stehen in doppelten Anführungszeichen, und
Zeichenkettenfunktionen enden auf `$`, wenn sie eine Zeichenkette zurückgeben.

Eine Zeichenkette ist eine Folge von Bytes, ohne Längenbegrenzung unterhalb des
verfügbaren Speichers. Es gibt keinen eigenen Zeichentyp: Ein Schlüsselwort wie
`len()` zählt Bytes, und die meisten Funktionen hier arbeiten mit Bytes, daher wird ein
UTF-8-Text in Bytes statt in Zeichen gemessen. Verwenden Sie `ulen()`, wenn Sie
die Anzahl der Unicode-Zeichen in UTF-8-Text brauchen. Wenn wir von Text sprechen, meinen
wir 7-Bit-ASCII - die Buchstaben und Zahlen, die Sie auf einer US-englischen
Tastatur sehen. Im Moment arbeitet RenkuBASIC nicht gut mit Unicode-Zeichen
zusammen. Das wollen wir in zukünftigen Versionen beheben.

## Zeichenketten verknüpfen

Der Operator `\+` verknüpft Zeichenketten:

```basic
name$ = "Renku"
print "Hello, " + name$ + "!"
```
`\+` mischt nie eine Zahl und eine Zeichenkette: Die Umwandlung geschieht mit
`str$()` und `val()`.

## Zeichenketten vergleichen

Zeichenketten werden Buchstabe für Buchstabe verglichen. `=`, `<>`, `<`, `>`,
`<=` und `>=` funktionieren alle und ergeben 1 oder 0:

```basic
if ("apple" < "banana") print "apple comes first"
```
Der Vergleich unterscheidet Groß- und Kleinschreibung, weil Großbuchstaben vor
Kleinbuchstaben einsortiert werden; `lower$()` und `upper$()` helfen, wenn die
Schreibung keine Rolle spielen soll.

## Länge und Umwandlung

### len()

`n = len(s$)` gibt die Anzahl der Bytes in `s$` zurück.

```basic
print len("RenkuBASIC"), len("")
```
Gibt `10 0` aus.

### ulen()

`n = ulen(s$)` gibt die Anzahl der Unicode-Zeichen in `s$` zurück. Die
Zeichenkette wird als UTF-8-Text gelesen, daher zählt jedes Zeichen außerhalb von
ASCII als ein Zeichen.

```basic
print len("café"), ulen("café")
```
Gibt `5 4` aus.

### str$()

`s$ = str$(n)` wandelt eine Zahl in eine Zeichenkette um. Ein optionales zweites
Argument ist ein Format, entweder im Stil von `printf` aus C oder als Bild der
gewünschten Ausgabe mit `\#` für Ziffern.

```basic
print str$(42), str$(pi, "%2.3f"), str$(1000*pi, "##,###.##")
```
Gibt `42 3.142 3,141.59` aus. In den Formen im C-Stil verhalten sich `%f` und
`%g` mit Breite und Genauigkeit wie in C. In den Bildformen steht `\#` für eine
Ziffer, der Dezimalpunkt ist ein wörtliches `.`, und Kommas gruppieren Ziffern.
Ein drittes Argument ersetzt das Komma und den Punkt, z. B.
`str$(x, "##,###.##", ".,")` für Sprachen, die `3.141,59` schreiben.

Passt die Zahl nicht ins Bild — zu viele Ziffern vor dem Punkt —, wird die
Formatzeichenkette selbst unverändert zurückgegeben, prüfen Sie also Ihre
Formate.

### val()

`n = val(s$)` gibt die Zahl am Anfang von `s$` zurück. Führende Leerzeichen sind
erlaubt; beginnt die Zeichenkette nicht mit einer Zahl, gibt `val()` 0 zurück.

```basic
print val("12.5"), val(" 7 apples"), val("none")
```
Gibt `12.5 7 0` aus.

### asc()

`n = asc(s$)` gibt den Zeichencode des ersten Zeichens von `s$` zurück.

```basic
print asc("A"), asc("a")
```
### uasc() und utf8()

`n = uasc(s$)` gibt den Unicode-Codepunkt des ersten Zeichens von `s$` zurück.
Die Zeichenkette wird als UTF-8-Text gelesen. `utf8()` ist ein Synonym für
`uasc()`.

```basic
print uasc("A"), uasc("葉")
```
Gibt `65 33865` aus.

### chr$()

`s$ = chr$(n)` gibt das Zeichen mit dem Code `n` zurück. Die Steuerzeichen
können auch mit Escape-Sequenzen in einem Literal geschrieben werden (siehe
[Kapitel 16](16-Verschiedenes.md#escape-sequences)).

**Tabelle der Zeichencodes:**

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
Gibt `a` und `b` in getrennten Zeilen aus, weil Zeichen 10 LF ist, was Line Feed
bedeutet. Von den ersten 32 Zeichen sind 10 und 27 die einzigen, die für
RenkuBASIC-Programmierer wahrscheinlich interessant sind.

### uchr$()

`s$ = uchr$(n)` gibt das UTF-8-Zeichen mit dem Unicode-Codepunkt `n` in
Dezimalschreibweise zurück. Zum Beispiel gibt `uchr$(33865)` `葉` zurück. Für
die Tabelle der Codepunkte siehe die
[UTF-8-Zeichentabelle](https://www.w3schools.com/charsets/ref_html_utf8.asp).

```basic
print uchr$(33865)
```
Gibt `葉` aus.

## Zeichenketten zerlegen

Zeichenpositionen zählen ab 1, nicht ab 0.

### left$()

`s$ = left$(text$, n)` gibt die ersten `n` Zeichen von `text$` zurück. Man kann
ihm auch zuweisen, was diese Zeichen an Ort und Stelle überschreibt:

```basic
a$ = "Heiho World!"
left$(a$, 5) = "Hello"
print a$
```
Gibt `Hello World!` aus. Eine Zuweisung ändert nie die Länge der Zeichenkette.

### right$()

`s$ = right$(text$, n)` gibt die letzten `n` Zeichen zurück und kann auf dieselbe
Weise wie `left$` zugewiesen werden.

```basic
print right$("RenkuBASIC", 5)
```
Gibt `BASIC` aus.

### mid$()

`s$ = mid$(text$, start, n)` gibt `n` Zeichen ab Position `start` zurück. Ohne
das dritte Argument gibt es alles bis zum Ende der Zeichenkette zurück. `mid$`
kann ebenfalls zugewiesen werden.

```basic
a$ = "Hello World!"
mid$(a$, 7, 5) = "there"
print a$
```
Gibt `Hello there!` aus.

### uleft$(), uright$() und umid$()

Dies sind die Unicode-fähigen Versionen von `left$()`, `right$()` und `mid$()`.
Sie zählen Positionen und Längen in Unicode-Zeichen, nicht in Bytes. Ohne das
dritte Argument gibt `umid$()` alles von `start` bis zum Ende der Zeichenkette
zurück.

```basic
print uleft$("café", 3), uright$("café", 2), umid$("café", 2, 2)
```
Gibt `caf fé af` aus.

### instr()

`p = instr(text$, find$)` gibt die Position des ersten Vorkommens von `find$` in
`text$` zurück, oder 0, wenn es nicht da ist. Ein drittes Argument setzt die
Position, an der die Suche beginnt.

```basic
print instr("abcabc", "bc"), instr("abcabc", "bc", 3), instr("abc", "z")
```
Gibt `2 5 0` aus.

### rinstr()

`p = rinstr(text$, find$)` gibt die Position des letzten Vorkommens zurück. Ein
drittes Argument setzt, wo die Suche beginnt.

```basic
print rinstr("foofoofoobar", "foo"), instr("foofoofoobar", "foo")
```
Gibt `7 1` aus.

### token()

`n = token(text$, array$())` zerlegt `text$` in Wörter und speichert sie in einem
Zeichenkettenfeld, das nach Bedarf angepasst wird (siehe
[Kapitel 5](05-Felder.md) zu Feldern). Ohne drittes Argument trennen Leerzeichen
und Tabulatoren die Wörter; ein drittes Argument ist eine Menge von
Trennzeichen. `token()` erzeugt nie leere Token und gibt deren Anzahl zurück.
Element 0 des Feldes bleibt unbenutzt.

```basic
dim w$(8)
n = token("one,two;three", w$(), ",;")
for i = 1 to n : print w$(i) : next i
```
### split()

`n = split(text$, array$())` ist wie `token()`, behält aber leere Token: Jedes
Trennzeichen erzeugt ein neues Token. Es gibt die Anzahl der Token zurück.

```basic
dim w$(8)
n = split("a,,b", w$(), ",")
print n, " tokens"
```
Gibt `3 tokens` aus.

## Schreibung und Ränder ändern

### upper$() und lower$()

`upper$(s$)` gibt die Zeichenkette in Großbuchstaben zurück, `lower$(s$)` in
Kleinbuchstaben. Nur ASCII-Buchstaben werden geändert. `ucase$()` und `lcase$()`
sind Synonyme für `upper$()` und `lower$()`.

```basic
print upper$("Renku"), lower$("BASIC")
print ucase$("Renku"), lcase$("BASIC")
```
### uupper$(), uucase$(), ulower$() und ulcase$()

Dies sind die Unicode-fähigen Versionen von `upper$()`, `lower$()` und ihren
Synonymen. Sie ändern auch die Schreibung von Unicode-Buchstaben außerhalb von
ASCII. `uucase$()` ist ein Synonym für `uupper$()`, und `ulcase$()` ist ein
Synonym für `ulower$()`.

```basic
print uupper$("café"), ulower$("CAFÉ")
print uucase$("café"), ulcase$("CAFÉ")
```
Gibt in beiden Zeilen `CAFÉ café` aus.

### ltrim$(), rtrim$() und trim$()

Diese entfernen Leerraum (Leerzeichen und Tabulatoren) vom linken Ende, vom
rechten Ende oder von beiden Enden einer Zeichenkette.

```basic
a$ = "  Hello  "
print "[" + trim$(a$) + "]", "[" + ltrim$(a$) + "]", "[" + rtrim$(a$) + "]"
```
### chomp$()

`chomp$(s$)` entfernt einen abschließenden Zeilenwechsel, wenn es einen gibt.
Das ist nützlich für die Ausgabe von `system$()`, die mit einem Zeilenwechsel
endet (siehe [Kapitel 8](08-Systeminteraktionen.md)).

```basic
print "Hello " + chomp$("world\n") + "!"
```
## Mit Mustern suchen

### glob()

`glob(text$, pattern$)` gibt 1 zurück, wenn der ganze `text$` zu `pattern$`
passt. In einem Muster passt `*` auf beliebig viele Zeichen (auch keines) und `?`
auf genau eines. Der Vergleich unterscheidet Groß- und Kleinschreibung.

```basic
print glob("abc", "a*"), glob("abc", "a?"), glob("abc", "A*")
```
Gibt `1 0 0` aus.

## Text ersetzen

### htm2utf$()

`s$ = htm2utf$(text$)` wandelt jedes numerische HTML-Zeichen-Token in `text$` in
das UTF-8-Zeichen um, für das es steht. Tokens können dezimal (`&#233;`) oder
hexadezimal (`&#xE9;`) sein. Anderer Text bleibt unverändert.

```basic
print htm2utf$("Caf&#233;")
```
Gibt `Café` aus.

### utf2htm$()

`s$ = utf2htm$(text$)` wandelt jedes Nicht-ASCII-Zeichen in `text$` in ein
dezimales HTML-Zeichen-Token um, unter Verwendung des Unicode-Codepunkts.
ASCII-Zeichen bleiben unverändert.

```basic
print utf2htm$("Café")
```
Gibt `Caf&#233;` aus.

### str_replace$()

`str_replace$(text$, find$, replace$)` gibt `text$` zurück, wobei jedes Vorkommen
von `find$` durch `replace$` ersetzt ist.

```basic
print str_replace$("one fish, two fish", "fish", "cat")
```
Gibt `one cat, two cat` aus. Die Funktion ändert ihre Argumente nicht; weisen Sie
das Ergebnis einer Variablen zu, wenn Sie es behalten wollen.

## Zeichenketten, die sich selbst ändern

`left$()`, `right$()` und `mid$()` sind die einzigen Funktionen, die links von
einer Zuweisung stehen dürfen. Sie ändern nie die Länge der Zeichenkette: Der
Ersatz wird über die vorhandenen Zeichen geschrieben, und ein Überschuss wird
verworfen (oder die Zeichenkette wird mit Leerzeichen aufgefüllt, wenn der
Ersatz kürzer ist; dann können Sie abschließende Leerzeichen sehen).

```basic
s$ = "12345678"
mid$(s$, 3, 4) = "abcd"
print s$
```
Gibt `12abcd78` aus.

Eine andere Möglichkeit wäre

```basic
s$ = "12345678"
print left$(s$, 2) + "abcd" + mid$(s$, 7)
```
Verwenden Sie die Form, die Ihnen angenehmer ist.

## Unicode-fähige Zeichenkettenfunktionen

Die klassischen Befehle für Zeichenketten sind wahrscheinlich schneller als die
neuen Unicode-Befehle, aber die Unicode-fähigen Befehle funktionieren genauso
gut auf Zeichenketten, die reines ASCII sind, und der Programmierer muss sich
keine Sorgen machen, wenn eine Unicode-Zeichenkette irgendwie in die Daten
geraten ist. Solange wir beide Gruppen pflegen, ist es wahrscheinlich, dass in
einer zukünftigen Version von RenkuBASIC die klassischen Befehle nur noch als
Synonyme für die Unicode-fähigen Befehle weiterleben.

---------------------------------------------------------------

[Zurück zum Inhalt](./index.html)
