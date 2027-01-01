# kdialog 関連のサブルーチン

**さまざまなグラフィカルウィジェットを表示し、ユーザーから情報を取得します。**

これらのサブルーチンは *kdialog* ユーティリティーを必要とします。これは RenkuOS の
既定のインストールには含まれず、KDE アプリケーションの設定に応じて
`pkgman install kdialog` または `pkgman install kdialog_kf6` コマンドでインストール
するか、アプリケーションの `.PackageInfo.` に依存関係として設定する必要があります。
サブルーチンは *kdialog* の利用可否を確認しません。

KDE のダイアログはすべてのワークスペースに表示されます。この動作が気に入らない場合は、
他のライブラリーを試してください。


このライブラリーを使うには、コードの早い段階で次のコマンドを書きます:  
`import stdlib_kdialog`

---------------------------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](../index.html)

---------------------------------------------------------------

## KdlgErrorBox()

STOP アイコン付きの基本的な kdialog メッセージボックスです。

**使用法**: `KdlgErrorBox(Title$, Text$)`
- Title$ はウィジェットのタブに印刷されます。空文字列でもかまいません。
- Text$ はウィジェットの本体に印刷されます

何も返しません。

**例**: `KdlgErrorBox("Test1", "This is a test of the kdialog\nerror function in RenkuBASIC.")`

![](imgs/kdialog_errorbox.png)

## KdlgImgBox()

画像ファイルをウィジェットに表示します。

**使用法**: `KdlgImgBox (Title$, Picture$)`

- Title$ はウィジェットのタブに印刷されます。空文字列でもかまいません。
- Picture$ はウィジェットの本体に印刷されます。完全なパス名を指定する必要があり
  ます。拡張子も必要です。PNG と JPG でテストしました。これは KDE の画像変換で、
  RenkuOS のネイティブなものではないことに注意してください。奇妙な画像形式を
  使わないでください。

画像は表示する前にサイズを変更してください。これは単に画像をピクセル単位で表示する
だけの単純なルーチンです。

何も返しません。

**例**: KdlgImgBox ("This is a test", "/boot/home/Desktop/Documents/Images/CAM_1528.png")

![](imgs/kdialog_imgbox.png)

## KdlgMsgBox()

INFO アイコン付きの基本的な kdialog メッセージボックスです。

使用法: `KdlgMsgBox(Title$, Text$)`
- Title$ はウィジェットのタブに印刷されます。空文字列でもかまいません。
- Text$ はウィジェットの本体に印刷されます

何も返しません。

**例**: `KdlgMsgBox("Test1", "This is a test of the kdialog\nmsgbox function in RenkuBASIC.")`

## KdlgNotify()

画面の左上に一時的なメッセージボックスを、一定時間またはクリックされるまで表示し
ます。

**使用法**: `KdlgNotify (Text$, duration)`

- `Text$` - ウィジェットの本体に印刷されます
- `duration` - ウィジェットが表示され続ける秒数。0 ならクリックされるまで画面に残り
  ます。

**例 1**: `KdlgNotify("This is a test", 5)`  
**例 2**: `KdlgNotify("This is a test", 0)`

## KdlgSorrryBox()

WARNING アイコン付きの基本的な kdialog メッセージボックスです。

使用法: `KdlgSorrryBox(Title$, Text$)`
- Title$ はウィジェットのタブに印刷されます。空文字列でもかまいません。
- Text$ はウィジェットの本体に印刷されます

何も返しません。

**例**: `KdlgSorrryBox("Test1", "This is a test of the kdialog\nsorrry function in RenkuBASIC.")`

## KdlgTextBox()

テキストファイルをウィジェットに表示します。

**使用法**: `KdlgTextBox (Title$, Textfile$)`

- **Title$** - ウィジェットのタブに印刷されます。空文字列でもかまいません。
- **Textfile$** - ウィジェットに印刷されるファイル

**例**: `KdlgTextBox ("Programming Inception", "stdlib_kdialog.yab"))`

![](imgs/kdialog_textbox.png)

## KdlgWarningYesNo()

質問と「はい」「いいえ」ボタンを持つウィジェットを表示します。KdlgYesNo() と同じで
すが、アイコンが異なります。

**使用法:** `KdlgWarningYesNo(text$, title$, yes$, no$)`

- `text$`: ウィジェットに印刷される実際の質問。必須
- `title$`: タイトルタブに印刷されるテキスト（既定: Kdialog）
- `yes$`: 「はい」ボタンのテキスト（既定: Yes）
- `no$`: 「いいえ」ボタンのテキスト（既定: No）

**返す値:** はいなら 1、いいえなら 0

## KdlgYesNo()

質問と「はい」「いいえ」ボタンを持つウィジェットを表示します。

**使用法:** `KdlgYesNo(text$, title$, yes$, no$)`

- `text$`: ウィジェットに印刷される実際の質問。必須
- `title$`: タイトルタブに印刷されるテキスト（既定: Kdialog）
- `yes$`: 「はい」ボタンのテキスト（既定: Yes）
- `no$`: 「いいえ」ボタンのテキスト（既定: No）

**返す値:** はいなら 1、いいえなら 0

**例**

```
import stdlib_core: import stdlib_kdialog: clear screen
if KdlgYesNo("Do you speak English?", "", "", "") then
    Print "All right!"
else
    Print "Oh well, let's try the next one on the list."
endif
```

![](imgs/kdialog_yesno.png)

しかし英語を話さない人はどう答えるでしょうか。もう少しユーザーフレンドリー（で楽しく）
してみましょう。

```
import stdlib_core: import stdlib_kdialog: clear screen
if KdlgYesNo("Do you speak English?", "Language check", "Of Course!!", "?????") then
    Print "All right!"
else
    Print "Oh well, let's try the next one on the list."
endif
```

![](imgs/kdialog_yesno1.png)


---------------------------------------------------------------

[インデックスに戻る](../index.html)

