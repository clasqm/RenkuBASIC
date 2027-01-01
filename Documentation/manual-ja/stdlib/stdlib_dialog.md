# dialog 関連のサブルーチン

**さまざまなテキストベースのウィジェットを表示し、ユーザーから情報を取得します。**

これらのサブルーチンは *dialog* ユーティリティーを必要とします。これは RenkuOS の既定
のインストールには含まれず、`pkgman install dialog` コマンドでインストールするか、
アプリケーションの `.PackageInfo.` に依存関係として設定する必要があります。
サブルーチンは `dialog` の利用可否を確認しません。

残念ながら、RenkuOS 版の dialog には、ウィジェットを描いた直後に黒い線を作るバグがあり、
ときには余分な白い線も作ります。これを回避する唯一の方法はウィジェット全体をフルスク
リーンにすることですが、すべてのウィジェットで動くわけではありません。それでもよけれ
ば、`dialog` は最も速いウィジェットのセットです（`stdlib_native` のものを除きます）。
ウインク、ウインク。

`dialog` ウィジェットの色を変えたい場合は、独自の `dialogrc` ファイルを書く必要があり
ます。

dialog ウィジェットはマウスに対応しています。

`RenkuBASIC` のサブルーチンは大文字と小文字を区別しますが、このライブラリーは
NAMEOFSUBROUTINE、nameofsubroutine、NameOfSubroutine を受け付けます。後者の形式は
CamelCase として知られ、元のもので最も速くなります。他の 2 つは通常それに転送される
だけです。この状況はこの導入期間だけ続きます。`RenkuBASIC` 1.0 に達するころには
ライブラリーの最適化が優先され、CamelCase 形式だけが残ります。

このライブラリーを使うには、コードの早い段階で次のコマンドを書きます:  
`import stdlib_core`  
`import stdlib_dialog`

---------------------------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](../index.html)

---------------------------------------------------------------
## DialogClear()
画面を `dialog` の既定の色でクリアします。

これらのルーチンの多くにすでに含まれていますが、2 回やっても害はありません。

## DialogEditBox$()
ターミナル全体を使うテキスト閲覧・編集インターフェースを開きます。

編集されたテキスト（ユーザーが OK を押した）か、空文字列（ユーザーがキャンセルした）を
返します。

*使用法*: `a$ = DialogEditBox$(FileToEdit$, Title$, editable)`

- `FileToEdit$` はすでに存在する必要があり、なければエラーになります。
- `Title$` は空文字列でもかまいません
- editable : はいなら 1、いいえなら 0

**例**

```
#!  renkubasic
import stdlib_core: import stdlib_dialog: clear screen
a$ =  DialogEditBox$("testdialog.bas", "testing 1 2 3", 0)
```

![](imgs/dialog_editbox.png)

## DialogInfoBox()

メッセージを表示してすぐに終了します。

**使用法**: `DialogInfoBox(text$)`

**返す値**: なし

## DialogInputBox$()

メッセージと、応答を書く 1 行の領域を持ったボックスを表示します。

**使用法**: `a$ = DialogInputBox$(text$, ok$, cancel$)`

- `text$`: ウィジェットに書くテキスト
- `ok$`: OK ボタンのテキスト（既定 Ok）
- `cancel$`: Cancel ボタンのテキスト（既定 Cancel）

**例**

```
import stdlib_core: import stdlib_dialog: clear screen
print DialogInputBox$("Write a line of text here.")
```

![](imgs/dialog_inputbox.png)

## DialogMsgBox()

メッセージボックスを表示します。

**使用法**: `DialogMsgBox(text$, ok$)`

- `text$`: 質問
- `ok$`: OK ボタンのラベル（既定 "Yes"）

**例**

```
import stdlib_core: import stdlib_dialog: clear screen
DialogMsgBox("Help, I am being kept prisoner in a dialog factory!", "So what?")
```

![](imgs/dialog_msgbox.png)

## DialogPasswordBox$()

メッセージと、応答を隠して書く 1 行の領域を持ったボックスを表示します。

**使用法**: `a$ = DialogPasswordBox$(text$, ok$, cancel$)`

- `text$`: ウィジェットに書くテキスト
- `ok$`: OK ボタンのテキスト（既定 OK）
- `cancel$`: Cancel ボタンのテキスト（既定 Cancel）

**例**

```
import stdlib_core: import stdlib_dialog: clear screen
print DialogPasswordBox$("Type your password (will not be displayed):")
```

![](imgs/dialog_passwordbox.png)

## DialogTailBox()

ファイルの最後の 10 行を表示し、そのファイルへの変更を反映します。

このルーチンはテキストファイルの最後の 10 行をボックスに表示し、そのファイルの末尾に
行が追加されると変更を表示します。本質的に `tail -s` コマンドの `dialog` 版です。

プログラムがログファイルを管理したり、他の種類の内部進捗情報を生成したりする場合に役
立ちます。

RenkuBASIC には `dialog --tailboxbg` に相当するルーチンはありませんが、このコードから
作るのはそれほど難しくないはずです。

**使用法**: `DialogTailBox(filename$)`

**例**

```
import stdlib_core: import stdlib_dialog: clear screen
DialogTailBox("/boot/home/Desktop/readme.md")
```

![](imgs/dialog_tailbox.png)

## DialogTextBox()

テキストファイルの内容を持つボックスを表示します。

**使用法**: `DialogTextBox(filename$)`

**例**

```
import stdlib_core: import stdlib_dialog: clear screen
DialogTextBox("/boot/home/Nextcloud/RenkuBASIC/data/RenkuBASIC/libs/stdlib_native.yab")
```

![](imgs/dialog_textbox.png)

## DialogYesNo()

テキスト（通常は質問）と、はい・いいえで答える選択肢を持つダイアログを表示します。

**使用法**: `a = DialogYesNo(text$, yes$, no$)`

- `text$`: 質問
- `yes$`: はいボタンのラベル（既定 "Yes"）
- `no$`: いいえボタンのラベル（既定 "No"）

yes$ と no$ の最初の大文字がそれらのボタンのホットキーになるので、違う文字にして
ください。

**返す値**: はいなら 1、いいえなら 0

**例**:

```
#!  renkubasic
import stdlib_core: import stdlib_dialog: clear screen
print DialogYesNo("Will you help me escape from captivity in the dialog factory?", "Don't think so", "Yeah, OK")

```

![](imgs/dialog_yesno.png)


---------------------------------------------------------------

[インデックスに戻る](../index.html)

