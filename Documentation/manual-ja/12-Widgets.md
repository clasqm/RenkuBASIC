# 12\. ウィジェット

---------------------------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](./index.html)

---------------------------------------------------------------


ウィジェットはウィンドウの中のコントロールです。ボタン、チェックボックス、スライダー
などです。各ウィジェットは座標、id、置かれるビューの id で作成され、それぞれ自分の id
を含むメッセージを送ります。

## ウィジェットとプログラムの通信

ウィジェットは id を含むメッセージを送って使用を報告し、メッセージループ
（[第 10 章](10-Windows.html#messages) を参照）がそれを受け取ります。

```basic
window open 100, 100 to 300, 200, "Main", "Main"
button 20, 40 to 180, 60, "MyButton", "Hello", "Main"
while (not quitting)
    m$ = message$
    if (m$ = "MyButton|") alert "You pressed the button", "Ok", "info"
    if (instr(m$, "_QuitRequested")) quitting = true
wend
window close "Main"
```
メッセージは `|` で終わり、複数が一度に届くことがあるので、推奨されるループは文字列を
`token()` で分割します（[第 10 章](10-Windows.html#messages) を参照）。各ウィジェット
の正確なメッセージは、下のウィジェットの説明にあります。

ウィジェットはキャンバスには置けず、ウィンドウとビューにだけ置けます。

## ボタン

### button

`button x1, y1 to x2, y2, id$, label$, view$` は押されると id を送る押しボタンを作り
ます。

```basic
window open 100, 100 to 300, 200, "Main", "Main"
button 20, 40 to 180, 60, "Ok", "OK", "Main"
```
![button](../manual-images/12.0.png)

**button image**

名前とは裏腹に、このウィジェットは実際にはボタンを表示しません。画像を表示し、クリック
可能にします。ボタンのように見せたい場合は、画像をそうデザインする必要があります。

`button image x, y, id$, pressed$, normal$, disabled$, view$` は画像ファイルを
各状態の見た目とするボタンを作ります。最初の画像のサイズがボタンに使われます。
`disabled$` は `""` でもかまいません。Tracker から起動したときに相対パスは失敗する
ことがあるので、絶対パスを優先してください。

```basic
button image 10, 10, "IconButton", "/boot/home/pressed.png", "/boot/home/normal.png", "", "Main"
```
## チェックボックス

### checkbox

`checkbox x, y, id$, label$, selected, view$` は `id$:ON` と `id$:OFF` を送るチェック
ボックスを作ります。

```basic
window open 100, 100 to 400, 200, "Main", "Main"
checkbox 10, 10, "Check", "Select me", false, "Main"
if (message$ = "Check:ON|") print "selected"
```
![checkbox](../manual-images/12.1.png)

**checkbox image**

`checkbox image x, y, id$, on$, off$, disabledOn$, disabledOff$, selected, view$` は
箱とラベルの代わりに画像を使います。最後の 2 つは `""` でもかまいません。

```basic
checkbox image 10, 10, "Check", "on.png", "off.png", "", "", false, "Main"
```
### checkbox set

`checkbox set id$, selected` はコードからチェックボックスを選択または解除します。

```basic
checkbox set "Check", true
```
## ラジオボタン

### radiobutton

`radiobutton x, y, id$, label$, activated, view$` はラジオボタンを作ります。1 つの
ビュー上のラジオボタンはすべて 1 つのグループを作り、ユーザーはそのうち 1 つだけを
選べます。各ボタンは自分の id を送ります。

```basic
window open 100, 100 to 200, 200, "Main", "Main"
radiobutton 10, 10, "Radio1", "Classic", true, "Main"
radiobutton 10, 30, "Radio2", "Jazz", false, "Main"
```
![radiobutton](../manual-images/12.3.png)

**radiobutton set**

`radiobutton set id$, activated` はコードからラジオボタンを選択または解除します。
コードでは複数を同時に選択できますが、役に立つことはほとんどありません。

```basic
radiobutton set "Radio2", true
```
## スライダー

### slider

`slider x1, y1 to x2, y2, id$, label$, min, max, view$` は水平スライダーを作り
ます。オプション文字列 `"block, vertical"` や `"triangle, horizontal"`（など）が形と
方向を変更します。

```basic
window open 100, 100 to 300, 160, "Main", "Main"
slider 10, 10 to 190, 60, "Level", "Volume", 0, 10, "Main"
```
![slider](../manual-images/12.4.png)

ラベルは短くしてください。長いラベルだと、それに合わせてスライダーが横に広がり
ます。

### slider get

`slider get id$` は現在の値を返します。

```basic
print slider get "Level"
```
### slider set

`slider set id$, value` はスライダーを動かします。
`slider set id$, location$, count` は目盛りを追加します。location は `"none"`、
`"bottom"`、`"top"`、`"both"` です（垂直スライダーでは `"left"`、`"right"`）。

```basic
slider set "Level", 5
slider set "Level", "both", 5
```
### slider label

`slider label id$, start$, end$` はスライダーの両端にラベルを付けます。

```basic
slider label "Level", "quiet", "loud"
```
### slider color

`slider color id$, part$, r, g, b` は `"barcolor"`（埋まった部分）または
`"fillcolor"`（残り）の色を付けます。

```basic
slider color "Level", "barcolor", 0, 128, 255
```
## スピンコントロール

### spincontrol

`spincontrol x, y, id$, label$, min, max, step, view$` は上下の矢印付きの数値
フィールドを作ります。

```basic
window open 100, 100 to 300, 160, "Main", "Main"
spincontrol 10, 10, "Spin", "Count", 0, 100, 5, "Main"
```
![スピンコントロール](../manual-images/12.5.png)

**spincontrol get と spincontrol set**

`spincontrol get id$` は現在の値を返し、`spincontrol set id$, value` はそれを設定
します。

```basic
spincontrol set "Spin", 25
print spincontrol get "Spin"
```
## ステータスバー

### statusbar

`statusbar x1, y1 to x2, y2, id$, left$, right$, view$` は両端にラベルの付いたプログ
レスバーを作ります。

```basic
window open 100, 100 to 300, 150, "Main", "Main"
statusbar 10, 10 to 190, 40, "Bar", "Start", "End", "Main"
statusbar set "Bar", "Start", "End", 40
```
![ステータスバー](../manual-images/12.6.png)

**statusbar set**

`statusbar set id$, left$, right$, value` はバーを `value` まで満たします。`value` は
0 から 100 です。`statusbar set id$, r, g, b` は色を付けます。

```basic
statusbar set "Bar", "half way", "done", 50
statusbar set "Bar", 0, 160, 0
```
## 静的テキスト

### text

`text x, y, id$, text$, view$` はテキストラベルを置きます。2 組目の座標を付けると、
その領域の中でラベルを整列できます。`draw text` と違い、`text` はちらつかず、内容を
変更でき、y 座標はベースラインではなくテキストの上端です。

```basic
window open 100, 100 to 300, 160, "Main", "Main"
text 10, 10, "Label", "Hello World", "Main"
```
![text](../manual-images/12.7.png)

**text set**

`text set id$, alignment$` は、作成時に与えた領域の中でラベルを整列します。
`"Align-Left"`、`"Align-Center"`、`"Align-Right"` です。

```basic
text 10, 20 to 190, 40, "Label", "Centred", "Main"
text set "Label", "Align-Center"
```
## テキストコントロール

### textcontrol

`textcontrol x1, y1 to x2, y2, id$, label$, text$, view$` は 1 行のテキスト入力
フィールドを作ります。ユーザーが Return を押すと `id$:text` を送ります。

```basic
window open 100, 100 to 400, 160, "Main", "Main"
textcontrol 10, 10 to 190, 35, "Name", "Name:", "", "Main"
if (instr(message$, "Name")) print textcontrol get$ "Name"
```
![textcontrol](../manual-images/12.8.png)

**textcontrol get$**

`textcontrol get$ id$` は、Return が押されていなくてもテキストを返します。

```basic
print textcontrol get$ "Name"
```
### textcontrol clear

`textcontrol clear id$` はフィールドを空にします。

```basic
textcontrol clear "Name"
```
### textcontrol set

`textcontrol set id$, block$` は `*` で入力を隠す（`true`）か表示する（`false`）かを
選びます。`textcontrol set id$, text$` はテキストを置き換えます。
`textcontrol set id$, option$, value$` は `"align"`（`left`、`center`、`right`）、
`"exclude"` または `"include"`（許可する文字）、`"length"`（最大文字数）、`"type"`
（`"number"` は数字とピリオド、`"alphanumeric"` はすべてを許可）、`"focus"`
（`true`/`false`）、`"cursor"`（位置。フィールドにフォーカスも与える）を設定し
ます。

```basic
textcontrol set "Name", true
textcontrol set "Name", "length", "20"
textcontrol set "Name", "type", "number"
```
## テキストエディター

### textedit

`textedit x1, y1 to x2, y2, id$, scrollbarType, view$` は複数行のエディターを作り
ます。スクロールバーの種類は 0 なし、1 垂直、2 水平、3 両方です。標準のレイアウトでは
すべての辺に従います。

```basic
window open 100, 100 to 400, 300, "Main", "Main"
textedit 10, 10 to 290, 190, "Edit", 3, "Main"
textedit add "Edit", "first line"
```
![textedit](../manual-images/12.9.png)

**textedit add**

`textedit add id$, text$` はテキストを追加します。`textedit clear id$` はすべての
テキストを消します。どちらもエディターが編集不可能なときも動きます。

```basic
textedit add "Edit", "another line"
```
### textedit get$ と textedit get

`textedit get$ id$` はテキスト全体を返し、`textedit get$ id$, line` は 1 行を返し
ます。`textedit get id$, option$` は数値を返します。`"countlines"`、
`"countphysicallines"`、`"currentline"`、`"textlength"`、`"cursor-position"`、
`"vertical-scrollbar"`、`"horizontal-scrollbar"`、`"hasChanged"` です。
`"Line-Width"` と `"Line-Height"` は行番号を取ります。

`textedit get id$, "Find", text$`（または `"Case-Sensitive-Find"`）は、そのテキストを
含む行の番号か 0 を返します。

```basic
print textedit get$ "Edit"
print textedit get "Edit", "countlines"
```
### textedit set

2 つの引数では、`textedit set` は編集コマンドを実行します。`"cut"`、`"copy"`、
`"paste"`、`"clear"`、`"select-all"`、`"undo"` です。

true/false 値では `"editable"`、`"wordwrap"`、`"autoindent"`、`"changed"`（保存後に
リセットしてください）、`"has-autocompletion"`、`"color-case-sensitive"`、
`"focus"` を設定します。

数値では `"autocomplete-start"`（補完が始まる前の文字数）、`"Cursor"`（オフセット）、
`"gotoline"`、`"select"`（行）、`"tabwidth"`、`"textwidth"`（両方ともピクセル）を設定
します。

文字列では `"font"`（`draw set` と同じ）、`"autocomplete"`（単語を追加）、
`"align"`（`left`、`center`、`right`）、または文字列にポイントサイズを付けた
`"plain"`、`"fixed"`、`"bold"` を設定します。

```basic
textedit set "Edit", "editable", false
textedit set "Edit", "font", "system-fixed"
textedit set "Edit", "gotoline", 1
```
### textedit color

`textedit color id$, part$, r, g, b` は `"bgcolor"`、`"textcolor"`、`"color1"` から
`"color4"`、または `"char-color"` を設定します。
`textedit color id$, part$, command$` は構文の強調表示に単語を追加します。
`"char-color"` はその最初の文字だけを強調します。

```basic
textedit color "Edit", "color1", 0, 0, 200
textedit color "Edit", "color1", "print"
```
## ハイパーリンク

### texturl

`texturl x, y, id$, label$, address$, view$` はクリック可能なリンクを置き、そのアド
レス（ウェブ、メール、FTP）のシステムハンドラーを起動します。コンテキストメニューと
ドラッグも提供します。

```basic
window open 100, 100 to 400, 160, "Main", "Main"
texturl 10, 10, "Link", "RenkuOS wiki", "https://wayofrenkuos.miraheze.org", "Main"
```
![ハイパーリンク](../manual-images/12.10.png)

**texturl color**

`texturl color id$, part$, r, g, b` は `"Label"`、`"Click"`、`"Mouse-over"` の色を
設定します。

```basic
texturl color "Link", "Label", 0, 0, 200
```
## カラーピッカー

### colorcontrol

`colorcontrol x, y, id$, view$` は標準のカラーピッカー（276 × 54 ピクセル）を作り
ます。メッセージは送りません。`colorcontrol get` で読み、`colorcontrol set` で設定し
ます。

```basic
window open 100, 100 to 426, 176, "Main", "Main"
colorcontrol 10, 10, "Picker", "Main"
colorcontrol set "Picker", 255, 255, 255
print colorcontrol get "Picker", "red"
```
![colorcontrol](../manual-images/12.11.png)

`colorcontrol get id$, part$` は `"red"`、`"green"`、`"blue"` を返し、それぞれ 0 から
255 です。

## カレンダー

### calendar

`calendar x, y, id$, format$, date$, view$` はドロップダウンカレンダー付きの日付
フィールドを作ります。書式は `"DDMMYYYY"` または `"MMDDYYYY"` に `.`、`/`、または
`\\-` を付けたもので、たとえば `"DDMMYYYY."` です。空の日付は今日を意味します。カレン
ダーはメッセージを送りません。

```basic
window open 100, 100 to 300, 200, "Main", "Main"
calendar 10, 10, "Cal", "DDMMYYYY.", "", "Main"
```
![calendar](../manual-images/12.12.png)

**calendar get$ と calendar set**

`calendar get$ id$` は選ばれた日付をカレンダー自身の書式で返し、
`calendar set id$, date$` は同じ書式で設定します。

```basic
calendar set "Cal", "07.12.2026"
print calendar get$ "Cal"
```
## オプションとツールチップ

### option set

`option set id$, option$` と `option set id$, option$, value` はコントロールを調整し
ます。


|オプション     |値          |効果                                                |
|---|---|---|
|`"Auto-Resize"`|`\-`        |ビューを推奨サイズにサイズ変更する                  |
|`"Focus"`      |true/false  |キーボードフォーカスを与える、または外す            |
|`"Enabled"`    |true/false  |コントロールを有効または無効にする                  |
|`"Label"`      |テキスト    |コントロールのラベルを変更する                      |
|`"Visible"`    |true/false  |コントロールを表示または非表示にする                |
|`"Bgcolor"`    |色の名前    |背景を変更する。例: `"B_PANEL_BACKGROUND_COLOR"`    |

ここでのコントロールはチェックボックス、ラジオボタン、スライダー、テキストコントロール、
ボタン、カラーピッカー、スピンコントロール、カレンダーです。

```basic
option set "Ok", "Enabled", false
option set "Ok", "Label", "Not now"
option set "Name", "Focus", true
```
### option color

`option color view$, "BGColor", r, g, b` は任意のビューの背景を設定します。
`draw set` と違い、ビュー自体を変更し、描画後も残ります。

```basic
option color "Main", "BGColor", 240, 240, 240
```
### tooltip

`tooltip id$, text$` はマウスがビューやウィジェットの上で止まっているときに 1 行の
ヒントを表示します。空のテキストはツールチップを削除します。

```basic
tooltip "Ok", "Save the file and close the window"
```
### tooltip color

`tooltip color "bgcolor"|"textcolor", r, g, b` はプログラム内のすべてのツールチップ
の色を変更します。

```basic
tooltip color "bgcolor", 0, 0, 0
tooltip color "textcolor", 255, 255, 255
```
---------------------------------------------------------------

[インデックスに戻る](./index.html)
