# 11\. ビューと描画

---------------------------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](./index.html)

---------------------------------------------------------------

ビューはウィンドウを領域に分けます。各ビューは id を持ち、左上角を 0,0 とする独自の
座標系を持ち、描画、ウィジェット、さらにビューを入れられます。ウィンドウ自体もビュー
なので、多くの単純なプログラムはウィンドウに直接ウィジェットを置いて済ませます。しか
しビューを中間の構造として使う利点があります。不要になったら、ビューをウィジェット
ごと破棄できます。

## view

`view x1, y1 to x2, y2, id$, parent$` は `parent$` の中に単純なビューを作ります。

```basic
window open 100, 100 to 400, 300, "Main", "Main"
view 10, 10 to 190, 180, "Area", "Main"
draw set "bgcolor", 220, 220, 255, "Area"
```
これは最も基本的な種類のビューで、存在することを示す視覚的な表示はありません。

**view get**

`view get id$, option$` はプロパティーを返します。`"Position-X"`、`"Position-Y"`、
`"Width"`、`"Height"`、`"Exists"`、`"Focused"` です。最後の 2 つは 1 または 0 を
返します。

```basic
print view get "Area", "Width"
print view get "Area", "Focused"
```
### view remove

`view remove id$` はビューとその中身をすべて削除します。ウィンドウ自体はこの方法で
は削除できません。`window close` を使ってください。他の場所にメニューやドロップボックス
がある間にビューを削除すると、その内部情報が消えることがあります。メニューのショート
カットを持つビューは決して削除してはいけません。ウィンドウの id$ と違い、ビューの id$
は削除後に再利用できます。

```basic
view 10, 10 to 100, 100, "Temp", "Main"
view remove "Temp"
```
### view dropzone

`view dropzone id$` はビューが上にドロップされたファイルを受け入れるようにします。
ドロップされたパスはメッセージとして届き、複数のファイルをドロップしたときは逆順に
なります。

```basic
window open 100, 100 to 300, 300, "Main", "Main"
view 10, 10 to 190, 190, "Drop", "Main"
view dropzone "Drop"
if (instr(message$, "Drop")) print "a file was dropped on Drop"
```
### view scale

`view scale id$, option$, factor` はビューとその中に描かれたものをすべて拡大縮小し
ます。係数 1.0 が通常のサイズです。

```basic
window open 100, 100 to 400, 300, "Main", "Main"
view 10, 10 to 190, 180, "Area", "Main"
draw rect 0, 0 to 100, 100, "Area"
view scale "Area", "Scale", 0.5
```
### view replicant

`view replicant id$` はビュー `id$` をレプリカントコンテナーにします。レプリカントを
そのビューにドラッグできるようになります。レプリカントはビューの境界内にとどまり
ます。ビューはすでに存在する必要があります。

```basic
window open 100, 100 to 300, 300, "Main", "Main"
view 10, 10 to 190, 190, "Shelf", "Main"
view replicant "Shelf"
```



## boxview

`boxview x1, y1 to x2, y2, id$, label$, lineType, parent$` はラベルの付いた枠を持つ
ビューを作ります。線の種類 0 は枠なし、1 は単純な線、2 は飾りのある線です。ラベルが空
ならラベルは表示されません。boxview の使用可能な領域は枠の少し内側から始まり、描画が
枠を覆わないようにします。子はその内側の領域に対する座標を使います。

```basic
window open 100, 100 to 300, 300, "Main", "Main"
boxview 10, 10 to 190, 190, "Box", "Options", 0, "Main"
```
### boxview set

`boxview set id$, option$, value$` は `"Label"` または `"Line"` の種類を変更し
ます。

```basic
boxview set "Box", "Label", "Settings"
boxview set "Box", "Line", "1"
```
![boxview](../manual-images/11.0.png)

boxview は `view remove` で削除します。

## canvas

`canvas x1, y1 to x2, y2, id$, parent$` はビットマップに描画するビューなので、決して
ちらつかず、`draw flush` も必要としません。サイズは固定で、サイズ変更はできず、白から
始まり、既定の描画色は黒です。`draw flush` はキャンバスをクリアできません。描画は
ビットマップに直接入るので、クリアするキューがありません。

