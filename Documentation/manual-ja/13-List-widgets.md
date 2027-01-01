# 13\. リストウィジェット

---------------------------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](./index.html)

---------------------------------------------------------------

多くの項目を表示するウィジェットが 4 つあります。listbox（単純なテキスト）、dropbox
（選択フィールド）、columnbox（アイコンを付けられる表）、treebox（入れ子の項目）です。

## リストボックス

### listbox

`listbox x1, y1 to x2, y2, id$, scrollbarType, view$` はリストを作ります。スクロール
バーの種類は 0 なし、1 垂直、2 水平、3 両方です。位置は 1 から数えます。

リストは項目が選択されると `id$:_Select:n` を、ダブルクリックまたは Return で確定
されると `id$:_Invoke:n` を送ります。

```basic
window open 100, 100 to 400, 300, "Main", "Main"
listbox 10, 10 to 290, 200, "List", 1, "Main"
listbox add "List", "Apple"
listbox add "List", "Banana"
if (instr(message$, "_Select")) print listbox get$ "List", listbox get "List"
```
![listbox](../manual-images/13.0.png)

**listbox add**

`listbox add id$, item$` は項目を追加します。`listbox add id$, position, item$` は
位置に挿入します。

```basic
listbox add "List", "Cherry"
listbox add "List", 1, "Apricot"
```
### listbox get と listbox get$

`listbox get id$` は選択された項目の番号、または 0 を返します。
`listbox get$ id$, position` は項目のテキストを返します。

```basic
listbox select "List", 2
print listbox get$ "List", 2
```
### listbox count、remove、clear、sort

`listbox count id$` は項目数を返します。`listbox remove id$, position` は 1 つを
削除し、`listbox clear id$` はすべてを削除し、`listbox sort id$` はアルファベット順に
並べます（そのため `"10"` は `"2"` の前に来ます）。並べ替えは選択を解除します。

```basic
listbox sort "List"
print listbox count "List"
```
### listbox select

`listbox select id$, position` は項目を選択します。0 は選択を解除します。これは選択
メッセージも送ります。

```basic
listbox select "List", 1
```
## ドロップボックス

### dropbox

`dropbox x1, y1 to x2, y2, id$, label$, view$` はメニューフィールドを作ります。ラベル
と、選択肢のリストを開くボタンです。項目を選ぶと、その項目のテキストがメッセージとし
て送られます。

```basic
window open 100, 100 to 400, 200, "Main", "Main"
dropbox 10, 10 to 190, 30, "Category", "Category:", "Main"
dropbox add "Category", "Audio"
dropbox add "Category", "Video"
if (instr(message$, "Category")) print dropbox get$ "Category", dropbox get "Category"
```
![dropbox](../manual-images/13.1.png)

**dropbox add、remove、clear、count**

`dropbox add id$, item$` は項目を追加します。`item$` が `"--"` なら区切り線を追加
します。`dropbox remove id$, position` は項目を削除し、`dropbox clear id$` はすべてを
削除し、`dropbox count id$` はその数を返します。位置は **0** から数えます。

```basic
dropbox add "Category", "--"
dropbox add "Category", "Graphics"
print dropbox count "Category"
```
### dropbox get と get$

`dropbox get id$` は選択された項目の位置を返し、`dropbox get$ id$, position` はその
テキストを返します。選択された項目はメッセージでは番号ではなくテキストで報告され
ます。

```basic
print dropbox get$ "Category", 0
```
### dropbox select

`dropbox select id$, position` は項目を選択します。位置は 0 から数えます。

```basic
dropbox select "Category", 1
```
選択された項目を削除すると隣の項目が選択され、その変更についてメッセージは送られない
ことに注意してください。

## カラムボックス

columnbox は表です。行と番号付きの列があり、セルにはテキスト、画像、アイコンを置け
ます。行と列はプログラムから並べ替えられません。`"no-sorting"` を指定していなければ、
ユーザーは列見出しをクリックして並べ替えられます。

### columnbox

`columnbox x1, y1 to x2, y2, id$, hasHScrollbar, options$, view$` は表を作り
ます。columnbox には常に垂直スクロールバーがあります。オプションはカンマで組み合わせ
られ、`"movable"`、`"resizable"`、`"popup"`、`"removable"`、`"no-sorting"`、
`"no-border"` です。列を削除できるようにするなら、元に戻せるよう `"popup"` も許可して
ください。

