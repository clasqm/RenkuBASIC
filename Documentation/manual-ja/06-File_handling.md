# 6\. ファイル処理

---------------------------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](./index.html)

---------------------------------------------------------------


RenkuBASIC は番号付きファイルを通じてテキストを読み書きします。`open` が番号を渡し、
`print #` と `input #` がそれを使い、`close` がそれを返します。

他の方言と比べると、RenkuBASIC のファイル処理機能は学びやすいです。信じてください、
BaCon はもっと難しいです。

同時に開けるファイルの理論上の最大数は 124 です。どうかそれはしないでください。

## open

最も単純な形はファイルを読み込み用に開きます。

```basic
open 1, "notes.txt"
line input #1 a$
print a$
close 1
```
ファイル番号にはシャープ記号を付けてもかまいません。モードは文字列として指定するか、
`for ... as` 句として指定できます。

```basic
open "log.txt" for writing as #2
print #2 "a line"
close #2
```

|モード                      |意味                                                                     |
|----------------------------|-------------------------------------------------------------------------|
|`"r"` または `for reading`|読み込み専用。ファイルは存在する必要があります（既定）                   |
|`"r+"`                      |読み書き。なければ作成されますが、`print #` は使えず、`poke` だけ使えます|
|`"w"` または `for writing`|書き込み専用。作成され、既存のファイルは空になります                     |
|`"a"` または `for appending`|追加。なければ作成されます                                               |
|`b` を付ける、例: `"rb"`    |テキストモードではなくバイナリーモード                                   |

`open` は関数としても使えます。その場合ファイル番号を返し、開けなかったら 0 を返すので、
条件の中でも使えます。何が悪かったかは `peek$("error")` でわかります。コードは
[第 8 章](08-System_interactions.html#open-and-seek-errors) にあります。

```basic
f = open("missing.txt", "r")
if (f = 0) print "could not open: ", peek$("error")
```
番号を省略すると、`open()` が 1 を選んで返します。

```basic
f = open("notes.txt")
print eof(f)
close f
```
ただし、open() に番号を選ばせる場合、調べるのは 1〜123 だけなので、自動選択は最大 123
チャンネルまでです。#124 は明示的に指定した場合にだけ到達できます。

**close**

`close n` は 1 つのファイルを閉じます。`close -2` はすべての開いているファイルを閉じ
ます。閉じると番号が再利用できるようになり、保留中の出力が書き出されます。

```basic
open "data.txt" for writing as 1
print #1 "one"
close -2
```
不要なチャンネルはできるだけ早く閉じることが、RenkuBASIC で学ぶべき最も重要な技術の
1 つです。

**書き込み: print**

`print #n` は `print` が画面に書くのとまったく同じ方法でファイルに書き込みます。カンマ
は項目をタブで区切り、末尾のセミコロンは改行を抑え、`using` が数値を書式設定します。
[第 7 章](07-Console_printing.html#print) を参照してください。

```basic
open "table.txt" for writing as 1
for i = 1 to 3
    print #1 i, i * i
next i
close 1
```
## freefile

`freefile` は使われていない最も低いファイル番号を返します。自分でファイル番号を使う
ときに使ってください。結果は数値なので、`handle = freefile` は括弧なしでも動きます。

```basic
handle = freefile : open "file.txt" for writing as #handle
print #handle "written through the first free channel"
close #handle
```
すべてのチャンネルが使われている場合、`freefile` は 0 を返します。

## kill、rm、del

`kill filename$` は 1 つのファイルを完全に削除します。`rm` と `del` は `kill` の同義語
です。名前は 1 つのファイルである必要があります。`*` や `?` を含む場合、`kill` は何も
削除せず 2 を返します。`kill` の戻り値は次のとおりです。

|コード|意味|
|---|---|
|0|ファイルが削除されました|
|1|ファイルが存在しません|
|2|名前に `*` や `?` が含まれる、または 1 つのファイル名ではありません|
|4|その他の失敗。ディレクトリーや権限がない場合など|

`kill "old.txt"` と `x = kill "old.txt"` はどちらも有効です。

```basic
x = kill "old.txt"
if (x = 1) print "no such file"
```

## trash

`trash filename$` は 1 つのファイルをシステムのごみ箱に移動します。`kill` と同様に、
1 つのファイル名だけを受け付けます。戻り値は `kill` と同じです。成功なら 0、ファイルが
存在しなければ 1、名前に `*` や `?` があれば 2、その他の失敗は 4 です。
`x = trash "old.txt"` は有効です。

```basic
x = trash "old.txt"
if (x <> 0) print "could not move the file to the trash: ", x
```

## 読み込み: input # と line input

`line input #n` は末尾の改行を除いて 1 行全体を読み込みます。スペースも含みます。
`input #n` は 1 項目ずつ読み込み、空白で止まるので、3 つの変数には 1 行から 3 つの単語が
入ります。

```basic
open "table.txt"
line input #1 a$
print a$
close 1
open "words.txt" for writing as 1
print #1 "alpha beta"
close 1
open 1, "words.txt"
input #1 first$, second$
print second$, first$
close 1
```
## eof()

`eof(n)` は読むものが何も残っていないとき 1、それ以外は 0 を返します。ファイル全体を
読むには `while (not eof(n))` でループします。

```basic
open 1, "notes.txt"
while (not eof(1))
    line input #1 a$
    print a$
wend
close 1
```
## seek と tell

`seek #n, position` は読み書き位置を移動します。省略可能な 3 番目の引数は位置をどこ
から数えるかを指定します。`"begin"`（既定）、`"end"`、`"here"` です。

`tell(#n)` は現在位置をバイト数で返します。

```basic
open 1, "notes.txt"
seek #1, 0, "end"
print "size: ", tell(#1)
close 1
```
位置に書き込むと、そこにあるバイトが上書きされます。挿入はされません。ファイルのサイズ
を知るには、上の末尾にシークして tell する組み合わせが伝統的な方法で、
`BFile_Size$()`（[第 8 章](08-System_interactions.html#bfile_size) を参照）が直接的な
方法です。

## 1 バイトの読み書き

`peek(n)` は開いているファイルの次のバイトを数値として返し、位置を進めます。ファイルの
末尾ではエラーになるので、`eof()` で調べてください。`poke #n, byte` は 1 バイト書き
込みます。これがバイナリーファイルの扱い方です。`b` モードで開いてください。

```basic
open 1, "notes.txt", "rb"
while (not eof(1))
    print peek(1), " "
wend
close 1
```
## ファイルとマニュアルの残りの部分

`peek` と `poke` は、ファイルのコピー、削除、リンク、サイズ測定のための `BFile_*`
関数や RenkuOS のファイル属性用の `attribute` コマンドとともに
[第 8 章](08-System_interactions.html#peek) で説明しています。[第 9 章](09-Alerts_and_filepanels.html#filepanel)
の `filepanel` はユーザーにファイル名を尋ねます。


---------------------------------------------------------------

[インデックスに戻る](./index.html)
