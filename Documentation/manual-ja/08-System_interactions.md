# 8\. システムとのやり取り

---------------------------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](./index.html)

---------------------------------------------------------------


## 他のプログラムの実行

### system()

`system(command$)` はコマンドをシェルに渡し、その終了コードを返します。コマンドの出力
は表示されません。出力が必要なら `system$()` を使ってください。`sys()` は `system()`
の同義語です。

```basic
if (system("mkdir " + dir$) <> 0) error "could not create the directory"
```
### system$()

`system$()` はコマンドを実行し、末尾の改行も含めた出力全体を 1 つの文字列として返し
ます。`shell()`、`sys$()`、`shell$()` は `system$()` の同義語です。`chomp$()` は改行
を取り除きます（[第 3 章](03-Strings.html#chomp) の `chomp$()` を参照）。

```basic
print "Today is ", chomp$(system$("date"))
```
一部の Posix コマンドには、改行を抑える独自のスイッチがあります。

**launch**

`launch file$` は、RenkuOS がその種類に関連付けるアプリケーションでファイルを開き
ます。URL やメールアドレスも同様に動きます。

```basic
launch "https://wayofrenkuos.miraheze.org"
```
## 日付と時刻

### date$

`date$`（括弧なし）は、ハイフンで区切られた 6 つのフィールドからなる固定幅の文字列を
返します。曜日番号（0 = 日曜日）、月番号、日、4 桁の年、曜日の省略名、月の省略名です。

```basic
dim f$(6)
n = split(date$, f$(), "-")
print f$(4), "-", f$(2), "-", f$(3)
```
### time$

`time$`（または `time$()`）はハイフンで区切られた 4 つのフィールドを返します。時、
分、秒、プログラム開始からの秒数です。最初の 3 つは 2 桁のゼロ詰めです。

```basic
print "The time is ", left$(time$, 8)
```
### sleep、pause、wait

`sleep n`、`pause n`、`wait n` は同じコマンドの 3 つの名前です。`n` 秒待ち、`n` は
小数でもかまいません。sleep は中断できませんが、`inkey$(n)` は最大 `n` 秒キーを待ち
ます（[第 7 章](07-Console_printing.html#inkey) の `inkey$` を参照）。

```basic
print "Please wait ..."
sleep 1.5
print "done"
```
## 終了と失敗

### exit

`exit` はプログラムをすぐに停止します。`exit n` は終了コード `n` もシェルに返し
ます。

```basic
print "leaving now"
exit 1
```
### error

`error message$` は現在の行番号を含む RenkuBASIC エラーを表示し、プログラムを停止し
ます。入力やあり得ない状態を拒否するために使ってください。

```basic
a = 12
if (a > 10) error "value out of range: " + str$(a)
```
### iscomputeron

`iscomputeron` はコンピューターがオンの間 1 です。奇妙に見えるべき無限ループのために
存在しますが、実際には `while (1)` を使ってください。

```basic
while (iscomputeron)
    sleep 1
wend
```
## peek、peek$、poke

### peek

`peek` はインタープリターとシステムから数値を読み込みます。引数が何を読むかを選び
ます。


|引数                           |返す値                                                  |
|---|---|
|`peek(n)`                      |開いているファイル `n` の次のバイト                     |
|`"screenwidth"`, `"screenheight"`|`clear screen` 後のターミナルの文字数によるサイズ      |
|`"desktopwidth"`, `"desktopheight"`|デスクトップのピクセルによるサイズ                   |
|`"menuheight"`                 |メニューバーのピクセル高さ                              |
|`"scrollbarwidth"`             |垂直スクロールバーのピクセル幅                          |
|`"tabheight"`                  |タブビューのタブのピクセル高さ                          |
|`"argument"`                   |プログラムに残っている引数の数                          |
|`"isbound"`                    |RenkuBASIC では常に 0（bound プログラムはない）         |
|`"version"`                    |メジャーバージョン番号                                  |
|`"loudness"`                   |現在のシステム音量                                      |
|`"error"`                      |最後の `open`/`seek` エラーの番号（下を参照）           |

```basic
print "Desktop: ", peek("desktopwidth"), "x", peek("desktopheight")
```
### peek$()

`peek$` は文字列を読み込みます。


|引数                 |返す値                                  |
|---|---|
|`peek$("os")`        |オペレーティングシステムの名前、`RenkuOS`|
|`peek$("version")`   |完全なバージョン文字列                  |
|`peek$("infolevel")` |`debug`、`note`、`warning`、`error`、`fatal`|
|`peek$("error")`     |最後の `open`/`seek` エラーの説明       |
|`peek$("library")`   |この文があるライブラリー                |
|`peek$("env", name$)`|環境変数の値                            |
|`peek$("argument")`  |プログラムに渡された次の引数            |
|`peek$("refsreceived")`|データファイルを開いたときのファイル  |
|`peek$("loudness")`  |文字列としての音量                      |

```basic
while (peek("argument"))
    print peek("argument"), ": ", peek$("argument")
wend
```
引数はプログラムファイルの後に与えたものです。`renkubasic app.yab one two` では、
`peek$("argument")` は `one`、次に `two` を返し、`peek("argument")` は 2 から数えて
減ります。コマンドラインオプションに使ってください。

```basic
print "Hello, ", peek$("argument")
```
### poke

`poke` は `peek` が読めるものを変更します。

- `poke "infolevel", "debug"` はインタープリターがどれだけ報告するかを変更します。
- `poke #n, byte` は開いているファイル `n` に 1 バイト書き込みます。

```basic
poke "infolevel", "note"
print "notes are now shown"
poke "infolevel", "warning"
```
### ファイルと peek/poke

`peek(n)` はファイル `n` の次のバイトを返し、位置を進めます。残りがないときは
`eof(n)` が教えます。`poke #n, value` は 1 バイト書き込みます。これがファイルを
バイト単位でコピーする方法で、`b` モードで開いたバイナリーファイルの扱い方です
（[第 6 章](06-File_handling.html) を参照）。

```basic
open "a.txt" for reading as 1
open "b.txt" for writing as 2
while (not eof(1))
    poke #2, peek(1)
wend
close -2
```
### open と seek のエラー

`open` や `seek` を条件として使う場合、失敗してもプログラムは停止せず、
`peek("error")`（数値）または `peek$("error")`（メッセージ）が説明します。


|コード|意味                              |
|---|---|
|2     |そのファイル番号はすでに使われています|
|3     |有効なファイルモードではありません|
|4     |ファイルを開けませんでした        |
|5     |開いているファイルが多すぎます    |
|9     |無効なストリーム番号              |
|10    |seek がファイルを配置できませんでした|
|11    |開いていないファイルへの seek     |
|12    |seek モードが `begin`、`end`、`here` ではありません|

```basic
if (open(1, "missing.txt") = 0) print peek$("error")
```
## クリップボード

### clipboard copy と clipboard paste$

`clipboard copy text$` は文字列をシステムクリップボードに置き、そこにあったものを置き
換えます。`clipboard paste$` はクリップボードの内容を文字列として返します。

```basic
clipboard copy "written by RenkuBASIC"
print clipboard paste$
```
## ファイルとディレクトリー

これらの関数は番号付きストリームではなく名前でファイルを扱い、
[第 6 章](06-File_handling.html) のコマンドを補完します。すべて文字列を返します。

### ディレクトリー定数と currentdir$

RenkuBASIC は起動時にこれらの読み取り専用文字列定数を設定します。プログラムは変更でき
ません。どのパスも末尾のスラッシュも末尾の改行もありません。

|定数|値|
|---|---|
|`programdir$`|現在のプログラムを含むディレクトリー。例: `/boot/home/Desktop`。直接モードでは空|
|`startdir$`|プログラムを起動したディレクトリー。直接モードでは空|
|`bindir$`|`renkubasic` 実行ファイルを含むディレクトリー|
|`syslibdir$`|`librenkubasic.so` ライブラリーを含むディレクトリー|
|`userlibdir$`|標準ライブラリーなど RenkuBASIC のライブラリーを含むディレクトリー|
|`desktopdir$`|デスクトップディレクトリー（`B_DESKTOP_DIRECTORY`）|
|`trashdir$`|システムのごみ箱ディレクトリー（`B_TRASH_DIRECTORY`）|
|`tempdir$`|システムの一時ディレクトリー（`B_SYSTEM_TEMP_DIRECTORY`）|

直接モードとは、プログラムファイルなしで RenkuBASIC を実行することです。
`currentdir$` は定数ではなく文字列変数です。`chomp$(system$("pwd"))` のように現在の
ディレクトリーを持ち、使うたびに読み直されます。プログラムが代入しても、次に使うときは
現在のディレクトリーを返します。これらの名前はすべて大文字と小文字を区別しません。

```basic
print "program: ", programdir$
print "started in: ", startdir$
print "now in: ", currentdir$
print "temp: ", tempdir$
```


|関数                              |返す値                                                       |
|---|---|
|`BFILE_SIZE$(file$)`              |ファイルのサイズ。例: `12.5 KB`                              |
|`BDIR_SIZE$(path$)`               |ディレクトリーの合計サイズ                                   |
|`BFILE_COPY$(source$, destination$)`|成功なら `3:File copied`、それ以外はエラーコードとメッセージ|
|`BFILE_LINK$(target$, link$)`     |`3:Symlink created: ...`、それ以外はエラーコードとメッセージ|
|`BFILE_DIR_EXISTS$(path$)`        |ファイルまたはディレクトリーが存在すれば `1`、なければ `0`    |
|`BFILE_DELETE$(path$)`            |ファイルまたは空のディレクトリーを削除できれば `1`、なければ `0`|

### BFILE\_SIZE$()

```basic
print "size: ", BFILE_SIZE$("/boot/system/bin/renkubasic")
```
### BDIR\_SIZE$()

```basic
print "home directory: ", BDIR_SIZE$("/boot/home")
```
### BFILE\_COPY$()

```basic
print BFILE_COPY$("a.txt", "b.txt")
```
### BFILE\_LINK$()

```basic
print BFILE_LINK$("/boot/home/a.txt", "/boot/home/b.txt")
```
### BFILE\_DIR\_EXISTS$()

```basic
if (BFILE_DIR_EXISTS$("/boot/home") = "1") print "home exists"
```
### BFILE\_DELETE$()

```basic
print BFILE_DELETE$("/boot/home/old.txt")
```
## ファイル属性

RenkuOS はファイルの内容の隣に属性を保存します。`attribute` コマンドがそれらを読み書き
します。属性名には `Media:Width` のような名前空間を含められます。

### attribute set

`attribute set type$, name$, value$, file$` は属性を設定し、あれば置き換えます。型は
`String`、`Int`、`i8`、`u8`、`i16`、`u16`、`i32`、`u32`、`i64`、`u64`、`Double`、
`Float`、`Mime`、`Bool`、`Time` のいずれかです。

```basic
attribute set "String", "MyApp:Comment", "written by RenkuBASIC", "notes.txt"
```
### attribute get$

`value$ = attribute get$ name$, file$` は属性を文字列として返します。空の名前はすべての
属性とその型の一覧を返します。空の名前と空のファイル名はプログラムのディレクトリーを
返します。

```basic
print attribute get$ "", "notes.txt"
```
### attribute get

`value = attribute get name$, file$` は属性の数値を返します。`Bool` 属性では 1 または
0 です。

```basic
if (attribute get "BEOS:PREF_APP", "notes.txt") print "has a preferred app"
```
### attribute clear

`attribute clear name$, file$` は属性を削除します。

```basic
attribute clear "MyApp:Comment", "notes.txt"
```
## スレッド

### thread get

`id = thread get option$, program$` は実行中のプログラムを見つけます。`"teamid"` では
プログラムは完全なコマンドライン、`"threadid"` ではプログラム名です。一致するものが
なければ -1 を返します。

```basic
print thread get "teamid", "/boot/system/bin/renkubasic"
```
### thread remove

`thread remove option$, id` は team またはスレッドを終了し、成功すれば 1 を返します。
これはシステムをクラッシュさせる可能性があります。何をしているかわかっているときだけ
使ってください。

```basic
id = thread get "teamid", "/boot/home/kamikaze.yab"
print thread remove "teamid", id
```
## ローカライズ

これらのコマンドは、カタログファイルを使ってプログラムの文字列をユーザーの言語に翻訳し
ます。

### localize

`localize` はウィンドウ、ウィジェット、メニューの文字列の自動翻訳を有効にします。
`localize catalog$` は使うカタログに名前を付けます。例: `x-vnd.myprogram`。

```basic
localize "x-vnd.myprogram"
window open 100,100 to 300,200, "Win", "Win"
window close "Win"
```
カタログは `/boot/system/data/locale/catalogs`（インストール済み）または
`/boot/home/config/non-packaged/data/locale/catalogs`（開発中）に、カタログ名のディレ
クトリーを作って置きます。言語ごとに `en.catalog`、`de.catalog` のようなファイルを
1 つ置きます。カタログの各行は元の文字列とその翻訳で、どちらも引用符で囲みます。

```
# English        German
"File"           "Datei"
"Quit"           "Beenden"
```
### localize stop

`localize stop` は自動翻訳を再び無効にします。ローカライズを再び有効にするまでウィ
ジェットが正しく動かないことがあるので、正当な理由があるときだけ使ってください。

```basic
localize stop
print "untranslated from here on"
```
### translate$()

`translate$(text$)` は有効なカタログを使って 1 つの文字列を翻訳します。メニューの
メッセージなど、すでに翻訳されて返ってくるメッセージに使ってください。

```basic
print translate$("File")
```
### language$

`language$` は現在のシステム言語を 2 文字のコードで返します。例: `en`、`de`、`fr`。
翻訳されたメッセージやファイルを選ぶのに使ってください。

```basic
a$ = language$
if (a$ = "de") print "Hallo"
```
### LANGUAGE_AVAILABLE$()

`LANGUAGE_AVAILABLE$(option$)` はインストールされている言語を一覧にします。`"code"`
は `en-EN` のようなコードを、`"realname"` は `English (Europe)` のような名前を返し、
`"CD_with_index"` や `"RN_with_index"` は各項目に番号を付けます。

```basic
print LANGUAGE_AVAILABLE$("code")
```
### TIMEZONES_AVAILABLE$ と DEFAULTTIMEZONE

`TIMEZONES_AVAILABLE$` はシステムが知っているタイムゾーンを一覧にします。
`DEFAULTTIMEZONE` は現在のタイムゾーンを数値として返します。

```basic
print DEFAULTTIMEZONE
```
## 組み込みドキュメント

### doc

`doc` は無視される代わりに集められるコメントを始めます。テキストは `docu$()` 配列に
入り、`renkubasic -doc program.yab` がそれを表示します。`docu` と `documentation`
も認められます。

```basic
doc  This program adds two numbers.
doc  It is an example of embedded documentation.
input "First: ", a
input "Second: ", b
print a + b
```
### docu$()

`docu$()` は集められたドキュメントを持ち、1 項目に 1 行で、インデックス 1 から始まり
ます。`arraysize(docu$(), 1)` が行数を返します。

```basic
for i = 1 to arraysize(docu$(), 1)
    print docu$(i)
next i

docu  A line of documentation.
```

---------------------------------------------------------------

[インデックスに戻る](./index.html)

