# qjs

[English](README.en.md)

Qt の JavaScript を対話的に試す REPL です。QML から呼ぶ関数を作って保存したり、QML を読み込んでプロパティーとバインディングの動きを確かめたりできます。

## ビルドして試す

このディレクトリーで次を実行します。CMake 3.16 以降、C++17 コンパイラー、Qt（Core・Gui・Qml）、readline の開発用ヘッダーとライブラリーが必要です。QML サンプルは Qt Quick を使用します。

```sh
cmake -S . -B build
cmake --build build
(cd build && ctest --output-on-failure)
./build/qjs --engine qml
```

```text
> .load examples/qml/01_width_binding.qml
> .qmlget label text
wide
> .qmlset root width 100
ok
> .qmlget label text
narrow
> .q
```

`./build/qjs` で起動すると、既定の JavaScript モードで式や関数を試せます。

## ガイドと配布物

- [利用ガイド](USER_GUIDE.md) · [PDF](USER_GUIDE.pdf)
- [JavaScript サンプル](examples/qjs/)・[QML サンプル](examples/qml/)
- [qjs と QML の比較](QJS_QML_COMPARISON.md)
- [ソース配布 ZIP](qjs-release-20260414.zip)

正本は `~/Sites/tools/qjs/` です。配布 ZIP の内容をこのディレクトリーに展開し、テスト説明書のリンクを相対パスに直しました。日英 README と、利用ガイド・比較資料の英訳を公開用に追加しました。
