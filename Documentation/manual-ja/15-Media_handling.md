# 15\. メディア処理

---------------------------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](./index.html)

---------------------------------------------------------------


## ビットマップ

ビットマップはメモリー内の画像です。`draw` コマンドで描画し、`draw bitmap` でビュー
に表示できます。

### bitmap

`bitmap width, height, id$` はそのサイズのビットマップを、透明な白で満たして作り
ます。

```basic
bitmap 100, 100, "Tile"
draw set true, "HighSolidFill", "Tile"
draw circle 50, 50, 40, "Tile"
```
### bitmap color

`bitmap color x, y, id$, part$` はピクセルの赤、緑、青の値を返します。

```basic
print bitmap color 50, 50, "Tile", "red"
```
### bitmap get

`bitmap get x1, y1 to x2, y2, target$, source$` はビットマップまたはキャンバスから
矩形を新しいビットマップにコピーします。

`bitmap get size, bitmap$, file$` は指定した正方形サイズ（40 なら 40×40 ピクセル）で
ファイルの Tracker アイコンをコピーします。

`bitmap get bitmap$, option$, path$` はアイコンをコピーします。`"Path"` ではファイルの
大きなアイコン（32×32）、`"Mime"` または `"Mime16"` では MIME 型の 16×16 アイコン、
`"Mime32"` では 32×32 アイコンです。

`bitmap get bitmap$, "Width"` と `"Height"` は寸法を返します。

```basic
bitmap get "Icon", "mime32", "application/x-vnd.Be-MAIL"
print bitmap get "Icon", "width"
```
### bitmap image

`bitmap image file$, bitmap$` は画像ファイルを新しいビットマップに読み込み、0 を返し
ます。読み込めなければ 0 以外を返します。

```basic
err = bitmap image "/boot/home/picture.png", "Photo"
```
### bitmap save

`bitmap save bitmap$, file$, format$` はビットマップをディスクに書き込み、既存の
ファイルを置き換えます。形式は `"png"`、`"tiff"`、`"ppm"`、`"bmp"`、`"jpeg"`、`"tga"`
です。成功なら 0 を返します。

```basic
bitmap 20, 20, "Sq"
draw rect 0, 0 to 19, 19, "Sq"
print bitmap save "Sq", "/boot/home/square.png", "png"
```
### bitmap remove

`bitmap remove bitmap$` はビットマップを解放します。

```basic
bitmap remove "Sq"
```
### screenshot

`screenshot x1, y1 to x2, y2, bitmap$` はデスクトップの一部を新しいビットマップに
コピーします。

```basic
screenshot 0, 0 to 200, 100, "Shot"
bitmap save "Shot", "/boot/home/shot.png", "png"
```
## サウンド

### sound play、sound stop、sound wait

`sound play file$, loop` はサウンドファイルを再生し、id を返します。`loop` が 1 なら
繰り返します。`sound stop id` は停止し、`sound wait id` は終わるまでブロックしま
す。WAV や MP3 など、システムが対応する形式はすべて動きます。

```basic
id = sound play "/boot/home/ding.wav", 0
sound wait id
```
### mediasound play と mediasound stop

`mediasound play file$` はストリームを再生し、id を返し、`mediasound stop id` は停止
します。ストリームを止める前に、システムに少し時間を与えてください。

```basic
id = mediasound play "/boot/home/tune.mp3"
sleep 3
mediasound stop id
```
### beep と bell

`beep` と `bell` はシステムベルを 1 回鳴らします。これらは同義語です。

```basic
beep
print "that was the bell"
```
注意: 最近のコンピューターのほとんどは、この命令（ちなみに ASCII chr$(7) です）に反応
しなくなりました。よくても、起動時にコンピューターが鳴らす音として気づくかもしれませ
んが、それさえ消えつつあるようです。RenkuBASIC には後方互換性のために残ってい
ます。

### loudness set

`loudness set n` はシステム音量を設定します。`peek("loudness")` で読み戻せます。

```basic
loudness set -20
print peek("loudness")
```
### サウンドのデザイン

サウンドはインターフェースを支えるべきで、飾るべきではありません。すべての人が聞ける
わけではない（ミュートになっているか、ユーザーが聴覚障害を持つかもしれません）ので、
大切な情報を音だけに入れないでください。また、クリックのたびにベルを鳴らさないで
ください。

## 印刷

### printer

`printer job$, setup$, view$` はビューを `job$` という名前で印刷キューに送り
ます。`setup$` が空なら最初にプリンター設定を求め、そうでなければ `printer setup` が
保存したファイルを使います。スラッシュのない短いジョブ名を使ってください。

成功なら 0、ページ設定に失敗すれば 1、設定の読み込みに失敗すれば 2、ビューが見つから
なければ 3、ジョブにページがなければ 4、印刷がキャンセルまたは失敗すれば 5 を返し
ます。

```basic
window open 100, 100 to 300, 300, "Main", "Main"
view 10, 10 to 190, 160, "Page", "Main"
draw set "bgcolor", 255, 255, 255, "Page"
draw text 20, 40, "Printed page", "Page"
print printer "My job", "", "Page"
```
白いビューが最もよく印刷されます。透明な描画（`draw set alpha`）は正しく印刷されません。
`button image` と `checkbox image` の画像も印刷に失敗することがあります。代わりに
`draw image` を使ってください。

### printer setup

`printer setup file$` はプリンター設定を開き、`file$` に保存します。ユーザーがキャン
セルしたら何も書き込まれません。少なくとも 1 つのウィンドウが開いている必要があり
ます。

```basic
window open 100, 100 to 300, 300, "Main", "Main"
printer setup "/boot/home/printer.conf"
```
---------------------------------------------------------------

[インデックスに戻る](./index.html)
