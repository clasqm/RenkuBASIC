# 3\. 文字列

---------------------------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](./index.html)

---------------------------------------------------------------


文字列はテキストの断片です。文字列変数は `$` で終わり、文字列リテラルはダブルクォートで
囲み、文字列を返す文字列関数は `$` で終わります。

文字列はバイトの並びで、利用可能なメモリーの範囲内で長さに制限はありません。独立した
文字型はありません。`len()` のようなキーワードはバイト数を数え、ここでの関数の大半は
バイトで動作するため、UTF-8 テキストは文字数ではなくバイト数で測られます。UTF-8
テキストの Unicode 文字数が必要なときは `ulen()` を使ってください。ここでテキストと
いうときは 7 ビット ASCII、つまり米国英語キーボードで見られる文字と数字を指します。
現時点では、RenkuBASIC は Unicode 文字との相性がよくありません。これは将来のバージョン
で修正する予定です。

## 文字列の連結

`\+` 演算子は文字列を連結します。

```basic
name$ = "Renku"
print "Hello, " + name$ + "!"
```
`\+` は数値と文字列を混ぜません。変換は `str$()` と `val()` で行います。

## 文字列の比較

文字列は 1 文字ずつ比較されます。`=`、`<>`、`<`、`>`、`<=`、`>=` はすべて使え、1 または
0 を返します。

```basic
if ("apple" < "banana") print "apple comes first"
```
大文字は小文字より前に並ぶため、比較は大文字と小文字を区別します。大文字小文字を
区別したくない場合は `lower$()` と `upper$()` が役立ちます。

## 長さと変換

### len()

`n = len(s$)` は `s$` のバイト数を返します。

```basic
print len("RenkuBASIC"), len("")
```
`10 0` を表示します。

### ulen()

`n = ulen(s$)` は `s$` の Unicode 文字数を返します。文字列は UTF-8 テキストとして
読まれるため、ASCII 以外の文字もそれぞれ 1 文字と数えます。

```basic
print len("café"), ulen("café")
```
`5 4` を表示します。

### str$()

`s$ = str$(n)` は数値を文字列に変換します。省略可能な 2 番目の引数は書式で、C の
`printf` 風のものか、`\#` を数字とする出力の図式のどちらかです。

```basic
print str$(42), str$(pi, "%2.3f"), str$(1000*pi, "##,###.##")
```
`42 3.142 3,141.59` を表示します。C 風の形式では、幅と精度を伴う `%f` と `%g` は
C と同じように動作します。図式形式では、`\#` は数字、小数点は文字の `.`、カンマは桁の
区切りです。3 番目の引数はカンマとピリオドを置き換えます。たとえば
`3.141,59` と書く言語向けには `str$(x, "##,###.##", ".,")` です。

数値が図式に収まらない場合（小数点の前に桁が多すぎる場合）、書式文字列自体が変更され
ずに返されるので、書式を確認してください。

### val()

`n = val(s$)` は `s$` の先頭にある数値を返します。先頭のスペースは許可されます。文字列が
数値で始まらない場合、`val()` は 0 を返します。

```basic
print val("12.5"), val(" 7 apples"), val("none")
```
`12.5 7 0` を表示します。

### asc()

`n = asc(s$)` は `s$` の最初の文字の文字コードを返します。

```basic
print asc("A"), asc("a")
```

### uasc() と utf8()

`n = uasc(s$)` は `s$` の最初の文字の Unicode コードポイントを返します。文字列は
UTF-8 テキストとして読み込まれます。`utf8()` は `uasc()` の同義語です。

```basic
print uasc("A"), uasc("葉")
```
`65 33865` を表示します。

### chr$()

