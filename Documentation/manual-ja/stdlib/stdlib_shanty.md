# shanty 関連のサブルーチン

**さまざまなグラフィカルウィジェットを表示し、ユーザーから情報を取得します。**

これらのサブルーチンは *shanty* ユーティリティーを必要とします。これは RenkuOS の既定
のインストールには含まれず、`pkgman install shanty` コマンドでインストールするか、
アプリケーションの `.PackageInfo.` に依存関係として設定する必要があります。
これらのルーチンは *shanty* の利用可否を確認しません。

このライブラリーを使うには、コードの早い段階で次のコマンドを書きます:

`import stdlib_shanty`

---------------------------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](../index.html)

---------------------------------------------------------------

## ShantyCalendar$()
カレンダーウィジェットから日付を選びます。

**使用法**: `a$ = ShantyCalendar$(Title$,Text$, year$, month$, day$)`

- `Title$`: タイトルバーに表示するテキスト
- `Text$`: ウィジェットに表示するテキスト
- `year$`: 既定の年。例: "1960"
- `month$`: 既定の月。例: "2" または "02"
- `day$`: 既定の日。例: "11"

これらはすべて空文字列にできます。その場合は組み込みの既定値が使われます。開始日は
既定で今日です。

選ばれた日付をアメリカ形式の MM/DD/YY で返します。  
`--date-format` は壊れているようです。

**例**

```
#!  renkubasic
import stdlib_shanty: clear screen
print ShantyCalendar$ ("Date selector", "Pick a date", "1960", "2", "11")
```

![](imgs/shanty_date.png)

## ShantyColor$()

色選択画面を表示します。

**使用法**: `a$ = ShantyColor$(Title$)`

- `Title$`: タイトルバーに表示するテキスト（空文字列でも可）

選ばれた色コードを 16 進文字列で返します。

**例**: `Print ShantyColor$("Pick a colour")`

## ShantyError()

"Error" アイコンと 1 つのボタンを持つダイアログボックスを作ります。

**使用法**: `ShantyError (Text$)`

- Text$: ダイアログに表示するテキスト

**例**: `ShantyError ("This is an example of a Shanty error box\nNote how we can break it up with a LF")`

![](imgs/shanty_error.png)

## ShantyInfo()

"info" アイコンと 1 つのボタンを持つダイアログボックスを作ります。

**使用法**: `ShantyInfo (Text$)`

- Text$: ダイアログに表示するテキスト

**例**: `ShantyInfo ("This is an example of a Shanty info box\nNote how we can break it up with a LF")`

![](imgs/shanty_info.png)

## ShantyNotify()

左下角に通知を表示します。

**SHANTY が修正されるまでこれを使わないでください**

ちなみに Boxer では問題なく動きます。

**使用法**: `ShantyNotify(Title$, Text$)`

DOCU - `Title$`: タイトルバーに表示するテキスト
DOCU - `Text$`: ウィジェットに表示するテキスト

## ShantyOpenFile$()

Shanty のファイルパネルをファイルを開くモードで開きます。選択できる項目は 1 つだけ
です。

**使用法**: `a$ = ShantyOpenFile$(Title$)`

- `Title$` - タイトルタブに印刷するテキスト。

**返す値**: 選ばれたファイルの名前を文字列で返します

**例**:

```
#!  renkubasic
import stdlib_shanty:clear screen
FTitle$ = "Pick a file"
print ShantyOpenFile$(FTitle$)
```

![](imgs/shanty_openfile.png)

## ShantyOpenFolder$()

Shanty のファイルパネルをディレクトリーを開くモードで開きます。選択できる項目は 1 つ
だけです。

**使用法**: `a$ = ShantyOpenFolder$(Title$)`

- `Title$` - タイトルタブに印刷するテキスト。

**返す値**: 選ばれたディレクトリーの名前を文字列で返します

**例**:

```
#!  renkubasic
import stdlib_shanty:clear screen
DTitle$ = "Pick a folder"
print ShantyOpenFolder$(DTitle$)
```

![](imgs/shanty_openfolder.png)

## ShantyQuestion()

2 つのボタンを持つメッセージダイアログを表示します。

**使用法**: `a= ShantyQuestion(text$, yes$, no$)`

- `text$`: 表示するテキスト
- `yes$`: 「はい」/OK ボタンのテキスト（既定: Yes）
- `no$`: 「いいえ」/キャンセルボタンのテキスト（既定: No）

