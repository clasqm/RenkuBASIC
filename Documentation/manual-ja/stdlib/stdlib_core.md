# コアサブルーチン

**システム関連のサブルーチン**

このライブラリーを使うには、コードの早い段階で次のコマンドを書きます:
`import stdlib_core`

このライブラリーと `stdlib_renkuos` には重なりがあります。これらのルーチンはより
システム関連で、`stdlib_renkuos` はより GUI 関連で RenkuOS 固有です。それでも状況は
流動的で、RenkuBASIC の開発の初期段階ではルーチンがこれらのライブラリー間を移動する
ことがあります。

このライブラリーを使うには、コードの早い段階で次のコマンドを書きます:  
`import stdlib_core`  

----------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](../index.html)

-----------------------------------------------
## BrightnessDown()

画面の明るさを 10% 下げます。

**使用法**: `BrightnessDown()`

## BrightnessMid()

画面の明るさを 50% にします。

**使用法**: `BrightnessMid()`

## BrightnessUp()

画面の明るさを 10% 上げます。

**使用法**: `BrightnessUp()`

## CatTextfile$()

テキストファイルの内容を取得し、変数に代入します。

ファイルを OPEN して 1 行ずつ読み、CLOSE する方法の代替です。

**使用法**: a$ = `CatTextfile$(filename$)`

## ClearKeyboard()
キーボードバッファーをクリアし、誤ったキー入力の防止を助けます。
Matthew R. Usner による QuickBASIC ルーチンを改編・採用しました。

**使用法**: `ClearKeyboard()`

CLEAR SCREEN が必要です

## DateISO$()

RenkuOS の `date` コマンドの出力を ISO8601 形式で返します。RenkuBASIC のネイティブ
形式とは異なります。

これは**ハードウェアクロック**の時刻を返すことに注意してください。
GMT/UTC に設定していてローカル時刻でなければ、それが返ります。

**使用法:** a$ = DateISO$()

**例**

```
import stdlib_core: clear screen
print date$
print DatePosix$()
print DateISO$()
inkey$
```

![](imgs/core_date.png)

## GetKey$()

INKEY$ の代替です。
INKEY$ は現在の RenkuBASIC のバージョンでは動作しません。
現在の ncurses と yab コードの間に互換性の問題があります。調査は続いていますが、
解決するまではこれを代わりに使えます。検出できるキーは次のとおりです:
ABCDEFGHIJKLMNOPQRSTUVWXYZDOCU abcdefghijklmnopqrstuvwxyz
1234567890 ~`!@#$%^&*()_+{}[]|\\:";'<>,.?/
f1 .. f12（一部のキーボードでは Fn キーが必要な場合があります）
esc tab scrndown（PgDown とも） scrnup（PgUp とも） enter

**使用法**: `a$ = GetKey$(timeout)`

## GetLanguage$()

この関数は非推奨です
組み込み関数 LANGUAGE$ を代わりに使ってください

## DatePosix$()、DATEPOSIX$()、dateposix$()

RenkuOS の `date` コマンドの既定の出力を返します。RenkuBASIC のネイティブ形式とは
異なる形式です。

**使用法:** a$ = DatePosix$()

**例:** 上の `DateISO$()` を参照してください

## FindTempDir$()

この関数は非推奨です
組み込み定数 TEMPDIR$ を代わりに使ってください

## FreeFile()

この関数は非推奨です
組み込み関数 FREEFILE を代わりに使ってください

## InCount()

文字列の中に部分文字列が何回見つかるかを返します。

`INSTR()` は部分文字列が見つかるか（どこで）を教えますが、`InCount` は何回見つかるか
を教えます。

**使用法**: `a = InCount(Searchthis$, LookForThis$)`

**例**: `print InCount("abracadabra", "bra")`

Matthew R. Usner による QuickBASIC ルーチンを改編・採用しました。

## InTerminal()

プログラムがターミナルで動いているかを判定します。

**使用法**: `a = InTerminal()`

ターミナルで動いていれば 1、そうでなければ 0 を返します。

プログラムがターミナルで動いているかを調べるには、`CLEAR SCREEN` の**前に**これを使っ
てください。  
`CLEAR SCREEN` はヘッドレスで動いているとプログラムをクラッシュさせます。

## KillProgram()

私たちの目的では、これは MediaPlayer や WebPositive のようなプログラム全体とすべての
ウィンドウを終了させます。ただし下層の kill コマンドはより精密に絞り込めます。

**使用法**: `KillProgram(Program$)`

## LaunchMe()

システム上の任意のプログラム、または任意のファイルをその既定のプログラムで開き
ます。

（OPEN とは呼べません: RenkuBASIC がすでに使っています）

**使用法**: `LaunchMe(pathname$)`

**例**: `LaunchMe("/boot/system/apps/Otter-Browser/Otter-Browser")`

## LoremIpsum()

プレースホルダーテキストを表示します。注意: 末尾に LF はありません。

**使用法**: `LoremIpsum()`

## LoremIpsum$()

プレースホルダーテキストを文字列変数に保存します。

**使用法**: `a$ = LoremIpsum$()`

## MkTempDir$()
標準の RenkuOS `mktemp` ユーティリティーを使って一時ディレクトリーを作り、その名前を
返します。

一時ディレクトリーは /tmp/tmp.XXXXXXXXXX のパターンになります。XXXXXXXXXX はランダム
な英数字の並びです。

**使用法**: `a$ = MkTempDir$()`

## MkTempFile$()
標準の RenkuOS `mktemp` ユーティリティーを使って一時ファイルを作り、その名前を返し
ます。

一時ファイルは /tmp/tmp.XXXXXXXXXX のパターンになります。XXXXXXXXXX はランダムな英数字
の並びです。

**使用法**: `a$ = MkTempFile$()`

## MountAllVolumes()

マウント可能なすべてのボリュームを読み書き可能でマウントします。

**使用法**: `MountAllVolumes()`

## MountVolume()

指定したボリュームを読み書き可能でマウントします。

**使用法**: `MountVolume(vol$)`

## MountVolumeRO()

指定したボリュームを読み取り専用でマウントします。

**使用法**: `MountVolumeRO(vol$)`

## NetworkIsUp()

Google の DNS サーバーに ping して、ネットワークが動作しているか確認します。

Google がダウンしていると失敗しますが、その場合は文明が崩壊していて、もっと大きな問題
があります。黙示録を楽しんでください。

ネットワークが実際にダウンしている場合、プログラムが数秒フリーズすることがあります。

**使用法**: `if NetworkIsUp() do something ...`

ネットワークが動作していれば 1、そうでなければ 0 を返します。
## ReadLink$()

シンボリックリンクの実際のパスを返します。

**使用法**: `a$ = ReadLink$(link$)`

**例**

```
import stdlib_core: clear screen
print ReadLink$("/boot/system/lib/libamd.so.2")

