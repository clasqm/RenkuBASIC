# 10\. ウィンドウ

---------------------------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](./index.html)

---------------------------------------------------------------

グラフィカルインターフェースを持つ RenkuBASIC プログラムは、1 つ以上のウィンドウを開き、
そこにウィジェットと描画を置き、ループでメッセージを読みます。

## window open

`window open x1, y1 to x2, y2, id$, title$` は画面座標 `(x1, y1)` に、右下角が
`(x2, y2)` になるウィンドウを開きます。`id$` はそれ以降のすべてのコマンドでウィンドウ
を指す名前です。ウィンドウはビューでもあり、描画したりウィジェットを置いたりでき
ます。`title$` はタブのテキストで、空でもかまいません。

```basic
window open 100, 100 to 400, 300, "Main", "My first window"
sleep 10
window close "Main"
```
![最初のウィンドウ](../manual-images/10.0.png)

プログラムがウィンドウに描画の機会を与えるまで何も表示されません。`message$` を呼ぶと
それが行われます（下を参照）。`sleep` コマンドでもかまいません。

起動時に描画がたくさんあるウィンドウは、負の座標で画面外に開いて中身を満たしてから、
`window set ..., "MoveTo", x, y` で所定の位置に移動できます。

## window close

`window close id$` はウィンドウを閉じ、その中のすべて（ウィジェット、ビュー、描画）を
削除します。その後に id は無効になり、使うとエラーになるので、自分の管理からも外して
ください。

```basic
window open 300, 300 to 500, 420, "Small", "Small"
window close "Small"
```
## window count

`window count` はアプリケーションの開いているウィンドウの数を返します。

```basic
window open 100, 100 to 200, 200, "One", "One"
window open 300, 100 to 400, 200, "Two", "Two"
print window count
```
`2` を表示します。

## window get

`window get id$, option$` はウィンドウのプロパティーを 1 つ返します。オプションは次の
とおりです。


|オプション                         |返す値                                    |
|---|---|
|`"Position-X"`, `"Position-Y"`     |画面に対する左上角                        |
|`"Width"`, `"Height"`              |現在のサイズ                              |
|`"Minimum-Width"`, `"Minimum-Height"`|許可される最小サイズ                    |
|`"Maximum-Width"`, `"Maximum-Height"`|許可される最大サイズ                    |
|`"Exists"`                         |ウィンドウが存在すれば 1、なければ 0      |
|`"Minimized-To-Deskbar"`           |ウィンドウが最小化されていれば 1          |

```basic
window open 100, 100 to 300, 300, "Main", "Main"
print window get "Main", "Width"
print window get "Main", "Exists"
```
## window set

`window set id$, option$` は、省略可能な数値または値を付けて、ウィンドウの見た目と動作
を変更します。

引数なしのオプション:


|オプション                           |効果                                         |
|---|---|
|`"Activate"`, `"Deactivate"`         |ウィンドウを前面に出す、または背面に回す     |
|`"Minimize"`                         |最小化、または最小化したウィンドウを元に戻す|
|`"Maximize"`                         |ウィンドウを最大化                           |
|`"Enable-Updates"`, `"Disable-Updates"`|描画の更新を有効または無効にする           |

`x, y` を取るオプション: `"ResizeTo"`、`"MoveTo"`、`"MinimumTo"`、`"MaximumTo"`。

```basic
window set "Main", "MinimumTo", 200, 150
window set "Main", "MoveTo", 50, 50
```
文字列値を取るオプション:

- `"Look"`: `"Document"`、`"Titled"`（既定）、`"Floating"`、`"Modal"`、
  `"Bordered"`、`"No-Border"`
- `"Feel"`: `"Normal"`（既定）、`"Modal-App"`、`"Modal-All"`、`"Floating-App"`、
  `"Floating-All"`
- `"Flags"`: `"Not-Closable"`、`"Not-Zoomable"`、`"Not-Minimizable"`、
  `"Not-H-Resizable"`、`"Not-V-Resizable"`、`"Not-Resizable"`、
  `"Accept-First-Click"` の任意の組み合わせ、または `"Reset"`
- `"Workspace"`: `"Current"`（既定）または `"All"`
- `"Title"`: 新しいタイトル

```basic
window open 100, 100 to 400, 300, "Main", "Main"
window set "Main", "Look", "Document"
window set "Main", "Flags", "Not-Resizable"
window set "Main", "Title", "Renamed"
```
`"Modal-All"` ウィンドウはシステム全体をブロックします。プログラムが本当にそれを必要
とする場合以外は避けてください。

## pcworkspaces

`pcworkspaces` はシステムが設定されているワークスペースの数を返します。

```basic
print "You have ", pcworkspaces, " workspaces"
```
## メッセージ

### message$

`message$` は最後の呼び出し以降に到着したメッセージを、`|` で区切られた 1 つの文字列
として返します。ブロックはしません。何も起こっていないときは `""` を返します。呼び出し
でキューが空になるので、メッセージは一度だけ見られます。すぐに保存するか分割してくだ
さい。

処理すべきメッセージ:


|メッセージ                       |意味                                             |
|---|---|
|`_QuitRequested`                 |アプリケーションに終了が求められた               |
|`id$:_QuitRequested`             |ウィンドウの閉じるボタンが押された               |
|`id$:_Activated`, `id$:_Deactivated`|ウィンドウがフォーカスを得た、または失った     |
|ウィジェットの id と値           |ウィジェットが使われた（第 12 章と第 13 章を参照）|
|`_Scripting:...`                 |他のプログラムからのメッセージ（`message send` を参照）|

