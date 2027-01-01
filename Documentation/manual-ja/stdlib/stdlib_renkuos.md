# RenkuOS 関連のサブルーチン

**RenkuOS の既定のインストールに同梱されているユーティリティーを使います。**

これは RenkuOS のリリース間で異なり、ルーチンがその動きに合わせて
`stdlib_renkuos` と `stdlib_repo` の間を移動することがあるので注意してください。
さらに、このライブラリーと `stdlib_core` には重なりがあります。これらのルーチンは
より GUI 関連で RenkuOS 固有で、`stdlib_core` はよりシステム関連です。それでも状況は
流動的で、RenkuBASIC の開発の初期段階ではルーチンがこれらのライブラリー間を移動する
ことがあります。

このライブラリーを使うには、コードの早い段階で次のコマンドを書きます:  
`import stdlib_core`  
`import stdlib_renkuos`

------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](../index.html)

---------------------------------------------------------------
DOCU ## 属性

### AddAttr()

ファイルに拡張属性を追加します。

文字列属性にのみ対応します。他の種類の属性を追加したい場合は、このルーチンから独自の
サブルーチンを改造する必要があります。

**使用法**: `AddAttr (attr$,value$, file$)`

### ListAttr$()

ファイルのすべての属性を LF で区切った 1 つの文字列で取得します。

**使用法**: `ListAttr$(File$)`

### RmAttr()

ファイルから拡張属性を削除します。

文字列属性にのみ対応します。他の種類の属性を削除したい場合は、このルーチンから独自の
サブルーチンを改造する必要があります。

**使用法**: `RmAttr (attr$, file$)`

## BePDF

### OpenBePDF()、OPENBEPDF()、openbepdf()

この関数は非推奨です
組み込みコマンド PDF を代わりに使ってください

### OpenBePDFWithFile(a$)

この関数は非推奨です
組み込みコマンド PDF を代わりに使ってください

## Depot

RenkuOS のパッケージシステムに、グラフィカルアプリケーションとコマンドラインユー
ティリティーの両方を介してアクセスします。

### InstallPackage()

特定のパッケージをすべての依存関係と一緒にインストールします。

**使用法**: `InstallPackage(pkgname$)`

### OpenRenkuOSDepot()

RenkuOSDepot グラフィカルアプリケーションを開きます。

**使用法**: `OpenRenkuOSDepot()`


### OpenSoftwareUpdater()

SoftwareUpdater グラフィカルアプリケーションを開きます。

**使用法**: `OpenSoftwareUpdater()`

### UpdatePackages()

システム全体をグラフィカルでなく更新します。

**使用法**: UpdatePackages()

## Desklink

### DesklinkAdd()

プログラムまたはファイルへのリンクを Deskbar トレイに一時的に追加します。

リンクはコンピューターを再起動するか、`DesklinkRemove()` で削除するまで Deskbar トレイ
に残ります。

**使用法**: `DesklinkAdd(filename$")`

- `filename$`: Deskbar に置きたいファイルまたはプログラムへの完全なパス

**例**: `DesklinkAdd ("/boot/home/Nextcloud/RenkuBASIC/documentation/packages/RenkuBASIC/TODO")`

### DesklinkRemove()

Deskbar トレイの項目を削除します。

**使用法**: DesklinkRemove(text$)

これは項目名が `text$` に対応する Deskbar トレイの項目を削除します。ここには完全な
パス名を指定しないでください。

上の例を使う場合、  
`DesklinkAdd ("/boot/home/Nextcloud/RenkuBASIC/documentation/packages/RenkuBASIC/TODO")`  
このエントリーは次のように削除できます:  
`DesklinkRemove("TODO")`

現在のエントリーの一覧を見るには、ターミナルで `desklink --list` を実行してください。

## Expander

## OpenExpander()

この関数は非推奨です
組み込みコマンド EXPANDER を代わりに使ってください

## OpenExpanderWithFile(a$)

この関数は非推奨です
組み込みコマンド EXPANDER を代わりに使ってください

## Icon-O-Matic

### OpenIconOMatic()

Icon-O-Matic ベクター描画プログラムを開きます。

### OpenIconOMaticWithFile(a$)

Icon-O-Matic ベクター描画プログラムをファイルを読み込んで開きます。

## Nano

## OpenNano()

この関数は非推奨です
組み込みコマンド NANO を代わりに使ってください

## OpenNanoNewTerm()

この関数は非推奨です
組み込みコマンド NANO を代わりに使ってください

## OpenNanoWithFile(a$)

この関数は非推奨です
組み込みコマンド NANO を代わりに使ってください

## OpenNanoNewTermWithFile(a$)

この関数は非推奨です
組み込みコマンド NANO を代わりに使ってください

## Notify()

この関数は非推奨です
組み込みコマンド NOTIFY を代わりに使ってください

## Pe

### OpenPe()

この関数は非推奨です
組み込みコマンド LPE を代わりに使ってください

### OpenPeWithFile(a$)

この関数は非推奨です
組み込みコマンド LPE を代わりに使ってください

## PlayAudio

### PlayAudio()

MediaPlayer が扱える任意の音声ファイルを再生します。

終わるまでプログラムをフリーズさせます。

**使用法**: PlayAudio (File$)

### PlayAudioAnd()

MediaPlayer が扱える任意の音声ファイルを再生しますが、別プロセスで行うので、プログラ
ムの残りは続行します。

プログラムの小さなビープ音に最適です。

**使用法**: PlayAudioAnd (File$)

## ScreenBlanker()

この関数は非推奨です
組み込みコマンド SCREENBLANKER を代わりに使ってください

## Screenshot

スクリーンショットを扱うルーチンです。

## ScreenshotToClipboard()

この関数は非推奨です
組み込みコマンド SCREENSHOT を代わりに使ってください

## ScreenshotToDisk()

この関数は非推奨です
組み込みコマンド SCREENSHOT を代わりに使ってください

## SetVolume()

システムの音量を調整またはミュートします。

**使用法**: `SetVolume(vol$)`

vol$ は次のいずれかです

- `m`: ミュート
- `u`: ミュート解除
- `t`: ミュートの切り替え
- `i`: 3 dB 上げる
- `d`: 3 dB 下げる

**例:** `SetVolume ("m")`

## StyledEdit

### OpenStyledEdit()

この関数は非推奨です
組み込みコマンド STYLEDEDIT を代わりに使ってください

### OpenStyledEditWithFile(f$)

この関数は非推奨です
組み込みコマンド STYLEDEDIT を代わりに使ってください


---------------------------------------------------------------

[インデックスに戻る](../index.html)

