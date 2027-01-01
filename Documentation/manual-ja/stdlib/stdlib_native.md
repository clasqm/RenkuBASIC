# RenkuBASIC ネイティブサブルーチン

**雑多な BASIC ルーチンを使います**

これらのサブルーチンは BASIC で書かれており、いくつかの場合を除いて外部ユーティリティー
を必要としません。必要なのは `ncurses` の一部である `tput`（RenkuOS には既定でインス
トールされています）と、いくつかの一般的な GNU ユーティリティーです。

このライブラリーを使うには、コードの早い段階で次のコマンドを書きます:  
`import stdlib_core`  
`import stdlib_native`

--------------------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](../index.html)

---------------------------------------------------------------
## ArraySort()
1 次元の数値配列を並べ替えます。

**使用法**: `ArraySort(a())`

a() = ArraySort(a()) は試さないでください、動きません。  
配列はグローバルにしてください。ローカル配列では一貫しない結果が出ました。

## ArraySort$()
1 次元の文字列配列を並べ替えます（大文字と小文字を区別しません）。

**使用法**: `ArraySort$(a$())`

a$() = ArraySort$(a$()) は試さないでください、動きません。  
配列はグローバルにしてください。ローカル配列では一貫しない結果が出ました。

## BoxHat (Kolumn, Row, Label$)

RenkuOS のタイトルタブに似た `box` の上に「帽子」を（通常は）描きます。RenkuOS 自身の
タブと調和させるため、常に黄色地に黒になります。

このルーチンはこのライブラリーのネイティブな "box" コマンドにすでに組み込まれてい
ますが、独自の構成のために利用できます。

**使用法**: `BoxHat (Kolumn, Row, Label$)`  
- *Row*: boxhat を上から始める位置。1 から数えます  
- *Kolumn*: boxhat を左から始める位置。1 から数えます  
- *Label$*: 印刷するテキスト  

## Capitalize$()

文字列の各単語の最初の文字を、まず全体を小文字に変換してから大文字にします。

Matthew R. Usner による QBASIC ルーチンを改編・採用しました。

**使用法:** Capitalize$(Orig$)

**例**

```
import stdlib_native
print Capitalize$("this is a CLEAR case of capitalization")
```

`Capitalise$()` も受け付けますが、CamelCase のときだけです。

## ColorSelector()

ネイティブの色選択ボックスを表示します。

Kdialog や Shanty などの色選択画面と違い、このネイティブの色選択画面は `RenkuBASIC`
が扱える色だけを扱います。黒地に黒文字のような意味のない組み合わせは受け入れられ
ません。

ルーチンはコードを出力し、それを `PrintInColor()` か `PrintAtInColor()` に渡せます。

**使用法:** `a = ColorSelector()`

**返す値:** 他のルーチンが解析できる数値変数

**例**

```
import stdlib_core: import stdlib_native
clear screen
a = ColorSelector()
b$ = LoremIpsum$()
clear screen
PrintInColor(a, b$) 
PrintAtInColor(0,10, 32, b$) 
inkey$
```

![](imgs/native_color_selector.png)

コードがすでにわかっている場合、またはユーザーが選択した場合は、ルーチンに渡して
セレクターを省略できます:

`a = ColorSelector(32)`

その場合、0 を渡すと再びセレクターが開きます。

`ColourSelector()` も使えますが、CamelCase のときだけです。

## CountIn()

文字列 `String$` の中に部分文字列 `LookFor$` が見つかる回数を返します。

**使用法:** CountIn(Search$, LookFor$, ignorecase)

`ignorecase`: 大文字と小文字を区別しない検索なら 1、区別するなら 0（または省略）。

**例**

```
import stdlib_native
print CountIn("AbracadabraABRACADABRA", "ra") // case-sensitive
print CountIn("AbracadabraABRACADABRA", "ra",1) // case-insensitive
```

Matthew R. Usner による QuickBASIC ルーチンを改編・採用しました。

## Dissolve()

画面クリーナーの代替です。

**使用法:** Dissolve(waitfor)

* `waitfor`: 減速の係数で、1 万分の 1 秒単位。最小値 1、既定 5。

**例:**

```
import stdlib_core: import stdlib_native: clear screen
for f = 1 to 5: LoremIpsum(): next f: wait 2
Dissolve(4): inkey$: exit
```
Matthew R. Usner による QuickBASIC ルーチンに着想を得ましたが、彼のコードはほとんど
残っていません。

## HollowBox ()

