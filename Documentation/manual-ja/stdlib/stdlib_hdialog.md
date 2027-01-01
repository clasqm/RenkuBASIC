# hdialog 関連のサブルーチン

**さまざまなグラフィカルウィジェットを表示し、ユーザーから情報を取得します。**

これらのサブルーチンは *hdialog* ユーティリティーを必要とします。これは RenkuOS の
既定のインストールには含まれず、`pkgman install hdialog` コマンドでインストールするか、
アプリケーションの `.PackageInfo.` に依存関係として設定する必要があります。
サブルーチンは *hdialog* の利用可否を確認しません。

このライブラリーでは、`hdialog` に最も適切な幅と高さを自動で決めさせます。ただし、
もっと細かく制御したい場合は、これらのサブルーチンを改造できます。

このライブラリーを使うには、コードの早い段階で次のコマンドを書きます:  
`import stdlib_core`  
`import stdlib_hdialog`

---------------------------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](../index.html)

---------------------------------------------------------------

## HD_Checkbox$()

選択肢付きのチェックボックスを表示します。

**使用法**: a$ = `HD_CheckBox$(tab, Msg$, Options$, Title$)`

- *tab:* 1 でタブを表示、0 でタブなし（モーダルの見た目だがモーダルの動作ではない）
- *Msg$:* ダイアログに表示したいメッセージ
- *Options$:* 与えられた選択肢の文字列で、そのうち 1 つを選ぶ必要があります。
                  単語 1 つ（スペースなし）がよく、アンダースコアや改行しないスペース
                  （Unicode U+00A0）を使えます。改行しないスペースも返るので、取り除く
                  準備をしてください。やはり 1 語の選択肢にしておくのが良いでしょう。
- *Title$:* タブがある場合にタブに印刷されるもの。空文字列でもかまいません。
                  タブなしのダイアログでは無視されます。

**返す値**: 選ばれた選択肢の文字列。複数選ばれた場合は LF で区切って返されます。

**例**:
```
import stdlib_core: import stdlib_hdialog
print HD_Checkbox$(1, "How good is RenkuBASIC?\nSelect one or more options", "Great! Good Okay Meh Terrible", "RenkuBASIC opinion poll")
```

![](imgs/hdialog_checkbox.png)

LF（\n）を入れて Msg$ を 2 行に分割できることに注意してください。

## HD_Color$()

RenkuOS の色選択画面を表示します。
 
**使用法**: `a$ = HD_Color$ (tab, Msg$, Title$)`

- *tab:* 1 でタブを表示、0 でタブなし（モーダルの見た目だがモーダルの動作ではない）
- *Msg$:* ダイアログに表示したいメッセージ
- *Title$:* タブがある場合にタブに印刷されるもの。空でもかまいません。タブなしの
ダイアログでは無視されます。

**返す値**: 選ばれた色コードを 16 進形式の RGB 文字列で返します。

**例**:
```
import stdlib_core: import stdlib_hdialog
print HD_Color$(0, "Pick a colour","")
```

![](imgs/hdialog_color.png)

## HD_Info()

メッセージを表示します（RenkuOS の 1 ボタンの `alert` に似ています）。

**使用法**: HD_Info(tab, Msg$, Title$)
- *tab:* 1 でタブを表示、0 でタブなし（モーダルの見た目だがモーダルの動作ではない）
- *Msg$:* ダイアログに表示したいメッセージ
- *Title$:* タブがある場合にタブに印刷されるもの。空でもかまいません。タブなしの
  ダイアログでは無視されます。

**返す値**: なし

**例**:
```
import stdlib_core: import stdlib_hdialog
HD_Info(1, "This is a hdialog Info widget\nNote how we can split the\ntext with a linefeed","Info!")
```

![](imgs/hdialog_info.png)

## HD_Input$()

1 行のテキスト入力ウィジェットを表示します。

**使用法**: a$ = HD_Input(tab, Msg$, Title$)

- *tab:* 1 でタブを表示、0 でタブなし（モーダルの見た目だがモーダルの動作ではない）
- *Msg$:* ダイアログに表示したいメッセージ
- *Title$:* タブがある場合にタブに印刷されるもの。空でもかまいません。タブなしの
  ダイアログでは無視されます。

**返す値**: 入力されたテキストを文字列で返します。

**例**:
```
import stdlib_core: import stdlib_hdialog
print HD_Input$(1, "Send us your honest opinion of RenkuBASIC","RenkuBASIC customer feedback")
```

![](imgs/hdialog_input.png)

## HD_Radiobox$()

選択肢付きのラジオボックスを表示します。HD_Checkbox に似ていますが、選択できるのは
1 つだけです。

**使用法**: a$ = `HD_RadioBox$(tab, Msg$, Options$, Title$)`

- *tab:* 1 でタブを表示、0 でタブなし（モーダルの見た目だがモーダルの動作ではない）
- *Msg$:* ダイアログに表示したいメッセージ
- *Options$:* 与えられた選択肢の文字列で、そのうち 1 つを選ぶ必要があります。
                  単語 1 つ（スペースなし）がよく、アンダースコアや改行しないスペース
                  （Unicode U+00A0）を使えます。改行しないスペースも返るので、取り除く
                  準備をしてください。やはり 1 語の選択肢にしておくのが良いでしょう。
- *Title$:* タブがある場合にタブに印刷されるもの。空でもかまいません。タブなしの
                  ダイアログでは無視されます。

**返す値**: 選ばれた選択肢の文字列。

**例**:
```
import stdlib_core: import stdlib_hdialog
print HD_Radiobox$(1, "How good is RenkuBASIC? Select one option", "Great! Good Okay Meh Terrible", "RenkuBASIC opinion poll")
```

![](imgs/hdialog_radiobox.png)

## HD_YesNo()

はい・いいえの選択肢を持つ質問ボックスを表示します。

**使用法**: a = HD_YesNo(tab, Msg$, Title$)
- *tab:* 1 でタブを表示、0 でタブなし（モーダルの見た目だがモーダルの動作ではない）
- *Msg$:* ダイアログに表示したいメッセージ
- *Title$:* タブがある場合にタブに印刷されるもの。空文字列でもかまいません。タブなし
  のダイアログでは無視されます。

**返す値**: はいなら 1、いいえなら 0

**例**:
```
import stdlib_core: import stdlib_hdialog
print HD_YesNo(1, "Do you really, really like  RenkuBASIC?","RenkuBASIC customer feedback")
```

![](imgs/hdialog_yesno.png)


---------------------------------------------------------------

[インデックスに戻る](../index.html)

