# メニュー関連のサブルーチン

**プログラム用の画面上のメニューを作るルーチンです。**

これらのサブルーチンはさまざまな外部ユーティリティーを必要とします。インストール手順は
各節にあります。

このライブラリーを使うには、コードの早い段階で次のコマンドを書きます:  
`import stdlib_menu`

---------------------------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](../index.html)

---------------------------------------------------------------

## LotusMenu$()

Lotus 1-2-3 形式のメニューを作ります。

若い読者のために説明すると、Lotus 1-2-3 は DOS 時代の表計算ソフトで、画面の下部に
1 行の水平メニューを使っていました。このサブルーチンはその機能を再現しますが、画面の
上部に置くこともできます。実際にはどこにでも置けます。

このサブルーチンは同梱の `stdlib_smenu` ユーティリティー（メニューを作るプログラム）を
必要とします。ソースコードとライセンス条件は
[こちら](https://github.com/p-gen/smenu)にあります。

**使用法**: `a$ = LotusMenu$(Itemlist$)`

- `Itemlist$`: スペースで区切られた、1 語のメニュー選択肢のリスト

メニューは左右の矢印キーで操作し、Enter で選択します。マウス対応は無効になっています
（シングルクリックは動きましたが、ダブルクリックは動きませんでした）。

別の方法として、/ を押してから項目名を入力し、正しい項目だけが強調表示されたら Enter
を押します。

選択肢が利用可能な水平スペースを超える場合、メニューはスクロールして対応します。

LotusMenu は常に反転表示で動くので、色を気にする必要はありません。

![](imgs/menu_lotusmenu2.png)

**例**:

```
#!  renkubasic
import stdlib_menu: import stdlib_cursor: clear screen
while(instr(a$,"Exit") = 0)
	CursorHome()
	a$ = LotusMenu$("This is just a demo. Select Exit")
wend
a$ = ""
while(instr(a$,"Exit") = 0)
	CursorBottom()
	a$ = LotusMenu$("This is the second demo. Select Exit")
wend: exit
```

![](imgs/menu_lotusmenu.png)

## Pmenu()

単純なドロップダウンメニューを作ります。

このサブルーチンは同梱の `stdlib_pmenu` ユーティリティー（単純なドロップダウンメニュー
を作る Python プログラム）を必要とします。ソースコードとライセンス条件は
[こちら](https://github.com/sgtpep/pmenu)にあります。このユーティリティーを使うと、
アプリケーションの依存関係に `python3` が追加されます。

`Pmenu` はメニューを表示するときに画面をクリアするので、画面を再作成する準備をして
ください。

作成されると、ユーザーは矢印キーでメニューを操作するか、1 つだけ残るまで選択肢を
入力できます。Enter で選択します。Esc で終了し、空文字列を返します。

**使用法**: `a$ = Pmenu$ (Title$, Item$)`

- `Title$:` メニューの上に印刷されるもの。複数の単語でもかまいません。
- `Item$:` スペースで区切られた、1 語のメニュー項目のリスト。

**例**:

```
#!  renkubasic
import stdlib_core: import stdlib_menu: clear screen
print reverse "Press ESC to access the menu": print
for f = 1 to 2: LoremIpsum(): next f
while (m$ <> "esc"): m$ = inkey$ : wend
a$ = Pmenu$( "The Menu!", "File Edit Search View Window Help")
a$ = chomp$(a$) //get rid of unwanted LF
clear screen: print: print: 
for f = 1 to 2: LoremIpsum(): next f   //recreate screen
Print reverse at (0,0) "   You selected " + a$ + "   "
inkey$: exit
```

![](imgs/menu_pmenu.png)

## PmenuDir()

ディレクトリーを選ぶ単純なドロップダウンメニューを作ります。

このサブルーチンは同梱の `stdlib_pmenu` ユーティリティー（単純なドロップダウンメニュー
を作る Python プログラム）を必要とします。ソースコードとライセンス条件は
[こちら](https://github.com/sgtpep/pmenu)にあります。このユーティリティーを使うと、
アプリケーションの依存関係に `python3` が追加されます。

`Pmenu` はメニューを表示するときに画面をクリアするので、画面を再作成する準備をして
ください。

作成されると、ユーザーは矢印キーでメニューを操作するか、1 つだけ残るまで選択肢を
入力できます。Enter で選択します。Esc で終了し、空文字列を返します。

**使用法**: `a$ = PmenuDir$ (Title$, InitialDir$)`

- `Title$:` メニューの上に印刷されるもの。複数の単語でもかまいません。
- `InitialDir$:` 省略可能な、始めるディレクトリー。

**返す値**: 選ばれたディレクトリーの文字列

残念ながら CHDIR コマンドがないため、これはパス名を作るためにしか使えません。

**例**

```
#!  renkubasic
import stdlib_core: import stdlib_menu: clear screen
print reverse "Press ESC to access the menu": print
while (m$ <> "esc"): m$ = inkey$ : wend
d$ = chomp$(system$("pwd"))
a$ = PmenuDir$( "Directories in " + d$)
clear screen
Print reverse " You selected " + d$ + "/" + a$ : 
print reverse "Press ESC to access the menu again": inkey$
d$ = "/boot/home/Desktop"
a$ = PmenuDir$( "Directories in " + d$, d$)
clear screen
Print reverse " You selected " + d$ + "/" + a$ 
inkey$: exit
```


---------------------------------------------------------------

[インデックスに戻る](../index.html)