RenkuOS 風のかたちの枠だけのボックスを画面に描きます。

**使用法**: `HollowBox (Kolumn, Row, Width, Height, BoxColor$, Bordercolor$, Label$)`
- *Row*: ボックスを上から始める位置。1 から数えます。黄色いタブのスペースを空けてください。
- *Kolumn*: ボックスを左から始める位置。1 から数えます
- *Width*: ボックスの幅。ターミナルの右端を越えて書かないよう TerminalWidth を使ってください
- *Height*: ボックスの高さ。ターミナルの下端を越えて書かないよう TerminalHeigh を使ってください
- *BoxColor$*: ボックスの色
- *BorderColor$*: 枠の色。使える色は "black"、"blue"、"green"、"cyan"、"red"、"magenta"、"white"、"reverse" です。
- *Label$*: 黄色いタブのラベル。タブが不要なら空文字列にしてください。

例:

```
#!  renkubasic
clear screen:import stdlib_native
SolidBox (5,5,50,8,"whi", "An example"): inkey$
HollowBox (25, 12, 40,10,"blue", "red", "Another example") : inkey$
```
![](imgs/native_hollowbox.png)

## InfoBox()

情報テキストを持つボックスを表示します。

テキストは常に 45 列に折り返され、ターミナルの中央に置かれます。ウィジェットは内容に
応じて縦にサイズ変更されますが、ユーザーのターミナルは 80x25 しかないかもしれません。
使えるのは約 900 文字です。「戦争と平和」を入れないでください。

**使用法**: `InfoBox(text$, label$)`

- `texts$`: 書式設定するテキスト
- `label$`: ウィジェットのタイトルタブのラベル。タブが不要なら空文字列にしてください。

**例:**

```
import stdlib_native: clear screen
a$ = "Lorem ipsum dolor sit amet, consectetur adipiscing elit, sed do eiusmod tempor incididunt ut labore et dolore magna aliqua. Ut enim ad minim veniam, quis nostrud exercitation ullamco laboris nisi ut aliquip ex ea commodo consequat. Duis aute irure dolor in reprehenderit in voluptate velit esse cillum dolore eu fugiat nulla pariatur. Excepteur sint occaecat cupidatat non proident, sunt in culpa qui officia deserunt mollit anim id est laborum."
InfoBox(a$, "Lorem Ipsummmmm...")
inkey$ : exit
```

![](imgs/native_infobox.png)

## InvertString$()

"12345" は "54321" を返します

Matthew R. Usner による QuickBASIC ルーチンを改編・採用しました。

**使用法**: `a$ = InvertString$(StringToInvert$)`

**例**: `clear screen: print InvertString$ ("abcdefghijklmnopqrstuvwxyz")`

## PrintAtInColor()

指定した場所に指定した色で文字列を印刷します。

このルーチンは `ColorSelector()` から得た色コードを使うか、ここで手動でコードを渡せ
ます。

**使用法:** PrintAtInColor(x,y, code, text$)

**例:** `ColorSelector()` を参照してください

`PrintAtInColour()` も使えますが、CamelCase のときだけです。

## PrintCentered()

カーソルの現在の縦位置で、画面の左右中央に文字列を印刷します。

カーソルが現在左マージンにあることを前提にしています。

行全体が上書きされることに注意してください。

**使用法:** `PrintCentered(astring$, revprint)`

* `revprint`: 通常印刷なら 0（または省略）、反転印刷なら 1

`revprint` にそれ以外のコードを渡すと、`ColorSelector()` から得た色コードとして解釈
されます。

`PrintCentred()` も受け付けますが、CamelCase のときだけです。

**例**

```
clear screen: import stdlib_native
PrintCentered("Abracadabra ABRACADABRA",0)
PrintCentered("Abracadabra ABRACADABRA",1)
PrintCentred("Abracadabra ABRACADABRA",32)

```

![](imgs/native_printcentered.png)

## PrintInColor()

現在のカーソル位置に指定した色で文字列を印刷します。

このルーチンは `ColorSelector()` から得た色コードを使うか、ここで手動でコードを渡せ
ます。

**使用法:** PrintInColor(code, text$)

**例:** `ColorSelector()` を参照してください

`PrintInColour()` も使えますが、CamelCase のときだけです。

## PrintRight()

カーソルの現在の縦位置で、画面の右寄せに文字列を印刷します。

カーソルが現在左マージンにあることを前提にしています。

行全体が上書きされることに注意してください。

**使用法:** `PrintRight(thestring$, revprint)`

