# 14\. メニュー

---------------------------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](./index.html)

---------------------------------------------------------------

ウィンドウはメニューバーを持てます。メニューは項目ごとに作ります。最初の `menu` 呼び
出しがバーを作り、次の呼び出しが同じメニューか新しいメニューに項目を追加し、各項目は
選ばれるとメッセージを送ります。

## menu

`menu head$, item$, shortcut$, view$` は `view$` のメニュー `head$` に `item$` を追加
します。`"--"` の項目は区切り線です。ショートカットは文字で、前に `S`（Shift）、
`C`（Control）、`O`（Option）を付けられます。コマンドキー（通常は Alt）は常にその一部
です。`"Q"` は Alt-Q、`"SQ"` は Shift-Alt-Q です。組み合わせ `"SO"`、`"SC"`、`"SCO"`
は対応していません。

選ばれた項目は `view$:head$:item$` を送ります。

```basic
window open 100, 100 to 400, 300, "Main", "Main"
menu "File", "About...", "", "Main"
menu "File", "--", "", "Main"
menu "File", "Quit", "Q", "Main"
if (message$ = "Main:File:Quit|") print "quit chosen"
```
![menu](../manual-images/14.0.png)

ここは本当に、本当に車輪の再発明をする場所ではありません。従来のメニュー見出し
（`File`、`Edit`、`View`、`Help`）と通常のショートカットを使ってください。Alt-N 新規、
Alt-O 開く、Alt-S 保存、Alt-W 閉じる、Alt-Q 終了、Alt-Z 元に戻す、Alt-X 切り取り、
Alt-C コピー、Alt-V 貼り付け、Alt-A すべて選択、Alt-F 検索、Alt-G 次を検索、Alt-H
ヘルプ、Alt-P 印刷です。ダイアログを開く項目は 3 つの点で終わり、すぐに動作する項目は
終わりません。プログラムの残りは好きなように画期的で前衛的にしてかまいませんが、
ユーザーには従来のメニューシステムを使わせてください。

## menu set

`menu set head$, radio, view$` はメニュー全体をラジオモードにし、1 つの項目だけが
マークされたままになります。`menu set head$, item$, option$, view$` は 1 つの項目を
変更します。`"Disable"`、`"Enable"`、`"Mark"`、`"Plain"` です。

```basic
menu "Tools", "Grid", "", "Main"
menu "Tools", "Rulers", "", "Main"
menu set "Tools", "Grid", "mark", "Main"
menu set "Tools", "Rulers", "disable", "Main"
```
ラジオモードでは最初の項目を自分でマークする必要があります。その後のユーザーの選択が
マークを置き換えます。

```basic
menu set "Tools", true, "Main"
```
## submenu

`submenu head$, item$, subitem$, shortcut$, view$` はメニュー `head$` の `item$` の下に
`subitem$` を追加し、足りないレベルを作ります。`"--"` は区切り線です。選ばれたサブ項目
は `view$:head$:item$:subitem$` を送ります。

```basic
window open 100, 100 to 400, 300, "Main", "Main"
submenu "File", "Alerts", "Info...", "", "Main"
submenu "File", "Alerts", "Warning...", "", "Main"
if (message$ = "Main:File:Alerts:Info...|") print "info chosen"
```
![submenu](../manual-images/14.1.png)

**submenu set**

`submenu set head$, item$, radio, view$` はサブメニューをラジオグループにします。
`submenu set head$, item$, subitem$, option$, view$` は 1 つの項目を無効化、有効化、
マーク、またはマーク解除します。

```basic
submenu set "File", "Alerts", true, "Main"
submenu set "File", "Alerts", "Warning...", "disable", "Main"
```
## subsubmenu

`subsubmenu head$, item$, subitem$, subsubitem$, shortcut$, view$` は 3 番目のレベルを
追加します。選ばれた項目は `view$:head$:item$:subitem$:subsubitem$` を送ります。

```basic
window open 100, 100 to 400, 300, "Main", "Main"
subsubmenu "File", "Alerts", "Types", "Info...", "", "Main"
if (message$ = "Main:File:Alerts:Types:Info...|") print "info chosen"
```
![subsubmenu](../manual-images/14.2.png)

subsubmenu はこのファミリーの比較的新しいメンバーです。控えめに使うとよいかもしれ
ません。

**subsubmenu set**

`subsubmenu set head$, item$, subitem$, radio, view$` は 3 番目のレベルをラジオモード
にします。6 引数の形は 1 つの項目を変更します。

```basic
subsubmenu set "File", "Alerts", "Types", true, "Main"
subsubmenu set "File", "Alerts", "Types", "Info...", "mark", "Main"
```
## ショートカットとローカライズ

メニューに表示されるショートカットは発見可能な種類です。ユーザーはそれを見られ、覚えて
おく必要がありません。`shortcut`（[第 10 章](10-Windows.html#shortcut) を参照）は
メニュー項目のないキーの組み合わせのためのものです。

`localize` が有効な間（[第 8 章](08-System_interactions.html#localization) を参照）、
メニューのメッセージは翻訳されて届きます。どの言語でもプログラムが動くよう、
`translate$()` と比較してください。

```basic
localize
window open 100, 100 to 300, 200, "Main", "Main"
menu "File", "Quit", "Q", "Main"
if (message$ = translate$("Main:File:Quit") + "|") print "quit"
```
発見できないショートカットは UI の悪夢になり得ます。どうしても使うなら、よいドキュ
メントを書くことに特に気をつけてください。

**popupmenu**

`popupmenu x, y, items$, view$` は位置にメニューを開き、選択を待ちます。項目は `|` で
区切られ、`--` は区切り線になります。関数は選ばれた項目を返し、ユーザーが別の場所を
クリックしたら `""` を返します。サブメニュー、ラジオモード、マークはポップアップメ
ニューでは利用できません。

```basic
window open 100, 100 to 300, 300, "Main", "Main"
button 10, 10 to 100, 30, "Popup", "Popup", "Main"
do
    if (instr(message$, "Popup")) chosen$ = popupmenu 10, 31, "About...|--|Quit", "Main"
    print chosen$
loop
```
ポップアップメニューがあることをユーザーに知らせてください。たとえば、開くボタンに
小さな矢印を付ける、またはこの例のように実際のボタンを置く方法があります。

![popup](../manual-images/14.3.png)

---------------------------------------------------------------

[インデックスに戻る](./index.html)
