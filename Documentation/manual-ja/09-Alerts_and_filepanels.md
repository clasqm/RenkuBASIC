# 9\. アラートとファイルパネル

---------------------------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](./index.html)

---------------------------------------------------------------


2 つのコマンドは、独自のウィンドウ管理なしで標準の RenkuOS ウィンドウを画面に出します。
`alert` と `filepanel` です。

## alert

`alert text$, button$, type$` は 1 つのボタン付きのメッセージを表示し、閉じられるまで
待ちます。型が左側のアイコンを選びます。`"none"`、`"info"`、`"idea"`、`"warning"`、
`"stop"` です。

```basic
alert "All your base are belong to us.", "Ok", "warning"
```
2 番目の形は最大 3 つのボタンを表示し、押されたボタンの番号を左から数えて返します。
表示しないボタンには `""` を渡してください。一番右のボタンが常にフォーカスを持ち
ます。

```basic
choice = alert "Save before quitting?", "Save", "Discard", "Cancel", "info"
print "You chose button ", choice
```
![アラート](../manual-images/9.0.png)

`warning` と `stop` は問題が起きる可能性があるものとすでに起きたものに使ってくだ
さい。無害な選択（Cancel）をフォーカスのある一番右のボタンに置き、短く大文字始まりの
ボタンラベルで完全な文を書いてください。

## filepanel

`filepanel mode$, title$, directory$` は標準の RenkuOS ファイル選択画面を開き、選ば
れたパスを返します。ユーザーがキャンセルした場合は `""` を返します。それ自体では何も
開かず、読まず、保存しません。

モードが何を選択できるかを決めます。


|モード                     |許可されること                                                           |
|---|---|
|`"load-file"`              |ファイルの選択                                                           |
|`"load-directory"`         |ディレクトリーの選択                                                     |
|`"load-file-and-directory"`|どちらかの選択                                                           |
|`"save-file"`              |既存ファイルの選択、または新しい名前の入力（上書き前に確認）             |

3 番目の引数はパネルが始まるディレクトリーです。無効なディレクトリーは
`/boot/home` に戻ります。`"save-file"` では 4 番目の引数が推奨ファイル名を指定でき、
読み込みモードではローカライズが動くように空の 4 番目の引数が必要です。

```basic
file$ = filepanel "load-file", "Open File", "/boot/home", ""
if (file$ <> "") print "You chose ", file$
file$ = filepanel "save-file", "Save File", "/boot/home", "untitled.txt"
```
![ファイルパネル](../manual-images/9.1.png)

呼び出しはユーザーが終えるまでブロックします。ボタンを押すとファイルを尋ねるように、
ウィンドウのメッセージループに置いてください。

```basic
window open 100,100 to 300,200, "Panel", "Panel"
button 10,10 to 190,30, "Open", "Open a file...", "Panel"
while (not quitting)
    if (instr(message$, "Open")) file$ = filepanel "load-file", "Open", "", ""
    if (instr(message$, "_QuitRequested")) quitting = true
wend
```

## notify

`notify text$` は RenkuOS の通知サーバーを通じて通知を送ります。通知は 10 秒後、または
クリックされると消えます。テキストがない場合、または通知を送れなかった場合、`notify`
は 1 を返します。成功すれば 0 を返します。`notify "..."` と `x = notify "..."` は
どちらも有効です。

```basic
x = notify "The download has finished."
```
---------------------------------------------------------------

[インデックスに戻る](./index.html)