* `revprint`: 通常印刷なら 0（または省略）、反転印刷なら 1

`revprint` にそれ以外のコードを渡すと、`ColorSelector()` から得た色コードとして解釈
されます。

**例**

```
clear screen: import stdlib_native
PrintRight("Abracadabra ABRACADABRA",0)
PrintRight("Abracadabra ABRACADABRA",1)
PrintRight("Abracadabra ABRACADABRA",32)

```

![](imgs/native_printright.png)

## Reverse$()

文字列を逆にします。

ABCDE は EDCBA を返します

**使用法:** a$ = Reverse$(Text$)

**例**

```
import stdlib_native
print Reverse$("this is a CLEAR case of reversion")
```

Matthew R. Usner による QuickBASIC ルーチンを改編・採用しました。

## RotateLeft$()

"1234567890" は "2345678901" を返します

Matthew R. Usner による QuickBASIC ルーチンを改編・採用しました。

**使用法**: a$ = RotateLeft$(text$)

## RotateRight()

"1234567890" は "0123456789" を返します

Matthew R. Usner による QuickBASIC ルーチンを改編・採用しました。

**使用法**: a$ = RotateRight$(text$)

## SolidBox()

RenkuOS 風の塗りつぶしたボックスを画面に描きます。

**使用法**: `SolidBox (Kolumn, Row, Width, Height, BoxColor$, Label$)`

- *Row*: ボックスを上から始める位置。1 から数えます。黄色いタブのスペースを空けてください。
- *Kolumn*: ボックスを左から始める位置。1 から数えます
- *Width*: ボックスの幅。ターミナルの右端を越えて書かないよう TerminalWidth を使ってください
- *Height*: ボックスの高さ。ターミナルの下端を越えて書かないよう TerminalHeight を使ってください
- *BorderColor$*: 枠の色。使える色は "black"、"blue"、"green"、"cyan"、"red"、"magenta"、"white"、"reverse" です。
- *Label$*: 黄色いタブのラベル。タブが不要なら空文字列にしてください。

ターミナルが 80x25 より小さいと失敗します。申し訳ありませんが、ここでは妥当な寸法を
前提にしなければなりません。ターミナルのサイズを変更するようユーザーに知らせる
アラートを出すとよいかもしれません。

例:

```
#!  renkubasic
clear screen:import stdlib_native
SolidBox (5,5,50,8,"whi", "An example"): inkey$
```
![](imgs/native_solidbox.png)

## ShadowBox()

帽子のない枠だけのボックスを反転色で作り、「影」を作るのに使います。

私は通常のボックスの 1 セル下、2 セル右から影を描くのが好きですが、試して自分に合う
方法を見つけてください。

明るい背景で最もよく見えます。

**使用法**: `ShadowBox(Kolumn, Row, Width, Height)`

**例**

```
#!  renkubasic
import stdlib_native: clear screen
ShadowBox (7,6,50,8)
SolidBox (5,5,50,8,"cyan", "An example"): inkey$
```

![](imgs/native_shadowbox.png)

## SlideL2RBottom()

左下から始めて左から右へテキストをスライドさせます。

**使用法:** `SlideL2RBottom(text$, inverse, delay)`

`text$`: スライドさせるテキスト
`inverse`: 通常のテキストなら 0、反転色なら 1
`delay`: 文字間の遅延。既定: 0.1 秒

**注意**: このルーチンはテキスト行が上にスクロールするのを防ぐため、最も右下のセル
まではスライドしません。

## SlideL2RTop()
左上から始めて左から右へテキストをスライドさせます。
## TeleType()

テキストをゆっくり表示します。

現在のカーソル位置から 1 文字ずつテキストを印刷します。各文字の間の遅延はミリ秒
（1000 分の 1 秒、遅延 1000 = 1 秒）で測ります。0 以下の値が指定された場合、遅延は
50/1000 秒になります。SUB の間にキーが押された場合、文字列の残りは遅延なしで印刷され
ます。

**使用法**: TeleType(Text$, Delay)

+ `Text$`: 表示するテキスト
+ `Delay`: ミリ秒単位の遅延（既定 50）


**例** 

```
import stdlib_core: import stdlib_native: clear screen
a$ = LoremIpsum$()
TeleType(a$, 200)
TeleTypePlus(a$, 200)
inkey$
```
Matthew R. Usner による QuickBASIC ルーチンを改編・採用しました。

## TeleTypePlus()

テキストをゆっくり表示します。

