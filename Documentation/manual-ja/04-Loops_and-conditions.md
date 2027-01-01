# 4\. ループ、条件、サブルーチン

---------------------------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](./index.html)

---------------------------------------------------------------


この章では、次に何を実行するかを決める文を扱います。分岐、ループ、ジャンプ、サブルー
チンです。

## 条件

条件は普通の式です。`true` は 1、`false` は 0 で、どちらの単語も数値の代わりに使え
ます。

```basic
ok = true
if (not ok) print "never"
```
`and`、`or`、`not` は条件を組み合わせます。`not` の代わりに `!` とも書け、括弧で
グループ化を明確にできます。`and` と `or` はどちらも結果がわかった時点で評価をやめ
ます（[第 1 章](01-Introduction.html#expressions-and-conditions) を参照してください）。


|キーワード|意味|
|---|---|
|`true` |1   |
|`false`|0   |
|`not`, `!`|否定|

```basic
a = 5
if (a > 0 and a < 10) print "single digit"
if (not (a > 10)) print "smaller than eleven"
```
## if

2 つの形があります。短い形は `then` がなく、行末で終わるため、1 行だけを条件付きにでき
ます。

```basic
if (2 < 3) print "the short form"
```
長い形は `then` を使い、`endif`（または `fi`、`end if`）で閉じる必要があります。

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
`elsif` は `elseif` とも書け、各 `elsif` には省略可能な `then` を付けられます。
`else` の分岐は省略可能です。`else` の後ろに条件を付けることはできません。それには
`elsif` を使ってください。

### if ... then を 1 行で書く

`then` の後に同じ行の文を続けられます。その場合、構造を複数行にまたがせるなら
`endif` は引き続き必要です。2 つの形を分けておけばルールは単純です。`then` と改行が
あれば `endif` が必要で、`then` がなければその行だけです。

## switch

`switch` は 1 つの式を一連の値と比較します。各分岐は `case` で始まり、文全体は
`end switch` で終わります。一部の BASIC 方言と違い、分岐は自動的には終わりません。
`break` を使わないと、次の case も実行されます。

```basic
n = 3
switch n
    case 1 : print "one" : break
    case 2 : print "two" : break
    default : print "many"
end switch
```
複数の `case` ラベルが 1 つの分岐を共有できます。`default` 分岐は省略可能で、どの
`case` にも一致しなかったすべてを捕まえます。

```basic
switch n
    case 2 : case 3 : print "two or three" : break
    case 4 : print "four" : break
end switch
```
`case` は数値と数値、文字列と文字列を比較します。どちらかは `switch` の式が決め
ます。

## ループ

### for ... next

`for` は変数を範囲に沿って進めます。`step` は増分を設定し、負の値も使えます。既定値は
1 です。`next` は変数名を付けても付けなくてもかまいません。

```basic
for a = 1 to 5
    print a
next a
```
境界とステップは毎回の繰り返しで再評価されるため、ループ変数に依存できます。

```basic
for a = 10 to 1 step -3
    print a
next
```
### while ... wend

`while` は毎回の繰り返しの前に条件を調べるので、本体が 0 回実行されることもあります。
`wend` は `end while` とも書けます。

```basic
a = 1
while (a <= 3)
    print a
    a = a + 1
wend
```
### repeat ... until

`repeat` は毎回の繰り返しの後に条件を調べるので、本体は少なくとも 1 回実行され、条件が
真になるまで繰り返し**続けます**。

```basic
a = 1
repeat
    print a
    a = a + 1
until (a > 3)
```
### do ... loop

`do` と `loop` は無限ループを作ります。`break` か `goto` で抜けてください。

```basic
a = 1
do
    print a
    a = a + 1
    if (a > 3) break
loop
```
### break と continue

`break` は最も内側のループまたは `switch` から抜けます。`continue` は `for`、`while`、
`repeat`、`do` ループの次の繰り返しをすぐに始めます。ループの条件は `for` と `while`
では再び調べられますが、`repeat` と `do` では調べられません。

```basic
for a = 1 to 6
    if (mod(a, 2) = 0) continue
    print a
next a
```
奇数の `1 3 5` を表示します。

## ジャンプ

`goto` はラベルまたは行番号から続行します。`gosub` はどこから来たかも覚えておき、
`return` でそこへ戻ります。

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
ラベルはそれが現れるプログラムまたはライブラリーにローカルなので、2 つのライブラリーが
同じラベル名を使えます。`goto` はループから抜けられますが、サブルーチンから抜けるため
に使ってはいけません。

`on goto` と `on gosub` は番号で一覧から行き先を選びます。1 以下の番号は最初の行き先を
選び、末尾を超える番号は最後の行き先を選ぶので、最初と最後の項目が便利なフォール
バックになります。

```basic
choice = 2
on choice goto first, second, first
label first
print "first"
end
label second
print "second"
```
## サブルーチン

`sub` は名前、省略可能な引数リスト、本体、`end sub` を持つサブルーチンを定義します。
`$` で終わる名前は文字列を返し、それ以外の名前は数値を返します。

```basic
print twice(21)

sub twice(n)
    return n * 2
end sub
```
サブルーチンは定義が現れる前に呼べ、`return` をどこにでも使えます。値を付けない
`return` は 0 または空文字列を返します。不足した引数は 0 または `""` です。

```basic
print greet$("Renku")

sub greet$(name$)
    return "Hello, " + name$ + "!"
end sub
```
引数は常にローカルです。それ以外の変数は、別に宣言しない限りグローバルです。

- `local` は変数をこの呼び出しにローカルにし、毎回 0 または `""` から始めます。
- `static` は変数をサブルーチンにローカルにしますが、呼び出し間で値を保持します。
- 配列は `dim` なしで local または static として宣言できます。

```basic
count()
count()


sub count()
    static calls
    calls = calls + 1
    print calls
end sub
```
`numparams`（`numparam` とも書く）は実際に渡された引数の数を持ち、1 つのサブルーチンが
複数の呼び出し形に対応できます。

```basic
print part$("123456789", 4)
print part$("123456789", 3, 7)

sub part$(a$, startpos, endpos)
    if (numparams = 2) return mid$(a$, startpos)
    return mid$(a$, startpos, endpos - startpos + 1)
end sub
```
`from` と `to` は予約語なので（[第 16 章](16-Miscellaneous.html#reserved-words) を
参照）、上の引数は `startpos` と `endpos` という名前にしています。

`name(...)` は呼び出しと要素のどちらにも見えるため、サブルーチンと配列は同じ名前を
共有できません。

## ライブラリーと import

ライブラリーはサブルーチンと変数を定義する `.yab` ファイルです。`import` がそれを読み
込みます。ファイル名は `.yab` を付けずに指定します。

```basic
import mylib

print mylib.square(5)
```
`export` でマークされたサブルーチンはライブラリーの接頭辞なしでも使えますが、マーク
されていないものは接頭辞付きでしか使えません。

```basic
export sub square(n)
    return n * n
end sub
```
`import` はカレントディレクトリー、その下の `libs` と `subs`、次に RenkuBASIC の設定
ディレクトリー（`/boot/home/config/settings/renkubasic`）、または `\-librarypath` で
指定したディレクトリーを探します（[第 1 章](01-Introduction.html#command-line-options)
を参照してください）。

## プログラムの終了

`end` はプログラムを停止します。ウィンドウが開かれたか画面がクリアされた場合、
インタープリターは `\---Program done, press RETURN---` と表示して待ち、出力を読める
ようにします。`exit` はすぐに停止し、終了コードを付けることもできます（[第 8 章](08-System_interactions.html#exit)
を参照してください）。

## 割り込み

Ctrl-C は通常、エラーでプログラムを停止します。`on interrupt continue` はプログラムが
終了するまで Ctrl-C を無視し、`on interrupt break` で既定に戻します。ファイル更新の
周りでこれを使うのは賢明な予防策です。

```basic
on interrupt continue
print "critical work"
on interrupt break
```

---------------------------------------------------------------

[インデックスに戻る](./index.html)
