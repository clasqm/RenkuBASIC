# カーソル関連のサブルーチン

**カーソルを操作します。**

これらのサブルーチンは *tput* ユーティリティーを必要とします。これは `ncurses` パッケージ
の一部で、RenkuOS の既定のインストールにはすでにあるはずです。

もちろん PRINT AT でもできます。こちらの方が簡単です。`tput` は左上角の 0,0 から数え
始めることを覚えておいてください。

このライブラリーを使うには、コードの早い段階で次のコマンドを書きます:

`import stdlib_cursor`

---------------------------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](../index.html)

---------------------------------------------------------------

## CursorBottom()

カーソルを左下に移動します。

**使用法**: `CursorBottom()`

## CursorDown()

カーソルを x 行下に移動します。

**使用法**: `CursorDown(rows)`
## CursorDownOne()

カーソルを 1 行下に移動します。

**使用法**: `CursorDownOne()`

## CursorHide()

カーソルを隠します。

**使用法**: `CursorHide()`

## CursorHome()

カーソルを左上（0,0）に移動します。

**使用法**: `CursorHome()`

## CursorLeft()

カーソルを x 列左に移動します。

**使用法**: `CursorLeft(columns)`

## CursorLeftOne()

カーソルを 1 列左に移動します。

**使用法**: `CursorLeftOne()`

## CursorRestore()

カーソル位置を復元します。`CursorSave()` の後にだけ役立ちます。

これは 1 か所にだけ保存されるので、これを同時に使うプログラムがあると、結果は予測
できません。

**使用法**: `CursorRestore()`

## CursorRight()

カーソルを x 列右に移動します。

**使用法**: `CursorRight(columns)`

## CursorRightOne()

カーソルを 1 列右に移動します。

**使用法**: `CursorRightOne()`

## CursorSave()

カーソル位置を保存します。後で `CursorRestore` で戻します。

これは 1 か所にだけ保存されるので、これを同時に使うプログラムがあると、結果は予測
できません。

**使用法**: `CursorSave()`

## CursorShow()

カーソルを表示します。

**使用法**: `CursorShow()`

## CursorToColZero()

カーソルを列ゼロ（左端）に移動します。

**使用法:** `CursorToColZero()`

## CursorToLineZero()

カーソルを行ゼロ（上端）に移動します。

**使用法:** `CursorToLineZero()`

## CursorToMiddle()

カーソルをターミナルの中央に移動します。

**使用法**: `CursorToMiddle()`

## CursorTop()

`CursorHome()` の同義語です。

カーソルを左上（0,0）に移動します。

**使用法**: `CursorTop()`

## CursorToXY()

カーソルを位置 x, y（列、行）に移動します。

他の BASIC、さらには tput 自身が（行、列）を主張しても、これが正しい順序です。

**使用法**: `CursorToXY(col, row)`

## CursorUp()

カーソルを x 行上に移動します。

**使用法**: `CursorUp(rows)`
## CursorUpOne()

カーソルを 1 行上に移動します。

**使用法**: `CursorUpOne()`


---------------------------------------------------------------

[インデックスに戻る](../index.html)