**返す値**: はいなら 1、いいえなら 0

**例:** 

```
import stdlib_shanty: clear screen
print ShantyQuestion("Is this a question?", "Yes", "No")
```
![](imgs/shanty_question.png)

## ShantySaveFile$()

Shanty のファイルパネルをファイルを保存するモードで開きます。選択できる項目は 1 つ
だけです。

**使用法**: `a$ = ShantySaveFile$(Title$, DefName$)`

- `Title$` - タイトルタブに印刷するテキスト。
- `DefName$` - 最初に入力される既定のファイル名。

**返す値**: 選ばれたファイルの名前を文字列で返します

**例**:

```
#!  renkubasic
import stdlib_shanty:clear screen
FTitle$ = "Save a file"
print ShantySaveFile$(FTitle$, "test.txt")
```

![](imgs/shanty_savefile.png)

## ShantySaveFolder$()

Shanty のファイルパネルをディレクトリーを保存するモードで開きます。選択できる項目は
1 つだけです。

**使用法**: `a$ = ShantySaveFolder$(Title$, DefName$)`

- `Title$` - タイトルタブに印刷するテキスト。
- `DefName$` - 最初に入力される既定のファイル名。

**返す値**: 選ばれたディレクトリーの名前を文字列で返します

**例**:

```
#!  renkubasic
import stdlib_shanty:clear screen
DTitle$ = "Create a folder"
print ShantySaveFolder$(DTitle$, "testing")
```

![](imgs/shanty_savefolder.png)

## ShantyScale10()

0 から 10 までのスライドスケールを持つウィジェットを表示します。

**使用法**: a= ShantyScale10(text$)

- `text$`: ウィジェットに表示するテキスト（既定: Adjust the scale value）

**返す値**: 選ばれた値を数値変数で返します

注意: キャンセルを押すと 0 が返ります

## ShantyScale100()

0 から 100 までのスライドスケールを持つウィジェットを表示します。

**使用法**: a= ShantyScale100(text$)

**返す値**: 選ばれた値を数値変数で返します

- `text$`: ウィジェットに表示するテキスト（既定: Adjust the scale value）

注意: キャンセルを押すと 0 が返ります

## ShantyTextInfo()

テキストファイルを表示します。編集可能ではなく、ヘルプファイルなどの表示用です。

**使用法**: `ShantyTextInfo(FileName$, Title$)`

- `FileName$`: 表示するファイル
- `Title$`: タイトルバーのテキスト

**例**

```
#!  renkubasic
import stdlib_shanty
ShantyTextInfo ("stdlib_shanty.yab", "An Example")
```

![](imgs/shanty_textinfo.png)

## ShantyTextInfo$()

テキストファイルを表示します。ShantyTextInfo() に似ていますが編集可能です。

**返す値**: 編集されたテキストを文字列で返します。

**使用法**: `a$ = ShantyTextInfo(FileName$, Title$)`

- `FileName$`: 編集するファイル
- `Title$`: タイトルバーのテキスト

## ShantyTextInput$()

ユーザーが 1 行のテキストを入力できるウィジェットを表示します。

**使用法**: `a$ = ShantyTextInput$(Title$, Text$, DefaultText$, hide)`

- `Title$`: タイトルバーに表示するテキスト
- `Text$`: ウィジェットに表示するテキスト
- `DefaultText$`: 入力欄に最初に表示するテキスト
- `Hide`: 入力したテキストを隠すなら 1、そうでなければ 0

これらはすべて空文字列にできます。その場合は組み込みの既定値が使われます。

**例 1**:

```
#!  renkubasic
import stdlib_shanty: clear screen
print ShantyTextInput$("Text Input Widget", "This is a test of the shanty text input box", "some text")
```

![](imgs/shanty_textinput1.png)

**例 2**:

```
#!  renkubasic
import stdlib_shanty: clear screen
print ShantyTextInput$("Text Input Widget", "Enter a password", "", 1)
```

![](imgs/shanty_textinput2.png)

## ShantyWarning()

"Warning" アイコンと 1 つのボタンを持つダイアログボックスを作ります。

**使用法**: `ShantyWarning (Text$)`

- Text$: ダイアログに表示するテキスト

**例**: `ShantyWarning ("This is an example of a Shanty warning box\nNote how we can break it up with a LF")`

![](imgs/shanty_warning.png)


---------------------------------------------------------------

[インデックスに戻る](../index.html)

