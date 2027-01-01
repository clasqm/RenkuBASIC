# 5\. 配列とデータ

---------------------------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](./index.html)

---------------------------------------------------------------


配列は 1 つの名前の下に多くの値を持ちます。数値配列は `a(...)`、文字列配列は
`a$(...)` と書きます。

## dim

`dim` は配列を作成するか、既存の配列を拡大します。引数は各次元の最大インデックスで、
インデックスは 0 から始まります。そのため `dim a(5)` では `a(0)` から `a(5)` までの
6 個の要素ができます。要素は最初 0 または `""` です。

```basic
dim a(5)
for i = 1 to 5
    a(i) = i * i
next i
print a(1), a(5)
```
1 行で複数の配列を作成でき、配列は最大 10 次元まで持てます。

```basic
dim a(10, 20), names$(5)
a(3, 4) = 12
names$(0) = "zero"
print a(3, 4), names$(0)
```
次元を多くしすぎることはお勧めしません。コンピューターは多くの次元を難なく扱えますが、
人間はそうではありません。

これは 1 次元配列を表します: `dim a(12)`

![1 次元の配列](../manual-images/5.0.png)

昔なじみの表計算ソフトは 2 次元配列を表します: `dim a(1000, 3000)`

![2 次元配列](../manual-images/5.1.png)

3 次元までなら扱えます: `dim a(6,10,5)`

![3 次元の表計算ソフト](../manual-images/5.2.png)

しかしそれ以上になると、どんな形になるでしょうか。頭に思い描けなければ、プログラ
ミングできません。そしてデバッグもできません。RenkuBASIC が 10 次元配列を扱えても、
あなたには扱えないと信じてください。

`dim` は拡大だけできます。より大きなサイズでもう一度呼ぶと古い値を保持して新しい要素を
0 または `""` で埋め、より小さなサイズで呼んでも何もしません。既存の配列の次元数は
変更できません。`redim` は `dim` の完全な同義語です。

```basic
dim a(5)
a(3) = 99
dim a(8)
print a(3), a(8)
```
`99 0` を表示します。

サブルーチンの中では、`local a(5)` または `static a(5)` が `dim` なしでローカル配列を
作ります（[第 4 章](04-Loops_and-conditions.html#subroutines) を参照してください）。

## 配列参照

空の括弧を付けた `a()` は配列全体を指します。配列参照をサブルーチンに渡すと、サブルー
チンはコピーではなく呼び出し元の配列で動作するため、要素を変更できます。これはサブルー
チンが複数の値を返せる唯一の方法でもあります。

```basic
dim n(5)
fill(n())
print n(1), n(5)

sub fill(arr())
    local i
    for i = 1 to 5 : arr(i) = i : next i
end sub
```
## arraydim()

`n = arraydim(a())` は配列の次元数を返します。ベクトルなら 1、行列なら 2 という具合
です。

```basic
dim a(10, 10), b(10)
print arraydim(a()), arraydim(b())
```
`2 1` を表示します。

## arraysize()

`n = arraysize(a(), d)` は配列の次元 `d` の最大インデックスを返します。
`dim a(10, 20)` では `arraysize(a(), 1)` は 10、`arraysize(a(), 2)` は 20 で、`dim`
に与えた数値と一致します。

```basic
dim a(10, 20)
for i = 1 to arraysize(a(), 1)
    for j = 1 to arraysize(a(), 2)
        a(i, j) = i * j
    next j
next i
print a(10, 20)
```
## arrayerase()

`arrayerase(a())` は配列全体を削除し、メモリーを解放します。標準出力に
`array 'a()' is Deleted` と報告します。

```basic
dim a(5)
a(1) = 1
arrayerase(a())
print "array removed"
```
この方法で消せるのは配列全体だけです。個々の要素は削除できません。要素を空にするには
0 または `""` を代入してください。

## 保存データ: data と read

`data` はリテラル値をプログラムに保存します。`read` は現れる順に、1 変数ずつそれらを
取り出します。1 つの `data` 文に数値と文字列を混ぜられ、プログラムには好きなだけ
`data` 文を含められます。

```basic
read name$, age
print name$, " is ", age

data "Ada", 36
```
`read` は配列の要素にも読み込めます。これは表を配列に読み込む古典的な方法です。

```basic
dim prime(5)
for i = 1 to 5 : read prime(i) : next i
print prime(5)

data 2, 3, 5, 7, 11
```
`read` と `data` は型が一致している必要があります。数値を文字列変数に読んだりその逆は
エラーです。データが尽きると、`read` は警告またはエラーを出し、変数は 0 または `""`
のままになります。

これがどう役立つのでしょうか。[Netpbm](https://en.wikipedia.org/wiki/Netpbm) 形式を
考えてみてください。RenkuOS には .pbm と .ppm ファイルを書き出すトランスレーターが
あります。これらはすべて ASCII で符号化されたグラフィックファイルです。data 文として
保存し、必要に応じて読み込んで復元し、グラフィックとして使えます。こうすれば、壊れた
り失われたりする小さなグラフィックファイルをたくさん配布するのではなく、1 つのファイル
を配布できます。実際の例を見たい場合は、Examples にある Trope テキストエディターを参照
してください。

## restore

`restore` はデータポインターを先頭に戻すので、次の `read` は再び最初の `data` 文から始ま
ります。ラベルを付けると、そのラベルの後の最初の `data` 文から読み込みが始まり、1 つの
プログラムに独立したデータセットを複数置けます。

```basic
for pass = 1 to 2
    restore
    read a, b
    print a, b
next pass

data 1, 2
```
ラベルを使う場合:

```basic
restore german
read one, one$
print one, one$
end

label german
data 1, "eins"
```
配列の要素 0 は普通の要素です。文字列関数 `token()` と `split()`（[第 3 章](03-Strings.html#token)
の `token()` を参照）は渡された配列のサイズを変更し、要素 0 を使いません。そのため結果
を回すループは 1 から始めます。

できないこと（何度も試しました）は、`label1`、`label2`、`label3` などを定義してから、
どれを使うかを計算することです。`restore "label" + chr$(choice)` のようなものは単に
動作しません。

できる最良の方法は次のようなものです。

```basic
if choice = 1 then
    restore label1
elsif choice=2 then
    restore label2
else
    restore label3
end if
```
はい、不格好です。しかしそれは選んだ言語の制限にすぎません。

---------------------------------------------------------------

[インデックスに戻る](./index.html)