`s$ = chr$(n)` はコード `n` の文字を返します。制御文字はリテラル内でエスケープ
シーケンスとして書くこともできます（[第 16 章](16-Miscellaneous.html#escape-sequences)
を参照してください）。

**文字コード表:**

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
文字 10 は LF（Line Feed）なので、`a` と `b` を別々の行に表示します。最初の 32 文字の
うち、RenkuBASIC プログラマーが関心を持つ可能性があるのは 10 と 27 だけです。

### uchr$()

`s$ = uchr$(n)` は 10 進数の Unicode コードポイント `n` を持つ UTF-8 文字を返します。
たとえば `uchr$(33865)` は `葉` を返します。コードポイント表については
[UTF-8 文字表](https://www.w3schools.com/charsets/ref_html_utf8.asp) を参照してくだ
さい。

```basic
print uchr$(33865)
```
`葉` を表示します。

## 文字列の分割

文字列の位置は 0 ではなく 1 から数えます。

### left$()

`s$ = left$(text$, n)` は `text$` の最初の `n` 文字を返します。代入先にもでき、その
場でそれらの文字を上書きします。

```basic
a$ = "Heiho World!"
left$(a$, 5) = "Hello"
print a$
```
`Hello World!` を表示します。代入しても文字列の長さは変わりません。

### right$()

`s$ = right$(text$, n)` は最後の `n` 文字を返し、`left$` と同様に代入先にもでき
ます。

```basic
print right$("RenkuBASIC", 5)
```
`BASIC` を表示します。

### mid$()

`s$ = mid$(text$, start, n)` は位置 `start` から始まる `n` 文字を返します。3 番目の
引数を省略すると、文字列の末尾まですべて返します。`mid$` も代入先にできます。

```basic
a$ = "Hello World!"
mid$(a$, 7, 5) = "there"
print a$
```
`Hello there!` を表示します。

### uleft$()、uright$()、umid$()

これらは `left$()`、`right$()`、`mid$()` の Unicode 対応版です。位置と長さをバイト
ではなく Unicode 文字数で数えます。3 番目の引数を省略すると、`umid$()` は `start` から
文字列の末尾まですべて返します。

```basic
print uleft$("café", 3), uright$("café", 2), umid$("café", 2, 2)
```
`caf fé af` を表示します。

### instr()

`p = instr(text$, find$)` は `text$` の中で `find$` が最初に現れる位置を返します。なけ
れば 0 です。3 番目の引数は検索を始める位置を指定します。

```basic
print instr("abcabc", "bc"), instr("abcabc", "bc", 3), instr("abc", "z")
```
`2 5 0` を表示します。

### rinstr()

`p = rinstr(text$, find$)` は最後に現れる位置を返します。3 番目の引数は検索を始める
位置を指定します。

```basic
print rinstr("foofoofoobar", "foo"), instr("foofoofoobar", "foo")
```
`7 1` を表示します。

### token()

`n = token(text$, array$())` は `text$` を単語に分割し、文字列配列に保存します。配列は
必要に応じてサイズが変更されます（配列については[第 5 章](05-Arrays.html) を参照して
ください）。3 番目の引数を省略すると、スペースとタブが単語を区切ります。3 番目の引数
は区切り文字の集合です。`token()` は空のトークンを作らず、その数を返します。配列の
要素 0 は使いません。

```basic
dim w$(8)
n = token("one,two;three", w$(), ",;")
for i = 1 to n : print w$(i) : next i
```
### split()

`n = split(text$, array$())` は `token()` に似ていますが、空のトークンも保持します。
各区切り文字が新しいトークンを作ります。トークンの数を返します。

```basic
dim w$(8)
n = split("a,,b", w$(), ",")
print n, " tokens"
```
`3 tokens` を表示します。

## 大文字小文字と端の処理

### upper$() と lower$()

`upper$(s$)` は文字列を大文字で返し、`lower$(s$)` は小文字で返します。

ASCII 文字が変換されます。`ucase$()` と `lcase$()` は `upper$()` と `lower$()` の
同義語です。

```basic
print upper$("Renku"), lower$("BASIC")
print ucase$("Renku"), lcase$("BASIC")
```

### uupper$()、uucase$()、ulower$()、ulcase$()

これらは `upper$()`、`lower$()` とその同義語の Unicode 対応版です。ASCII 以外の
Unicode 文字の大文字小文字も変更します。`uucase$()` は `uupper$()` の同義語で、
`ulcase$()` は `ulower$()` の同義語です。

```basic
print uupper$("café"), ulower$("CAFÉ")
print uucase$("café"), ulcase$("CAFÉ")
```
どちらの行も `CAFÉ café` を表示します。

### ltrim$()、rtrim$()、trim$()

これらは文字列の左端、右端、または両端から空白（スペースとタブ）を取り除きます。

```basic
a$ = "  Hello  "
print "[" + trim$(a$) + "]", "[" + ltrim$(a$) + "]", "[" + rtrim$(a$) + "]"
```
### chomp$()

`chomp$(s$)` は末尾の改行を 1 つ取り除きます（あれば）。これは `system$()` の出力に
役立ちます。`system$()` の出力は改行で終わります（[第 8 章](08-System_interactions.html)
を参照してください）。

```basic
print "Hello " + chomp$("world\n") + "!"
```
## パターンによる検索

### glob()

`glob(text$, pattern$)` は `text$` 全体が `pattern$` に一致すれば 1 を返します。パターン
では、`*` は任意の文字数（0 も含む）に一致し、`?` はちょうど 1 文字に一致します。
大文字と小文字は区別されます。

```basic
print glob("abc", "a*"), glob("abc", "a?"), glob("abc", "A*")
```
`1 0 0` を表示します。

## テキストの置換

### htm2utf$()

`s$ = htm2utf$(text$)` は `text$` 内の HTML 数値文字トークンをすべて、それが表す
UTF-8 文字に変換します。トークンは 10 進数（`&#233;`）または 16 進数（`&#xE9;`）です。
それ以外のテキストはそのままです。

```basic
print htm2utf$("Caf&#233;")
```
`Café` を表示します。

### utf2htm$()

`s$ = utf2htm$(text$)` は `text$` 内の ASCII 以外の文字をすべて、Unicode コードポイント
を使った 10 進数の HTML 文字トークンに変換します。ASCII 文字はそのままです。

```basic
print utf2htm$("Café")
```
`Caf&#233;` を表示します。

### str_replace$()

`str_replace$(text$, find$, replace$)` は `text$` 内の `find$` をすべて `replace$` に
置き換えた `text$` を返します。

```basic
print str_replace$("one fish, two fish", "fish", "cat")
```
`one cat, two cat` を表示します。関数は引数を変更しません。結果を残したい場合は変数に
代入してください。

## 自分自身を変更する文字列

`left$()`、`right$()`、`mid$()` は代入の左辺に現れられる唯一の関数です。文字列の長さは
決して変わりません。置換は既存の文字に上書きされ、余分は捨てられます（置換が短い場合
はスペースで埋められるので、末尾にスペースが見えることがあります）。

```basic
s$ = "12345678"
mid$(s$, 3, 4) = "abcd"
print s$
```
`12abcd78` を表示します。

別の方法は次のとおりです。

```basic
s$ = "12345678"
print left$(s$, 2) + "abcd" + mid$(s$, 7)
```
使いやすい方を使ってください。

## Unicode 対応の文字列関数

従来の文字列処理コマンドは新しい Unicode 対応コマンドより速い可能性がありますが、
Unicode 対応コマンドは純粋な ASCII の文字列でも同じように動作し、データに Unicode
文字列が入り込んでしまってもプログラマーは心配する必要がありません。今は両方の
セットを保守していますが、将来のバージョンの RenkuBASIC では従来のコマンドは Unicode
対応コマンドの同義語としてだけ残る可能性が高いと考えています。

---------------------------------------------------------------

[インデックスに戻る](./index.html)
