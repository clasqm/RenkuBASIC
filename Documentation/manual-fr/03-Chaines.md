# 3\. Chaînes de caractères

---------------------------------------------------------------

**Table des matières**

{{TOC}}

[Retour à l'index](./index.html)

---------------------------------------------------------------


Une chaîne est un morceau de texte. Les variables de chaîne finissent par `$`,
les littéraux de chaîne sont entre guillemets droits, et les fonctions de chaîne
finissent par `$` quand elles renvoient une chaîne.

Une chaîne est une suite d'octets, sans limite de longueur en dessous de la
mémoire disponible. Il n'y a pas de type caractère séparé : une fonction comme
`len()` compte des octets, et la plupart des fonctions de ce chapitre travaillent
sur des octets, donc un texte UTF-8 se mesure en octets et non en caractères.
Utilisez `ulen()` quand vous voulez le nombre de caractères Unicode d'un texte
UTF-8. Quand nous
disons texte, nous voulons dire ASCII sur 7 bits - les lettres et les chiffres
que vous voyez sur un clavier anglais. Pour l'instant, RenkuBASIC ne s'entend
pas bien avec les caractères Unicode. C'est une chose que nous comptons corriger
dans les versions futures.

## Joindre des chaînes

L'opérateur `\+` joint des chaînes :

```basic
name$ = "Renku"
print "Hello, " + name$ + "!"
```
`\+` ne mélange jamais un nombre et une chaîne : la conversion se fait avec
`str$()` et `val()`.

## Comparer des chaînes

Les chaînes se comparent lettre par lettre. `=`, `<>`, `<`, `>`, `<=` et `>=`
fonctionnent tous et renvoient 1 ou 0 :

```basic
if ("apple" < "banana") print "apple comes first"
```
La comparaison distingue les majuscules des minuscules, parce que les majuscules
viennent avant les minuscules ; `lower$()` et `upper$()` aident quand la casse ne
doit pas compter.

## Longueur et conversion

### len()

`n = len(s$)` renvoie le nombre d'octets de `s$`.

```basic
print len("RenkuBASIC"), len("")
```
Affiche `10 0`.

### ulen()

`n = ulen(s$)` renvoie le nombre de caractères Unicode de `s$`. La chaîne est
lue comme texte UTF-8, donc les caractères hors ASCII comptent chacun pour un
caractère.

```basic
print len("café"), ulen("café")
```
Affiche `5 4`.

### str$()

`s$ = str$(n)` convertit un nombre en chaîne. Un deuxième argument facultatif
est un format, soit dans le style de `printf` du C, soit comme image de la sortie
voulue avec `\#` pour les chiffres.

```basic
print str$(42), str$(pi, "%2.3f"), str$(1000*pi, "##,###.##")
```
Affiche `42 3.142 3,141.59`. Dans les formes de style C, `%f` et `%g` avec une
largeur et une précision se comportent comme en C. Dans les formes à image, `\#`
représente un chiffre, le point décimal est un `.` littéral, et les virgules
groupent les chiffres. Un troisième argument remplace la virgule et le point, par
exemple `str$(x, "##,###.##", ".,")` pour les langues qui écrivent `3.141,59`.

Si le nombre ne rentre pas dans l'image - trop de chiffres avant le point - la
chaîne de format elle-même est renvoyée sans changement, donc vérifiez vos
formats.

### val()

`n = val(s$)` renvoie le nombre au début de `s$`. Les espaces de tête sont
permis ; si la chaîne ne commence pas par un nombre, `val()` renvoie 0.

```basic
print val("12.5"), val(" 7 apples"), val("none")
```
Affiche `12.5 7 0`.

### asc()

`n = asc(s$)` renvoie le code du premier caractère de `s$`.

```basic
print asc("A"), asc("a")
```
### uasc() et utf8()

`n = uasc(s$)` renvoie le point de code Unicode du premier caractère de `s$`. La
chaîne est lue comme texte UTF-8. `utf8()` est un synonyme de `uasc()`.

```basic
print uasc("A"), uasc("葉")
```
Affiche `65 33865`.

### chr$()

`s$ = chr$(n)` renvoie le caractère de code `n`. Les caractères de contrôle
peuvent aussi s'écrire avec des séquences d'échappement dans un littéral (voir le
[chapitre 16](16-Divers.html#caracteres-speciaux)).

**Table des codes de caractères :**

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
Affiche `a` et `b` sur des lignes séparées parce que le caractère 10 est LF, qui
veut dire Line Feed (saut de ligne). Sur les 32 premiers caractères, 10 et 27
sont les seuls qui intéressent probablement les programmeurs RenkuBASIC.

### uchr$()

`s$ = uchr$(n)` renvoie le caractère UTF-8 dont le point de code Unicode est `n`,
en décimal. Par exemple, `uchr$(33865)` renvoie `葉`. Pour la table des points de
code, voir la
[table des caractères UTF-8](https://www.w3schools.com/charsets/ref_html_utf8.asp).

```basic
print uchr$(33865)
```
Affiche `葉`.

## Découper des chaînes

Les positions dans les chaînes comptent à partir de 1, pas de 0.

### left$()

`s$ = left$(text$, n)` renvoie les `n` premiers caractères de `text$`. On peut
aussi lui affecter une valeur, ce qui écrase ces caractères sur place :

```basic
a$ = "Heiho World!"
left$(a$, 5) = "Hello"
print a$
```
Affiche `Hello World!`. L'affectation ne change jamais la longueur de la chaîne.

### right$()

`s$ = right$(text$, n)` renvoie les `n` derniers caractères, et on peut lui
affecter une valeur comme à `left$`.

```basic
print right$("RenkuBASIC", 5)
```
Affiche `BASIC`.

### mid$()

`s$ = mid$(text$, start, n)` renvoie `n` caractères à partir de la position
`start`. Sans le troisième argument, elle renvoie tout jusqu'à la fin de la
chaîne. On peut aussi affecter à `mid$`.

```basic
a$ = "Hello World!"
mid$(a$, 7, 5) = "there"
print a$
```
Affiche `Hello there!`.

### uleft$(), uright$() et umid$()

Ce sont les versions compatibles Unicode de `left$()`, `right$()` et `mid$()`.
Elles comptent les positions et les longueurs en caractères Unicode, et non en
octets. Sans le troisième argument, `umid$()` renvoie tout de `start` jusqu'à la
fin de la chaîne.

```basic
print uleft$("café", 3), uright$("café", 2), umid$("café", 2, 2)
```
Affiche `caf fé af`.

### instr()

`p = instr(text$, find$)` renvoie la position de la première occurrence de
`find$` dans `text$`, ou 0 si elle n'y est pas. Un troisième argument fixe la
position où commence la recherche.

```basic
print instr("abcabc", "bc"), instr("abcabc", "bc", 3), instr("abc", "z")
```
Affiche `2 5 0`.

### rinstr()

`p = rinstr(text$, find$)` renvoie la position de la dernière occurrence. Un
troisième argument fixe le point de départ de la recherche.

```basic
print rinstr("foofoofoobar", "foo"), instr("foofoofoobar", "foo")
```
Affiche `7 1`.

### token()

`n = token(text$, array$())` découpe `text$` en mots et les met dans un tableau
de chaînes, redimensionné si besoin (voir le [chapitre 5](05-Tableaux.html) pour
les tableaux). Sans troisième argument, les espaces et les tabulations séparent
les mots ; un troisième argument est un ensemble de caractères séparateurs.
`token()` ne produit jamais de jetons vides et renvoie leur nombre. L'élément 0
du tableau n'est pas utilisé.

```basic
dim w$(8)
n = token("one,two;three", w$(), ",;")
for i = 1 to n : print w$(i) : next i
```
### split()

`n = split(text$, array$())` est comme `token()`, mais garde les jetons vides :
chaque séparateur produit un nouveau jeton. Elle renvoie le nombre de jetons.

```basic
dim w$(8)
n = split("a,,b", w$(), ",")
print n, " tokens"
```
Affiche `3 tokens`.

## Changer la casse et les bords

### upper$() et lower$()

`upper$(s$)` renvoie la chaîne en majuscules, `lower$(s$)` en minuscules. Seules
les lettres ASCII sont changées. `ucase$()` et `lcase$()` sont des synonymes de
`upper$()` et `lower$()`.

```basic
print upper$("Renku"), lower$("BASIC")
print ucase$("Renku"), lcase$("BASIC")
```
### uupper$(), uucase$(), ulower$() et ulcase$()

Ce sont les versions compatibles Unicode de `upper$()`, `lower$()` et de leurs
synonymes. Elles changent aussi la casse des lettres Unicode hors ASCII.
`uucase$()` est un synonyme de `uupper$()`, et `ulcase$()` est un synonyme de
`ulower$()`.

```basic
print uupper$("café"), ulower$("CAFÉ")
print uucase$("café"), ulcase$("CAFÉ")
```
Affiche `CAFÉ café` sur les deux lignes.

### ltrim$(), rtrim$() et trim$()

Celles-ci retirent les espaces blancs (espaces et tabulations) du début, de la
fin, ou des deux bouts d'une chaîne.

```basic
a$ = "  Hello  "
print "[" + trim$(a$) + "]", "[" + ltrim$(a$) + "]", "[" + rtrim$(a$) + "]"
```
### chomp$()

`chomp$(s$)` retire un saut de ligne final, s'il y en a un. C'est utile pour la
sortie de `system$()`, qui finit par un saut de ligne (voir le
[chapitre 8](08-Interactions_avec_le_systeme.html)).

```basic
print "Hello " + chomp$("world\n") + "!"
```
## Chercher avec des motifs

### glob()

`glob(text$, pattern$)` renvoie 1 si tout `text$` correspond à `pattern$`. Dans un
motif, `*` correspond à n'importe quel nombre de caractères (y compris aucun) et
`?` à exactement un. La correspondance distingue les majuscules des minuscules.

```basic
print glob("abc", "a*"), glob("abc", "a?"), glob("abc", "A*")
```
Affiche `1 0 0`.

## Remplacer du texte

### htm2utf$()

`s$ = htm2utf$(text$)` convertit chaque jeton de caractère HTML numérique de
`text$` en caractère UTF-8 qu'il représente. Les jetons peuvent être décimaux
(`&#233;`) ou hexadécimaux (`&#xE9;`). Le reste du texte ne change pas.

```basic
print htm2utf$("Caf&#233;")
```
Affiche `Café`.

### utf2htm$()

`s$ = utf2htm$(text$)` convertit chaque caractère non ASCII de `text$` en jeton
de caractère HTML décimal, en utilisant le point de code Unicode. Les caractères
ASCII restent tels quels.

```basic
print utf2htm$("Café")
```
Affiche `Caf&#233;`.

### str_replace$()

`str_replace$(text$, find$, replace$)` renvoie `text$` avec chaque occurrence de
`find$` remplacée par `replace$`.

```basic
print str_replace$("one fish, two fish", "fish", "cat")
```
Affiche `one cat, two cat`. La fonction ne change pas ses arguments ; affectez le
résultat à une variable si vous voulez le garder.

## Chaînes qui se changent elles-mêmes

`left$()`, `right$()` et `mid$()` sont les seules fonctions qui peuvent se
trouver à gauche d'une affectation. Elles ne changent jamais la longueur de la
chaîne : le remplacement s'écrit par-dessus les caractères existants, et l'excès
est écarté (ou la chaîne est complétée par des espaces si le remplacement est plus
court, et dans ce cas vous pouvez voir des espaces à la fin).

```basic
s$ = "12345678"
mid$(s$, 3, 4) = "abcd"
print s$
```
Affiche `12abcd78`.

Une autre façon de faire serait

```basic
s$ = "12345678"
print left$(s$, 2) + "abcd" + mid$(s$, 7)
```
Utilisez la forme que vous trouvez la plus commode.

## Fonctions de chaîne compatibles Unicode

Les commandes classiques de traitement des chaînes sont probablement plus
rapides que les nouvelles commandes Unicode, mais les commandes compatibles
Unicode fonctionnent aussi bien sur des chaînes purement ASCII, et le
programmeur n'a pas à s'inquiéter si une chaîne Unicode s'est glissée dans les
données. Tant que nous maintenons les deux ensembles, il est probable que dans
une future version de RenkuBASIC les commandes classiques ne survivent que comme
synonymes des commandes compatibles Unicode.

---------------------------------------------------------------

[Retour à l'index](./index.html)
