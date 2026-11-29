# QStringView と関連ビュー

[English](README.en.md) / [開発文書一覧](../README.md)

Qt 6 の文字列処理や API 設計で、どのビュー型を選ぶかを解説した資料です。第4〜8章では `QStringView`、`QLatin1StringView`、`QUtf8StringView`、`QAnyStringView`、`QByteArrayView` を順に取り上げます。関数の引数にビューを使うときは、第10章「ライフタイムと安全性」と第11章「関数引数と API 設計」を併せて読むと、参照先のデータをいつまで保持すべきかを確認できます。

- [本文を読む（Markdown）](qstringview_and_related_views.md)
- [本文を読む（PDF）](qstringview_and_related_views.pdf)
- [第2〜14章のサンプルコード](examples/)
- [本文・PDF・全サンプルをダウンロード（配布 ZIP）](qstringview.zip)

## サンプルを試す

Qt 6 Core、CMake 3.16 以降、C++20 対応コンパイラーを用意します。macOS ARM64 と Qt 6.12.0 の組み合わせで全サンプルの実行を確認しました。この README のあるディレクトリーで次のコマンドを実行すると、13本のサンプルをまとめてビルドできます。

```sh
cmake -S examples -B build
cmake --build build
```

Qt が見つからない場合は、構成時に `-DCMAKE_PREFIX_PATH=/path/to/Qt/kit` で使用する Qt キットのパスを指定してください。macOS や Linux のシングル構成ビルドでは、次の例で `QStringView` から先頭の5文字を読み出せます。

```sh
./build/04_qstringview/example_04_qstringview
```

## 正本

原稿・PDF・ZIP の配布元は `~/Sites/technical-document/qstringview/` です。`examples/` には ZIP の章別サンプルを収録しています。