推奨されるループは、文字列全体をトークンに分割し、各部分を処理するものです。

```basic
window open 100, 100 to 300, 300, "Main", "Main"
dim m$(8)
while (not quitting)
    for i = 1 to token(message$, m$(), "|")
        if (m$(i) = "Main:_QuitRequested" or m$(i) = "_QuitRequested") quitting = true
    next i
wend
window close "Main"
```
`message$` はウィンドウとウィジェットに描画に必要な時間も与えるので、描画プログラムは
メッセージに関心がなくても定期的に呼ぶべきです。

### message send

`message send signature$, text$` は他の RenkuBASIC プログラムにメッセージを送り、受け
取った側は `_Scripting:text$` として受け取ります。成功なら 0、プログラムが見つから
なければ 1、キューがいっぱいなら 2、タイムアウトなら 3、その他のエラーなら 4 を返し
ます。

```basic
r = message send "application/x-vnd.myapp", "hello"
print "result: ", r
```
プログラムのシグネチャーは、ファイルの先頭近く（最初の 1 キロバイト）のコメントで設定
しない限り `application/x-vnd.renkubasic-app` です。コメントは行の最初の文字として `#`
で始まるか、`//` で始まる必要があり、`mimetype` という単語は大文字小文字を問わずに見
つかります。

```basic
#mimetype "application/x-vnd.Pong.yab"
// mimetype "application/x-vnd.myapp"
```
2 つのアプリケーションはシグネチャーを共有できないので、既定のシグネチャーで同時に
実行できるのは 1 つだけです。別のプログラムと並んで実行する必要が生じたらすぐに、各
プログラムに独自のシグネチャーを与えてください。古典的なデモプログラムの Ping と Pong
の組では、`Pong.yab` に `application/x-vnd.Pong.yab` を与え、`Ping.yab` からそこへ
送っています。

```basic
#mimetype "application/x-vnd.Pong.yab"
window open 400, 100 to 600, 300, "Pong", "Pong"
while (not quitting)
    m$ = message$
    if (instr(m$, "_Scripting")) print "got ", m$
    if (instr(m$, "Quit")) quitting = true
wend
window close "Pong"
```
## マウス

### ismousein()

`ismousein(view$)` は、指定したビューの上にマウスポインターがある間 1 を返します。
そのウィンドウがアクティブでなくてもかまいません。

```basic
window open 100, 100 to 300, 300, "Main", "Main"
print ismousein("Main")
```
### mouse message$()

`mouse message$(view$)` は `"x:y:left:middle:right"` を返します。座標はビューに
対するもので、各ボタンは 1 または 0 です。

```basic
window open 100, 100 to 300, 300, "Main", "Main"
dim p$(5)
token(mouse message$("Main"), p$(), ":")
print "mouse at ", p$(1), ",", p$(2)
```
### mouse message$

ビューを指定しない `mouse message$` は、同じ情報の前にポインターがあるビューの名前を
付けて返します。`"view:x:y:left:middle:right"` です。

```basic
print mouse message$
```
### mouse set

`mouse set option$` はポインターを変更します。`"Hide"` は隠し、`"Show"` は戻し、
`"Obscure"` は動かすまで隠します。`"CROSSHAIR"`、`"CROSSHAIR2"`、`"FACE"`、
`"CLOCK1"` から `"CLOCK6"`、`"WAIT"` は形を変えます。

```basic
mouse set "Hide"
sleep 2
mouse set "Show"
```
## キーボード

### keyboard message$()

`keyboard message$(view$)` は、ビューがフォーカスを持っていた間に押されたキーを返し
ます。なければ `""` です。通常のキーはそのまま返し、ファンクションキーは `f1` から
`f24`、特殊キーは `enter`、`backspace`、`del`、`esc`、`pageup`、`pagedown`、`tab` を
返します。テキストウィジェットが邪魔されないよう、まずビューにフォーカスを与えて
ください。

```basic
window open 100, 100 to 300, 300, "Main", "Main"
option set "Main", "Focus", true
print keyboard message$("Main")
```
### shortcut

`shortcut view$, keys$, message$` は、ビューがフォーカスを持っている間にキーの組み合
わせが押されるたびにメッセージを送ります。最後の文字がキーで、その前の `S`、`C`、`O`
が Shift、Control、Option を追加します。コマンドキー（Alt、またはユーザーが入れ替えて
いれば Control）は常に含まれます。`"B"` は Alt-B、`"SQ"` は Shift-Alt-Q です。

```basic
window open 100, 100 to 300, 200, "Main", "Main"
shortcut "Main", "B", "About"
option set "Main", "Focus", true
if (instr(message$, "About")) alert "About this program", "Ok", "info"
```
Alt-X、Alt-C、Alt-V、Alt-A はシステム自身の切り取り、コピー、貼り付け、すべて選択の
ショートカットで、Alt-W と Alt-Q はウィンドウを閉じてプログラムを終了します。これらの
組み合わせに別の意味を与えないでください。`shortcut` はシステムがまだ使っていないキー
のためのものです。標準的な操作には、ユーザーに見えるので、従来のショートカットを持つ
メニュー項目を使ってください（[第 14 章](14-Menus.html#shortcuts-and-localization) を
参照）。

---------------------------------------------------------------

[インデックスに戻る](./index.html)
