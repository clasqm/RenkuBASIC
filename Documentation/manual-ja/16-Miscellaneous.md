# 16\. その他

---------------------------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](./index.html)

---------------------------------------------------------------

## エスケープシーケンス

文字列リテラルの中では、バックスラッシュが特殊文字を導入します。これらのシーケンスは
プログラムを読むときに置き換えられるので、`len("\n")` は 1 です。


|シーケンス|文字                                  |
|---|---|
|`\n`      |改行                                  |
|`\t`      |タブ                                  |
|`\v`      |垂直タブ                              |
|`\b`      |バックスペース                        |
|`\r`      |キャリッジリターン                    |
|`\f`      |フォームフィード                      |
|`\a`      |ベル                                  |
|`\\`      |バックスラッシュ                      |
|`\'`      |シングルクォート                      |
|`\"`      |ダブルクォート                        |
|`\xHEX`   |16 進コード HEX の文字                |

```basic
print "two\nlines"
print "a\ttab"
print "\x41 is A"
```
`\` はエスケープ文字なので、パス中のバックスラッシュは 2 つにします。RenkuOS のパスは
`/` を使うので、これは主にパスではないテキストで問題になります。

`input` や `line input` で読んだ入力はエスケープシーケンスの影響を受けません。影響を
受けるのはリテラル文字列だけです。

![エスケープ](../manual-images/16.0.png)

## 区切りとコメント

`:` は 1 行の文を区切ります。

```basic
a = 1 : b = 2 : print a + b
```
コメントは 4 種類あります。`rem` と `//` は行のどこでもよく、`\#` と `'` は行の最初の
文字としてだけです。それ以外の場所の `\#` はファイル番号か構文エラーで、それ以外の
場所の `'` はその行を構文エラーにします。