```basic
window open 100, 100 to 300, 300, "Main", "Main"
canvas 10, 10 to 190, 190, "Pad", "Main"
draw circle 90, 90, 60, "Pad"
```
![canvas](../manual-images/11.14.png)

**layout**

`layout layout$, view$` はこのコマンドの後に作成されるウィジェットの、ビューのウィンドウ
に対するサイズ変更の動作を設定します。描画には影響しません。

- `"Standard"`: ウィジェットは下辺と右辺に従いますが、リストボックスとテキスト編集は
  すべての辺に従います。
- `"All"`: すべての辺に従い、サイズ変更します。
- `"None"`: 上辺と左辺に従います。
- 水平部分と垂直部分をその順に組み合わせたもの: `"Left"`、`"Right"`、`"Left, Right"`、
  `"H-Center"`、および `"Top"`、`"Bottom"`、`"Top, Bottom"`、`"V-Center"`。例:
  `"Right, Top"`。

```basic
window open 100, 100 to 400, 300, "Main", "Main"
layout "All", "Main"
button 10, 10 to 100, 40, "Ok", "Ok", "Main"
```
## スクロールバー

`scrollbar id$, type, view$` はビューをスクロール可能にします。`scrollbar get` は位置
を返し、`scrollbar set` は枠、位置、範囲、ステップのサイズを変更します。

```basic
window open 100, 100 to 300, 300, "MainWindow", "Main"
view 0,0 to 185,200, "Main", "MainWindow"
scrollbar "Box", 1, "Main"
print scrollbar get "Box", "Vertical"
```
![スクロールバーのあるビュー](../manual-images/11.1.png)

上の例を見てわかるように、ビューはスクロールバーのために少しのスペース（約 15 ピク
セル）を空ける必要があります。スクロールバーはビュー自体の一部ではなく、横（または下）
に貼り付きます。

`scrollbar set` は枠のオプション（`"no-border"`、`"plain-border"`、`"fancy-border"`）
または、最小と最大を取る `"Vertical Position"`、`"Horizontal Position"`、
`"Vertical Range"`、`"Horizontal Range"`、小さなステップと大きなステップを取る
`"Vertical Steps"`、`"Horizontal Steps"` のいずれかを受け付けます。既定は位置 0、範囲
1000、ステップ 1 と 10 です。

```basic
scrollbar set "Box", "plain-border"
scrollbar set "Box", "Vertical Range", 0, 500
scrollbar set "Box", "Vertical Steps", 5, 50
```
ウィンドウもビューの一種ですが、ウィンドウに直接スクロールバーを追加することはでき
ません。

ビューを本当にスクロールさせたいか慎重に考えてください。正しくするのは難しく、ユー
ザーがサイズを変えた後にウィンドウの途中にスクロールバーが残ることになりかねません。
ウィンドウがすべてのウィジェットに十分な大きさでないなら、タブ付きビューに分割する
べきかもしれません（下を参照）。多くのウィジェットは独自のスクロールバーも持ち
ます。

## 分割ビュー

`splitview x1, y1 to x2, y2, id$, vertical, normalStyle, parent$` は、ドラッグできる
区切り線で隔てられた 2 つのビュー `id$1` と `id$2` を作ります。`vertical` は垂直の
区切り線（左右並び）を選び、`normalStyle` は太い区切り線を選びます。

```basic
window open 100, 100 to 400, 300, "Main", "Main"
splitview 10, 10 to 390, 290, "Split", true, true, "Main"
draw set "bgcolor", 220, 220, 255, "Split1"
draw set "bgcolor", 255, 240, 220, "Split2"
```
![splitview](../manual-images/11.2.png)

`splitview get id$, "Divider"` は区切り線の位置を返し、
`splitview set id$, "Divider", position` はそれを移動し、
`splitview set id$, "MinimumSizes", a, b` は動かせる範囲を制限します。

```basic
splitview set "Split", "Divider", 100
print splitview get "Split", "Divider"
```
## スタックビュー

`stackview x1, y1 to x2, y2, id$, count, parent$` は `count` 個のビューを重ねて作り、
`id$1`、`id$2` などの名前を付けます。見えるのは 1 つだけです。

```basic
window open 100, 100 to 400, 300, "Main", "Main"
stackview 10, 10 to 390, 290, "Stack", 3, "Main"
draw set "bgcolor", 255, 200, 200, "Stack1"
draw text 20, 40, "first", "Stack1"
```
![stackview](../manual-images/11.3.png)