メッセージは `id$:_Select:row` と `id$:_Invoke:row` です。

```basic
window open 100, 100 to 400, 400, "Main", "Main"
columnbox 10, 10 to 290, 290, "Table", true, "movable, resizable", "Main"
columnbox column "Table", "Name", 1, 140, 60, 120, "align-left"
columnbox column "Table", "Age", 2, 100, 40, 80, "align-right"
columnbox add "Table", 1, 1, 16, "Ada"
columnbox add "Table", 2, 1, 16, "36"
```
![columnbox](../manual-images/13.2.png)

**columnbox column**

`columnbox column id$, name$, number, maxWidth, minWidth, width, alignment$` は列を
追加します。配置は `"align-left"`、`"align-center"`、`"align-right"` です。項目を追加
する前に列が存在する必要があります。

```basic
columnbox column "Table", "City", 3, 160, 60, 140, "align-left"
```
### columnbox add

`columnbox add id$, column, row, height, item$` は項目をセルに置き、必要なら行を作り
ます。`height` は行の高さ（ピクセル）で、テキストなら 14 か 16、小さなアイコンなら
18 です。既存の項目は上書きされます。

項目はアイコンにもなれます。

- `"__Icon__=file$"` は画像ファイルを表示します。
- `"__Path__=file$"` はファイルの大きな Tracker アイコンを表示します。
- `"__Mime__=signature$"` は MIME 型の小さなアイコンを表示します。

これらの識別子は大文字と小文字を区別します。

```basic
columnbox add "Table", 1, 2, 16, "Grace"
columnbox add "Table", 1, 3, 18, "__Mime__=application/x-person"
```
### columnbox get と get$

`columnbox get id$` は選択された行の番号、または 0 を返します。
`columnbox get$ id$, column, row` はセルのテキストを返します（アイコンでは識別子と
ファイル）。

```basic
row = columnbox get "Table"
print columnbox get$ "Table", 1, row
```
### columnbox count と count column

`columnbox count id$` は行数を、`columnbox count column id$` は列数を返します。

```basic
print columnbox count "Table", columnbox count column "Table"
```
### columnbox remove と remove column

`columnbox remove id$, row` は行を削除し、`columnbox remove column id$, number` は列
を削除します。

```basic
columnbox remove "Table", 2
```
### columnbox clear と select

`columnbox clear id$` はすべての行を削除します。`columnbox select id$, row` は行を
選択し、0 は選択を解除します。

```basic
columnbox select "Table", 1
```
### columnbox color

`columnbox color id$, part$, r, g, b` は一部の色を付けます。`"text"`、`"selection"`、
`"selection-text"`、`"non-focus-selection"`、`"row-divider"`、`"background"` です。

```basic
columnbox color "Table", "selection", 200, 200, 255
```
## ツリーボックス

### treebox

`treebox x1, y1 to x2, y2, id$, scrollbarType, view$` は入れ子の項目を表示できるリスト
を作ります。

```basic
window open 100, 100 to 400, 400, "Main", "Main"
treebox 10, 10 to 290, 290, "Tree", 1, "Main"
treebox add "Tree", "Fruit"
treebox add "Tree", "Fruit", "Apple", true
```
![treebox](../manual-images/13.3.png)

**treebox add**

`treebox add id$, item$` は最上位の項目を追加します。
`treebox add id$, head$, item$, expanded` は `head$` の下に、展開または折りたたんだ
状態で項目を追加します。

```basic
treebox add "Tree", "Fruit", "Banana", false
```
### treebox remove

`treebox remove id$, position` は最上位の項目を削除します。
`treebox remove id$, head$, item$` は入れ子の項目を削除します。

```basic
treebox remove "Tree", "Fruit", "Banana"
```
### treebox get$、count、select、sort

`treebox get$ id$, position` は項目を返し、`treebox count id$` は項目数を返し、
`treebox select id$, position` は 1 つを選択し、`treebox sort id$` はアルファベット
順に並べます。

```basic
treebox sort "Tree"
print treebox get$ "Tree", 1
```
### treebox expand と collapse

`treebox expand id$, head$` は枝を開き、`treebox collapse id$, head$` は閉じます。

```basic
treebox collapse "Tree", "Fruit"
treebox expand "Tree", "Fruit"
```
### treebox clear

`treebox clear id$` はツリー全体を削除します。

```basic
treebox clear "Tree"
```
---------------------------------------------------------------

[インデックスに戻る](./index.html)