```basic
# a whole-line comment
' and a second one
rem another one
print "code" // and a trailing comment
```
`doc`（`docu`、`documentation` とも書く）は、コンパイラーが別に集めるコメントで、
ドキュメントをプログラムの中に置けます。[第 8 章](08-System_interactions.html#embedded-documentation)
を参照してください。

## プログラム実行中のコード生成

RenkuBASIC はファイルになかったコードをコンパイルして実行できます。コードがユーザー
から来る場合などに役立ちます。

### compile

`compile(code$)` はコードの断片をコンパイルし、実行中のプログラムの一部にします。
コンパイルされたサブルーチンはプログラムの残りの期間残ります。取り除く方法はあり
ません。

```basic
compile("sub double(n):return n*2:end sub")
print double(21)
```
### execute と execute$

`execute(name$, args...)` は名前が文字列にある数値サブルーチンを呼びます。
`execute$()` は文字列サブルーチンで同じことをします。これが、プログラムを書いたときに
名前がわからなかったサブルーチン、たとえば `compile()` で作ったばかりのものを呼ぶ唯一
の方法です。

```basic
compile("sub addit(a,b):return a+b:end sub")
print execute("addit", 2, 3)
print execute$("greet$", "Renku")
sub greet$(name$)
    return "Hello, " + name$ + "!"
end sub
```
ほとんどはサブルーチン名を直接書くべきです。名前がデータであるときに `execute` を
使ってください。

## nano

`nano file$` は現在のターミナルウィンドウで nano テキストエディターに `file$` を開き
ます。引数なしなら、`nano` はファイルを読み込まずにエディターを起動します。プログラム
にターミナルウィンドウがない（GUI プログラムの）場合は、新しいターミナルウィンドウが
開きます。`nano` は成功なら 0、失敗なら 1 を返します。`x = nano` は有効です。

```basic
x = nano "notes.txt"
if (x <> 0) print "nano did not start"
```

## expander

`expander file$` は RenkuOS のアーカイブツール Expander
（`/boot/system/apps/Expander`）で `file$` を開きます。引数なしならファイルを読み込
まずに Expander を開きます。`expander` は成功なら 0、失敗なら 1 を返します。
`x = expander` は有効です。

```basic
x = expander "archive.zip"
```

## screenblanker

`screenblanker` は現在の RenkuOS スクリーンセーバーをすぐに有効にします。ターミナル
だけでなく画面全体で動作し、スクリーンセーバーが制御を返すまで少し時間がかかることが
あります。`screenblanker` は成功なら 0、失敗なら 1 を返します。`x = screenblanker` は
有効です。

```basic
x = screenblanker
if (x <> 0) print "could not start the screen saver"
```

## screenshot destination$

`screenshot destination$` は画面全体のスクリーンショットを撮り、PNG ファイルとして
保存します。キーワードは成功なら 0、失敗なら 1 を返します。
`screenshot destination$` と `x = screenshot destination$` はどちらも有効です。

- `destination$` が `"clipboard"` の場合、スクリーンショットは PNG 形式でシステムの
  クリップボードに入ります。
- `destination$` がファイルパスの場合、スクリーンショットはそのファイルに保存され
  ます。形式は常に PNG で、別の拡張子は取り除かれ、必要なら `.png` が追加されます。
- `destination$` が空の場合、ファイルパネルが開きます。デスクトップディレクトリーから
  始まり、`screenshot.png` という名前を提案します。

```basic
x = screenshot tempdir$ + "/desktop.png"
if (x <> 0) print "screenshot failed"
screenshot "clipboard"
```

[第 15 章](15-Media_handling.html#screenshot) の
`screenshot x1, y1 to x2, y2, bitmap$` コマンドは、代わりにデスクトップの一部をビット
マップ変数にコピーします。

## stylededit

`stylededit file$` は StyledEdit（`/boot/system/apps/StyledEdit`）で `file$` を開き
ます。引数なしなら、`stylededit` はファイルを読み込まずに StyledEdit を開きます。
`file$` の型チェックは行いません。StyledEdit は外部プログラムとして起動し、制御と
フォーカスは RenkuBASIC プログラムに戻ります。`stylededit` は成功なら 0、失敗なら 1 を
返します。`x = stylededit` は有効です。

```basic
x = stylededit "notes.txt"
```

## lpe

`lpe file$` は Pe テキストエディター（`/boot/system/apps/Pe/Pe`）で `file$` を開き
ます。引数なしなら、`lpe` はファイルを読み込まずに Pe を開きます。`file$` の型
チェックは行いません。Pe は外部プログラムとして起動し、制御とフォーカスは RenkuBASIC
プログラムに戻ります。`lpe` は成功なら 0、失敗なら 1 を返します。`x = lpe` は有効
です。

```basic
x = lpe "notes.txt"
```

## pdf

`pdf file$` はシステムの既定の PDF ビューアーで `file$` を開きます。引数なしなら、
`pdf` はファイルを読み込まずにビューアーを開きます。`file$` の型チェックは行いません。
ビューアーは外部プログラムとして起動し、制御とフォーカスは RenkuBASIC プログラムに
戻ります。`pdf` は成功なら 0、失敗なら 1 を返します。PDF ファイル用の既定のアプリ
ケーションが定義されていない場合も 1 を返します。`x = pdf` は有効です。

```basic
x = pdf "manual.pdf"
```

## html

`html file$` はシステムの既定の `text/html` ビューアーで `file$` を開きます。これは
HTML ファイルを開くよう設定されたアプリケーションで、URL を開くよう設定されたアプリ
ケーションではありません。引数なしなら、`html` はファイルを読み込まずにビューアーを
開きます。`file$` の型チェックは行いません。ビューアーは外部プログラムとして起動し、
制御とフォーカスは RenkuBASIC プログラムに戻ります。`html` は成功なら 0、失敗なら 1
を返します。HTML ファイル用の既定のアプリケーションが定義されていない場合も 1 を返し
ます。`x = html` は有効です。

```basic
x = html "page.html"
```

下のドキュメントコマンドは固定の一覧からプログラムを探します。優先プログラムがあれば
それを使います。なければ fallback1、次に fallback2、というように試します。
`renkubasic --fallbacks` を実行すると、すべてのドキュメントコマンドとその優先・代替
プログラムの一覧が表示されます。

## docx

`docx file$` は一覧の中で最初に存在するプログラムで `file$` を開きます。

1. 優先: `/boot/system/apps/LibreOffice/LibreOffice Writer`
2. fallback1: `/boot/system/apps/Calligra/Words`
3. fallback2: `/boot/system/apps/PureWriter/PureWriter`
4. fallback3: `/boot/system/apps/Ixel`

引数なしなら、`docx` はファイルを読み込まずにプログラムを開きます。`file$` の型
チェックは行いません。プログラムは外部プログラムとして起動し、制御とフォーカスは
RenkuBASIC プログラムに戻ります。`docx` は成功なら 0、失敗なら 1 を返します。一覧に
プログラムが存在しない場合も 1 を返します。`x = docx` は有効です。

```basic
x = docx "report.docx"
```

## xlsx

`xlsx file$` は一覧の中で最初に存在するプログラムで `file$` を開きます。

1. 優先: `/boot/system/apps/LibreOffice/LibreOffice Calc`
2. fallback1: `/boot/system/apps/Calligra/Sheets`
3. fallback2: `/boot/system/apps/Atomo123/Atomo123`

引数なしなら、`xlsx` はファイルを読み込まずにプログラムを開きます。`file$` の型
チェックは行いません。プログラムは外部プログラムとして起動し、制御とフォーカスは
RenkuBASIC プログラムに戻ります。`xlsx` は成功なら 0、失敗なら 1 を返します。一覧に
プログラムが存在しない場合も 1 を返します。`x = xlsx` は有効です。

```basic
x = xlsx "sheet.xlsx"
```

## pptx

`pptx file$` は一覧の中で最初に存在するプログラムで `file$` を開きます。

1. 優先: `/boot/system/apps/LibreOffice/LibreOffice Impress`
2. fallback1: `/boot/system/apps/Calligra/Stage`

引数なしなら、`pptx` はファイルを読み込まずにプログラムを開きます。`file$` の型
チェックは行いません。プログラムは外部プログラムとして起動し、制御とフォーカスは
RenkuBASIC プログラムに戻ります。`pptx` は成功なら 0、失敗なら 1 を返します。一覧に
プログラムが存在しない場合も 1 を返します。`x = pptx` は有効です。

```basic
x = pptx "slides.pptx"
```

## odt

`odt file$` は一覧の中で最初に存在するプログラムで `file$` を開きます。

1. 優先: `/boot/system/apps/LibreOffice/LibreOffice Writer`
2. fallback1: `/boot/system/apps/Calligra/Words`
3. fallback2: `/boot/system/apps/PureWriter/PureWriter`
4. fallback3: `/boot/system/apps/Zwriter`

引数なしなら、`odt` はファイルを読み込まずにプログラムを開きます。`file$` の型
チェックは行いません。プログラムは外部プログラムとして起動し、制御とフォーカスは
RenkuBASIC プログラムに戻ります。`odt` は成功なら 0、失敗なら 1 を返します。一覧に
プログラムが存在しない場合も 1 を返します。`x = odt` は有効です。

```basic
x = odt "document.odt"
```

## ods

`ods file$` は一覧の中で最初に存在するプログラムで `file$` を開きます。

1. 優先: `/boot/system/apps/LibreOffice/LibreOffice Calc`
2. fallback1: `/boot/system/apps/Calligra/Sheets`
3. fallback2: `/boot/system/apps/Atomo123/Atomo123`

引数なしなら、`ods` はファイルを読み込まずにプログラムを開きます。`file$` の型
チェックは行いません。プログラムは外部プログラムとして起動し、制御とフォーカスは
RenkuBASIC プログラムに戻ります。`ods` は成功なら 0、失敗なら 1 を返します。一覧に
プログラムが存在しない場合も 1 を返します。`x = ods` は有効です。

```basic
x = ods "sheet.ods"
```

## odp

`odp file$` は一覧の中で最初に存在するプログラムで `file$` を開きます。

1. 優先: `/boot/system/apps/LibreOffice/LibreOffice Impress`
2. fallback1: `/boot/system/apps/Calligra/Stage`

引数なしなら、`odp` はファイルを読み込まずにプログラムを開きます。`file$` の型
チェックは行いません。プログラムは外部プログラムとして起動し、制御とフォーカスは
RenkuBASIC プログラムに戻ります。`odp` は成功なら 0、失敗なら 1 を返します。一覧に
プログラムが存在しない場合も 1 を返します。`x = odp` は有効です。

```basic
x = odp "slides.odp"
```

## odg

`odg file$` は一覧の中で最初に存在するプログラムで `file$` を開きます。

1. 優先: `/boot/system/apps/LibreOffice/LibreOffice Draw`
2. fallback1: `/boot/system/apps/Calligra/Karbon`

引数なしなら、`odg` はファイルを読み込まずにプログラムを開きます。`file$` の型
チェックは行いません。プログラムは外部プログラムとして起動し、制御とフォーカスは
RenkuBASIC プログラムに戻ります。`odg` は成功なら 0、失敗なら 1 を返します。一覧に
プログラムが存在しない場合も 1 を返します。`x = odg` は有効です。

```basic
x = odg "drawing.odg"
```

## xcf

`xcf file$` は GIMP で `file$` を開きます。引数なしなら、`xcf` はファイルを読み込まず
に GIMP を開きます。`file$` の型チェックは行いません。GIMP は外部プログラムとして起動
し、制御とフォーカスは RenkuBASIC プログラムに戻ります。`xcf` は成功なら 0、失敗なら
1 を返します。`gimp` を起動できない場合も 1 を返します。`x = xcf` は有効です。

```basic
x = xcf "image.xcf"
```

## psd

`psd file$` は GIMP で `file$` を開きます。引数なしなら、`psd` はファイルを読み込まず
に GIMP を開きます。`file$` の型チェックは行いません。GIMP は外部プログラムとして起動
し、制御とフォーカスは RenkuBASIC プログラムに戻ります。`psd` は成功なら 0、失敗なら
1 を返します。`gimp` を起動できない場合も 1 を返します。`x = psd` は有効です。

```basic
x = psd "image.psd"
```

## 予約語

すべてのコマンド名と関数名はキーワードで、変数名には使えません。完全な一覧は
[付録 A](Appendix-A.html) にあります。とくに引っかかりやすい名前は `to`、`at`、
`color`、`count`、`text`、`line`、`set`、`get`、`send`、`save`、`new`、`add`、
`remove`、`sort`、`select`、`expand`、`collapse`、`scale` で、コンパイラーが変数と
して拒否するまで普通の単語のように見えます。

`$` で終わる関数名は数値のものと別です。`get` と `get$` は 2 つの異なる関数で、
`getter$` はキーワードではないので変数名にできます。

変数のように見える予約された識別子もあります。`argument`、`debug`、`fatal`、
`infolevel`、`library`、`main`、`note`、`os`、`screen`、`screenheight`、`screenwidth`、
`version`、`warning` と、`inkey$` や `keyboard message$()` が返すキー名の `up`、`down`、
`left`、`right`、`home`、`end`、`ins`、`del`、`esc`、`enter`、`backspace`、`tab`、
`scrnup`、`scrndown`、`f1` から `f24` です。

## 小物

- `to` は `for` ループの上限であり、描画コマンドで 2 点を区切るものでもあります。
  `draw line 10,10 to 100,100, "Main"`。
- `print` の末尾の `;` は改行を抑え、`,` は次のタブ位置に移動します。
- メニューまたはポップアップメニューの唯一の引数である `--` は区切り線です。
- プログラムはシェバング行 `#!/boot/system/bin/renkubasic` で始められ、ターミナル
  から直接実行できます。`\#` は最初の文字である必要があります。

---------------------------------------------------------------

[インデックスに戻る](./index.html)