`stackview set id$, n` はビュー `n` を表示し、`stackview get id$` は見えているビューの
番号を 1 から数えて返します。

```basic
stackview set "Stack", 2
print stackview get "Stack"
```
## タブビュー

`tabview x1, y1 to x2, y2, id$, position$, parent$` はタブ付きビューを作ります。タブは
`"top"`、`"bottom"`、`"left"`、`"right"` に置けます。タブは
`tabview add id$, tabName$` で追加し、各タブの内容用のビュー `id$1`、`id$2`、... も
作られます。

```basic
window open 100, 100 to 400, 300, "Main", "Main"
tabview 10, 10 to 390, 290, "Tabs", "top", "Main"
tabview add "Tabs", "First"
tabview add "Tabs", "Second"
draw text 20, 40, "content", "Tabs1"
```
![tabview](../manual-images/11.4.png)

`tabview set id$, n` はタブを選び、`tabview get id$` は現在のタブを返します。

```basic
tabview set "Tabs", 2
print tabview get "Tabs"
```
## 描画

すべての描画コマンドは最後に描画先を取ります。ビュー、キャンバス、またはビットマップ
です。座標は描画先に対する相対座標です。

### draw set

`draw set` は色、透明度、塗りスタイル、フォントを変更します。

色は `"bgcolor"`、`"lowcolor"`、`"highcolor"` で、それぞれ赤、緑、青の値（0 から 255）が
続きます。

```basic
window open 100, 100 to 300, 300, "Main", "Main"
draw set "bgcolor", 0, 0, 100, "Main"
draw set "highcolor", 255, 255, 0, "Main"
draw text 20, 80, "yellow on blue", "Main"
```
`draw set alpha, n`（0 透明から 255 不透明）は描画プリミティブに影響し、画像には影響し
ません。透明描画は正しく出力されません。

`draw set stroke, pattern$, target$` は輪郭（`true`）か塗り（`false`）を選び、パターン
`"HighSolidFill"`、`"LowSolidFill"`、`"CheckeredFill"`、または 8 つの ASCII 文字による
独自の 8×8 パターンを指定します。

`draw set font$, target$` は描画フォントを設定します。
`"Family, Style, Size, Option, Rotation, Shear"`（option は `bold`、`italic`、
`outlined`、`underscore`、`strikeout`、`regular` のいずれか、回転は度、shear は 45 から
135）またはシステムフォントのショートカットです。

- `"system-plain"`、`"system-bold"`、`"system-fixed"`
- `"system-italic"`、`"system-underline"`、`"system-strikeout"`
- `"system-plain-double"`、`"system-bold-double"`、`"system-fixed-double"`
- `"system-italic-double"`、`"system-underline-double"`、`"system-strikeout-double"`

italic、underline、strikeout のショートカットは、通常のシステムフォントにそのスタイル
を付けたものです。`-double` のショートカットは基本フォントの 2 倍のサイズを使います。
同じショートカットはテキスト編集のフォントの `textedit set` でも使えます。

```basic
draw set "bgcolor", 0, 0, 100, "Main"
draw set "lowcolor", 0, 0, 100, "Main"
draw set "highcolor", 255, 255, 0, "Main"
draw set "Zurich, Roman, 25", "Main"
draw text 20, 80, "RenkuBASIC", "Main"
```
### draw dot

`draw dot x, y, target$` は 1 ピクセルを描きます。

```basic
window open 100, 100 to 400, 300, "Main", "Main"
for i = 0 to 280
    draw dot i, 100 + 50 * sin(i / 20), "Main"
next i
```
![draw dot](../manual-images/11.5.png)

### draw line

`draw line x1, y1 to x2, y2, target$` は直線を描きます。

```
window open 100, 100 to 400, 300, "Main", "Main"
draw line 10, 10 to 280, 180, "Main"
```
![draw line](../manual-images/11.6.png)

### draw rect と draw roundrect

