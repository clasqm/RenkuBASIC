# 7\. コンソールの出力と入力

---------------------------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](./index.html)

---------------------------------------------------------------


この章の内容はすべて、プログラムが起動されたターミナルウィンドウで起こります。章の
最後にある画面コマンドは、ncurses 対応のビルドが必要で、RenkuBASIC パッケージには
含まれています。

## print

`print` は引数を画面に書き込んでから新しい行を始めます。カンマで区切られた項目は
その間にタブを挟んで書かれます。項目は数値か文字列です。

```basic
name$ = "Renku"
print "Hello, ", name$, " version ", 1.8
```
末尾のセミコロンは改行を抑えるので、次の `print` は同じ行に続きます。

```basic
print "Hello ";
print "world!"
```
末尾のカンマは、代わりに出力をタブ位置に止めます。

```basic
print 1, 2,
print 3
```
引数なしの `print` は空行を書き込みます。同じ文は、`\#` ファイル番号が続くと
ファイルに書き込みます。[第 6 章](06-File_handling.html) が `print #` を扱っています。

## print using

`print value using format$` は、[第 3 章](03-Strings.html#str) で説明した書式で数値を
表示します。`using` は `str$()` で数値を書式設定するのとまったく同じです。

```basic
for i = 1 to 3
    print sqrt(i) using "##.###"
next i
```
2 番目の引数は小数点と桁区切りを置き換えます。`3,141.59` を `3.141,59` と書く言語向け
です。

```basic
print 3141.59 using("##,###.##", ".,")
```
## input

`input` はユーザーに値を尋ねます。最初の引数はプロンプト文字列にできます。値は後に続く
変数に保存されます。プロンプトがなければ `?` が表示されます。

```basic
input "Your name: ", name$
print "Hello, ", name$
```
`input` は入力されたものを空白で分割するので、2 つの変数を読むと 1 行から 2 つの単語を
取ります。

```basic
input "Two numbers: ", a, b
print a + b
```
ファイルからの読み込みも、`\#` の後にファイル番号を付けて同じように動きます。
[第 6 章](06-File_handling.html) が `input #` を扱っています。

## line input

`line input` はスペースも含めて 1 行全体を読み込み、末尾の改行を取り除きます。名前、
文章、ファイルの行にはこのコマンドが適しています。

```basic
line input "Say something: ", text$
print len(text$), " characters"
```
## 画面: clear screen

高度な画面コマンドは、まず画面をクリアする必要があります。`clear screen` はターミナル
を消去し、RenkuBASIC をフルスクリーンモードに切り替えます。このモードではカーソルを
どこにでも置けます。`cls` は `clear screen` の同義語です。bash スクリプトの
`tput init` に相当すると考えてください。どちらも `ncurses` を有効にするために使い
ます。

```basic
clear screen
print "The screen is now ours."
```
画面をクリアしたプログラムの後では、インタープリターは
`\---Program done, press RETURN---` と表示して待ち、出力を読めるようにします
（[第 4 章](04-Loops_and-conditions.html#ending-the-program) の `end` を参照）。

## print at

`print at(x, y)` は、左上の 0, 0 から数えた画面クリア後の位置に表示します。`at` の代わ
りに `@` と書けます。画面を超える位置は端に切り詰められます。`peek("screenwidth")` と
`peek("screenheight")` はターミナルのサイズを返します。

```basic
clear screen
w = peek("screenwidth") - 1
h = peek("screenheight") - 1
print at(w/2, h/2) "middle"
```
位置は色と組み合わせられます。順番は `color` が先、`at` が後です。

## print color

`print color(fore$)` または `print color(fore$, back$)` は、その表示の文字色を変更し
ます。名前は `black`、`white`、`red`、`blue`、`green`、`yellow`、`cyan`、`magenta` で、
3 文字に省略できます。`colour` も認められます。色には `clear screen` が必要です。

```basic
clear screen
print color("red") "red text"
print color("black", "yellow") "black on yellow"
```
## print reverse

`print reverse` はその表示の前景色と背景色を入れ替え、テキストを目立たせます。
`clear screen` が必要です。

```basic
clear screen
print "normal, "
print reverse "reversed"
```
## inkey$

`inkey$` はキーが押されるのを待ち、キーを文字列として返します。引数を付けると、その
秒数まで待ち、何も押されなければ `""` を返します。`inkey$` には `clear screen` が必要
です。

通常のキーはそのまま返し、ファンクションキーは `f1` から `f24` を返し、特殊キーは
`enter`、`backspace`、`del`、`esc`、`tab`、`up`、`down`、`left`、`right`、`home`、
`end`、`ins`、`scrnup`、`scrndown` を返します。グラフィカルウィンドウでのマウス入力
は[第 10 章](10-Windows.html#mouse) で説明しています。

```basic
clear screen
print "Press a key, or wait three seconds."
k$ = inkey$(3)
print "You pressed: ", k$
```
## getscreen$() と putscreen

`getscreen$(x1, y1, x2, y2)` は画面の矩形を文字列にコピーし、
`putscreen s$, x, y` はその文字列を位置に描き戻します。どちらも `clear screen` が
必要です。

```basic
clear screen
print "Hello"
s$ = getscreen$(0, 0, 5, 1)
putscreen s$, 10, 5
```
## peek とターミナル

`peek("screenwidth")` と `peek("screenheight")` はターミナルのサイズを文字数で返し
ます。対応する `peek$()` と他の `peek` の対象は
[第 8 章](08-System_interactions.html#peek) で説明しています。

---------------------------------------------------------------

[インデックスに戻る](./index.html)
