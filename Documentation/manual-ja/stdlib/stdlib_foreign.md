# 外部サブルーチン

**RenkuBASIC のコード内で外部プログラムを使います。**

これらのサブルーチンは、RenkuOS の既定のインストールには同梱されず、RenkuOSPorts
リポジトリーからもインストールできないユーティリティーを使います。外部のウェブサイト
からダウンロードし、場合によってはコンパイルする必要があります。**または** RenkuBASIC
に同梱されています。各ルーチンの手順が続きます。

ユーザーが下層のユーティリティーを持っていることを確認する必要があります。

このライブラリーを使うには、コードの早い段階で次のコマンドを書きます:

`import stdlib_foreign`

---------------------------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](../index.html)

---------------------------------------------------------------
## Banner()

大きなテキストを表示します。

これは `figlet` と `toilet` のより単純な代替で、同梱の `stdlib_banner` ユーティリティー
を使います。元のソースコードは
[こちら](https://github.com/UffeJakobsen/sysvbanner)にあります。元のライセンスが引き
続き適用されます。

プログラムを配布する場合は、この実行ファイルも一緒に配布する必要があります。

**使用法**: Banner (text$)

## ButtonBox()

ボタンの列を持つウィンドウを作ります。

ボタンの列を GTK3 ウィンドウに動的に作成して表示し、それぞれ押されるとコマンドを実行
します。

**使用法**: `ButtonBox(label$, buttons$)`

+ `label$`: 黄色いタブのテキスト。スペースも使えます。
+ `buttons$`: ボタンのタイトルとコマンドを交互に、スペースで区切った文字列。

**例**

```
import stdlib_foreign
ButtonBox("This is a test", "Editor StyledEdit Browser WebPositive Updater SoftwareUpdater")
```

![](imgs/foreign_buttonbox.png)

`ButtonBox()` は `sgt` ユーティリティーを使います。
[こちら](https://sourceforge.net/projects/misc-RenkuOS-utilities-and-ports/files/sgt/)
からダウンロードでき、ソースコードは
[こちら](https://github.com/ngpaladi/simple-gtk-tools)にあります。元のライセンスが引き
続き適用されます。

`ButtonBox()` はターミナルにいくつかエラーメッセージを出力します。それはプログラムの
せいではなく、RenkuOS の GTK 実装のせいです。このユーティリティーを呼んだ後で画面を
再描画してください。

## Rain()

ターミナルのスクリーンセーバーです。

**使用法**: `Rain()`

q を押すとスクリーンセーバーを終了します。
 
Rain は同梱の `stdlib_rain` ユーティリティーを使います。元のソースコードは
[こちら](https://github.com/nkleemann/ascii-rain)にあります。
プログラムを配布する場合は、この実行ファイルも一緒に配布する必要があります。

## Suck()

Suck は画面のすべてを中央へ「吸い込む」ことで、楽しい方法でターミナルの画面をクリア
します。CLS コマンドの代替です。

Suck は同梱の `stdlib_suck` ユーティリティーを使います。元のソースコードは
[こちら](http://mama.indstate.edu/users/ice/progs.html)にあります。
プログラムを配布する場合は、この実行ファイルも一緒に配布する必要があります。

**使用法**: `Suck()`


---------------------------------------------------------------

[インデックスに戻る](../index.html)