上の TeleType と同じですが、スペースと句読点に余分な待ちを追加して、反対側で人間が入力
しているという錯覚を強めます。微妙な違いです。

## TextBox()

テキストファイルを表示します。

このコマンドは `less` を使ってテキストファイルを表示し、`more` を代替とします。

ライブラリー `stdlib_files` が読み込まれている必要があります。

**使用法:** `TextBox(filename$)`

**例**

```
import stdlib_core: import stdlib_native: import stdlib_files: clear screen
TextBox("/boot/home/Nextcloud/RenkuBASIC/data/RenkuBASIC/libs/stdlib_native.yab")
```

## TextInputBottom$()

ターミナルの下端に、ユーザーが応答を入力できるウィジェットを作ります。

**使用法**: a$ = TextInputBottom$(text$, label$)

- `text$`: ウィジェットに印刷するテキストまたは質問
- `label$`: 黄色いタブのラベル。タブが不要なら空文字列にしてください。

**例**

```
import stdlib_native: clear screen
b$ = "The routines in this library try to provide homegrown equivalents to the shanty or hdialog ones. "
b$ = b$ + "You just suply the prompt and the dialog is created for you. "
b$ = b$ + "How does this way of getting a line of text stack up to Shanty or hdialog?"
a$ = TextInputBottom$(b$, "The question is ...")
print at (0,0) a$
inkey$:exit
```

![](imgs/native_textinputbottom.png)

## TextInputTop$()

ターミナルの上端に、ユーザーが応答を入力できるウィジェットを作ります。

**使用法:** a$ = TextInputTop$(text$)

- `text$`: ウィジェットに印刷するテキストまたは質問

このウィジェットは黄色いラベルを持ちません。試しましたが、ばかげて見えました。

**例**

```
import stdlib_native: clear screen
b$ = "The routines in this library try to provide homegrown equivalents to the shanty or hdialog ones. "
b$ = b$ + "You just suply the prompt and the dialog is created for you. "
b$ = b$ + "How does this way of getting a line of text stack up to Shanty or hdialog?"
a$ = TextInputTop$(b$)
print at (0,20) a$;
inkey$:exit

```

![](imgs/native_textinputtop.png)

## TodaysDate$()

現在の日付を、より人間に親しみやすい形式で示します。

申し訳ありませんが、これは英語でしか動きません。翻訳を送ってくれるならお願いします。

**使用法**: `TodaysDate$(form)`

`form` が 0（または省略）の場合、結果は英数字混在の形式になります。おそらく何か名前が
あるのでしょう。

```
print TodaysDate$(0)

Sunday, the 3rd of August, 2025
```

`form` に別の値が与えられた場合、日付は完全に単語に変換されます。少し遅くなるかも
しれません。

```
Print TodaysDate$(1)

Sunday, the third of August, 2025
```

## TriggerStrip()

ターミナルの下端に、最大 4 つの「ボタン」を持つ 1 行のストリップを置きます。

その上に説明付きの省略可能な 2 番目のストリップも置けます。

**使用法:** `TriggerStrip(instructions$, trigger1$, trigger2$, trigger3$, trigger4$)`

- `instructions$`: あれば、ボタンの上に簡潔な説明を持つ 2 番目のストリップを作るのに使われます。
- `trigger1$` から `trigger4$`: 「ボタン」のテキスト。4 つすべてが必要ない場合、たとえば
  OK ボタンが 1 つだけなら、残りを空文字列にします（後ろから埋めずに）。

**例**

`TriggerStrip()` は単独で使えます

```
import stdlib_native: clear screen
TriggerStrip("How likely are you to use this widget?", "Certain", "Probably", "Possibly", "")
inkey$
```

![](imgs/native_triggerstrip.png)

または `InfoBox` と組み合わせて使えます

```
import stdlib_native: clear screen
abouttstrip$ = "The TriggerStrip routine puts a one-line strip at the bottom of the Terminal, "
abouttstrip$ = abouttstrip$ + "with up to four 'buttons'. It can also have "
abouttstrip$ = abouttstrip$ + "an optional second strip above it with instructions. "
abouttstrip$ = abouttstrip$ + "How likely are you to use this widget?"
InfoBox(abouttstrip$, "About TriggerStrip$")
TriggerStrip("", "Certain", "Probably", "Possibly", "Unlikely")
inkey$
```

![](imgs/native_triggerstripinfobox.png)



---------------------------------------------------------------

[インデックスに戻る](../index.html)