`draw rect x1, y1 to x2, y2, target$` は矩形を描きます。
`draw roundrect x1, y1 to x2, y2, rx, ry, target$` は角を丸めます。

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw rect 10, 10 to 100, 60, "Main"
draw roundrect 120, 10 to 220, 60, 10, 10, "Main"
```
![draw rect](../manual-images/11.7.png)

### draw circle と draw ellipse

`draw circle x, y, radius, target$` は `(x, y)` を中心とする円を描きます。
`draw ellipse x, y, radiusX, radiusY, target$` は楕円を描きます。

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw circle 80, 100, 50, "Main"
draw ellipse 200, 100, 60, 30, "Main"
```
![draw circle](../manual-images/11.8.png)

### **draw arc**

`draw arc x, y, rx, ry, startAngle, span, target$` は楕円の一部を描きます。角度は度で、
反時計回りで、0 が右方向です。

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw arc 140, 100, 80, 80, 270, 90, "Main"
```
![draw arc](../manual-images/11.9.png)

### draw curve

`draw curve x1, y1, x2, y2, x3, y3, x4, y4, target$` は 4 つの制御点を通るベジェ曲線
を描きます。

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw curve 10, 150, 75, 60, 150, 20, 250, 140, "Main"
```
![draw curve](../manual-images/11.10.png)

### draw triangle と draw polygon

`draw triangle x1, y1, x2, y2, x3, y3, target$` は三角形を描きます。
`draw polygon x1, y1, x2, y2, x3, y3, x4, y4, target$` は最大 4 点の多角形を描きます
（使わない点は 0, 0 にします）。

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw triangle 40, 60, 80, 20, 120, 60, "Main"
draw polygon 150, 60, 190, 20, 230, 60, 190, 100, "Main"
```
![draw triangle](../manual-images/11.11.png)

### draw text

`draw text x, y, text$, target$` は左ベースラインを `(x, y)` にしてテキストを描きます。
テキストは lowcolor でアンチエイリアスされるので、くっきりしたテキストには lowcolor を
背景色に設定してください。

```basic
window open 100, 100 to 400, 300, "Main", "Main"
draw set "bgcolor", 255, 200, 200, "Main"
draw set "lowcolor", 255, 200, 200, "Main"
draw set "highcolor", 0, 0, 0, "Main"
draw text 20, 50, "Drawn text", "Main"
```
![draw text](../manual-images/11.12.png)

### draw get と draw get$

`draw get "Text-Width", text$, target$` は現在のフォントでの文字列の幅を返し、
`draw get "Max-Text-Height", target$` はベースラインの下の部分も含めたフォントの最大
高さを返します。

`draw get$ "FontFamily"` はすべてのフォントファミリーを `|` で区切って返し、
`draw get$ family$` はあるファミリーで利用できるスタイルを返します。

```basic
w = draw get "Text-Width", "Hello", "Main"
h = draw get "Max-Text-Height", "Main"
print w, "x", h
```
### draw flush

`draw flush target$` はビューに描かれたものをすべて消します。キャンバスやビットマップ
では動かず、ウィジェットにも影響しません。

```basic
draw line 0, 0 to 100, 100, "Main"
draw flush "Main"
```
### draw image

`draw image x, y, file$, target$` は画像ファイルを読み込み、そのままのサイズで描き
ます。`to x2, y2` を付けると、その矩形に収まるよう拡大縮小します。座標 -1 は縦横比を
保ち、両方の座標が -1 なら拡大縮小しません。

関数は成功なら 0、ファイルが見つからなければ 1、システムにその形式のトランスレーター
がなければ 2、変換に失敗すれば 3、ビットマップを切り離せなければ 4 を返します。

```basic
window open 100, 100 to 400, 300, "Main", "Main"
err = draw image 10, 10 to 290,190, "engl_003.jpg", "Main"
if (err) print "could not load the picture: ", err
```
![draw image](../manual-images/11.13.png)

### draw bitmap

`draw bitmap x, y, bitmap$, mode$, target$` はビットマップを描きます。`mode$` は透明性
を無視する `"Copy"` か、透明性を尊重する `"Alpha"` です。`to x2, y2` を付ける形は
ビットマップを拡大縮小し、`draw image` と同じ -1 のルールを使います。

```basic
draw bitmap 10, 10, "Picture", "Alpha", "Main"
```
ビットマップ自体の作成と塗りつぶしは
[第 15 章](15-Media_handling.html#bitmaps) で説明しています。

---------------------------------------------------------------

[インデックスに戻る](./index.html)