Output is: /boot/system/lib/libamd.so.2.4.6
```
## ScreenMode$()

現在の RenkuOS ワークスペースの画面プロパティーを取得します。

**使用法**: `a$ = ScreenMode$()`

**返す値**: 次の情報をスペースで区切った文字列:

x-dimension y-dimension colourdepth frequency

必要な部分を得るには TOKEN か SPLIT を使い、数値に変換するには VAL を使ってください。

## SetType()
ファイルの MIME 型を設定します。

**使用法**: SetType (type$, file$)

## ShutDown()

コンピューターをシャットダウンまたは再起動します。

シャットダウン/再起動/キャンセルのダイアログを表示します。

**使用法:** `ShutDown()`

## StripLF$()

この関数は非推奨です
組み込み関数 CHOMP$() を代わりに使ってください

## SwitchToWorkspace()

指定したワークスペースに切り替えます（0 から 31、1 から 32 ではありません）。

**使用法**: `SwitchToWorkspace(space)`

存在しないワークスペースに切り替えようとしても、効果はありません。

## SysInfo$()

システム情報を取得します。

`sysinfo` ユーティリティーからシステム情報を、LF で区切られた 1 つの大きな文字列とし
て取得します。

**使用法**: a$ = SysInfo$()

## TermHeight()

`peek("screenheight")` の代替です。

Konsole ではとくに、こちらの方が少し信頼できると感じます。

**使用法**: `a = TermHeight()`

## TermSizeWarning()

ターミナルのサイズが小さすぎる場合にユーザーに警告します。

ターミナルや Konsole のウィンドウは、かなりばかげた大きさにまでサイズ変更でき
ます。RenkuBASIC の一部のコマンド（とくに `stdlib_native` の "box" コマンド）は、
少なくとも 80x25 のターミナルを前提にしています。要は妥当な既定値です。

このルーチンをプログラムの早い段階（ただし `clear screen` の後）で呼ぶと、ターミナルを
少なくともそのサイズに変更するようユーザーに求めます。

**使用法:** `TermSizeWarning()`

**例:**

```
import stdlib_core: clear screen
TermSizeWarning()
```

## TermWidth()

`peek("screenwidth")` の代替です。

Konsole ではとくに、こちらの方が少し信頼できると感じます。

**使用法**: `a = TermWidth()`

## UnmountVolume()

指定したボリュームをアンマウントします。

**使用法**: `UnmountVolume(vol$)`

## Vmstat$()

システム情報を取得します。

`vmstat` ユーティリティーからシステム情報を、次の順の大きな LF 区切り文字列で取得し
ます:

- 最大メモリー
- 空きメモリー
- 必要なメモリー
- ブロックキャッシュメモリー
- 最大スワップスペース
- 空きスワップスペース
- ページフォールト

**使用法**: a$ = Vmstat$()

## Uname$()

システム情報を取得します。

`uname` ユーティリティーからシステム情報を、次の順の 1 つの大きな文字列で取得します:

- カーネル名
- ネットワークノード名
- カーネルリリース
- カーネルバージョン
- マシン
- プロセッサー
- オペレーティングシステム

私のマシンではこうなります:  
`RenkuOS shredder 1 hrev57937+129 Dec 10 2024 21:49 x86_64 x86_64 RenkuOS`

少し冗長ですが、SPLIT か TOKEN を使って実際に必要な部分を得られます。

## WhereAmI$()

この関数は非推奨です
組み込み変数 CURRENTDIR$ を代わりに使ってください


---------------------------------------------------------------

[インデックスに戻る](../index.html)

