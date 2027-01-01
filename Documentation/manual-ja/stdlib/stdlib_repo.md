# RenkuOS 関連のサブルーチン

**Haiports リポジトリーの雑多なユーティリティーを使います。**

これらのサブルーチンは、RenkuOS の既定のインストールには同梱されないユーティリティー
を使いますが、リポジトリーからインストールできます。ユーザーがそれらを持っていること
を、たとえばアプリケーションの `.PackageInfo` に依存関係として設定することで確認する
必要があります。

これは RenkuOS のリリース間で異なり、ルーチンがその動きに合わせて `stdlib_renkuos` と
`stdlib_repo` の間を移動することがあるので注意してください。

これらは 1 つの芸だけのものになりがちです。より幅広い用途を持つユーティリティーは、
独自のライブラリーになる可能性が高いです。

このライブラリーを使うには、コードの早い段階で次のコマンドを書きます:

`import stdlib_repo`

----------------------------------------------

**目次**

{{TOC}}

[インデックスに戻る](../index.html)

---------------------------------------------------------------


## Weather$()

任意の場所の天気を取得します。

Weather は `ansiweather` ユーティリティーを使います。これは
`pkgman install ansiweather` コマンドでインストールするか、アプリケーションの
`.PackageInfo` に依存関係として設定できます。

元のソースコードは[こちら](https://github.com/fcambus/ansiweather)にあります。

**使用法**: `a$ = Weather$(location$, measure)`

- **location$**: 都市と国コードをカンマで区切ったもの（例: "Pretoria,ZA"）。既定は `Rzeszów, PL`。
- **measure**: 0 でメートル法（既定）、1 でヤード・ポンド法。

**例**: 

```
#!  renkubasic
import stdlib_repo: clear screen
print Weather$("London,UK", 1)
print Weather$("Auckland,NZ", 0)
print Weather$("Osaka, JP")
```

![](imgs/repo_weather.png)


---------------------------------------------------------------

[インデックスに戻る](../index.html)

