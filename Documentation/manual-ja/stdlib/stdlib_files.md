# ファイル関連のサブルーチン

**ファイルの情報を取得したり、ファイルを操作したりするサブルーチンです。**

ファイル名にスペースが入る可能性が少しでもある場合は、引用符で囲む必要があることを覚え
ておいてください。例: `a$ = chr$(34) + "/boot/home/Desktop/New text file" + chr$(34)`。

このライブラリーを使うには、コードの早い段階で次のコマンドを書きます:  
`import stdlib_files`

---------------------------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](../index.html)

---------------------------------------------------------------

## BaseName$()

先行するディレクトリー部分を取り除いたファイル名を取得します。

**使用法:** `a$ = BaseName(filename$)`

**例**

```
import stdlib_files:clear screen
print BaseName$("/boot/home/Nextcloud/RenkuBASIC/data/RenkuBASIC/libs/stdlib_files.yab")
```

## ByteCount()

ファイルのバイト数を含む数値を返します。

**使用法**: `a = ByteCount(File$)`

## CharCount()

ファイルの文字数を含む数値を返します。

**使用法**: `a = CharCount(File$)`

## DirectoryExists()

ディレクトリーが存在するか調べます。

**使用法**: DirectoryExists(File$)

返す値: あれば 1、なければ 0

## ExecutableFileExists()

実行可能ファイルが存在するか調べます。

**使用法**: ExecutableFileExists(File$)

返す値: あれば 1、なければ 0

## FileExists()

ファイルが存在するか調べます。

**使用法**: FileExists(File$)

返す値: あれば 1、なければ 0

## Killfile()

この関数は非推奨です
組み込みコマンド KILL を代わりに使ってください

## LineCount()

ファイルの行数を含む数値を返します。

**使用法**: `a = LineCount(File$)`

## MakeFileExecutable()
ファイルを実行可能にします。

**使用法**: `MakeFileExecutable(File$)`

## MakeFileReadable()
ファイルを実行可能にします。

**使用法**: `MakeFileReadable(File$)`

## MakeFileWritable()
ファイルを実行可能にします。

**使用法**: `MakeFileWritable(File$)`

## MakeFileUnUnExecutable()
ファイルを実行可能にします。

**使用法**: `MakeFileUnUnExecutable(File$)`

## MakeFileUnUnReadable()
ファイルを実行可能にします。

**使用法**: `MakeFileUnUnReadable(File$)`

## MakeFileUnUnWritable()
ファイルを実行可能にします。

**使用法**: `MakeFileUnUnWritable(File$)`

## RemoveExtension$()

ファイルの拡張子を取り除きます。

ファイルの拡張子を変更したいとき、それが何であるかわからなくても、最初の手順として
役立ちます。

ドットファイル（ドットで始まるファイルで、通常は設定に使われます）と、名前にドットが
ないファイルは変更されません。どちらの場合も空文字列になってしまうからです。

このルーチンは実際にはファイルの名前を変えないことに注意してください。それはあなたの
コードがします。単に拡張子なしのファイル名を返すだけです。

**使用法** `a$ = RemoveExtension$(filename$)`

**返す値:** 拡張子を取り除いた `filename$`

**例**

```
import stdlib_files:clear screen
print RemoveExtension$("stdlib_files.yab")
print RemoveExtension$("stdlib_files.yab") + ".bas"
print RemoveExtension$("/boot/home/RenkuBASIC/data/RenkuBASIC/libs/stdlib_files.yab")
```

## SymlinkExists()

シンボリックリンクが存在するか調べます。

**使用法**: SymlinkExists(File$)

返す値: あれば 1、なければ 0

## WordCount()

ファイルの単語数を含む数値を返します。

**使用法**: `a = WordCount(File$)`


---------------------------------------------------------------

[インデックスに戻る](../index.html)

