# tests

このディレクトリーには、`qjs` の統合テストを置いています。

現在のテストは [run_tests.sh](run_tests.sh) で、`ctest` から呼ばれる想定です。

## 何を確認しているか

- `.examples` で同梱サンプルを一覧できること
- `examples/qjs` の JavaScript を `.load` できること
- `.reset` でセッションを初期化できること
- `--engine qml` で QML サンプルを `.load` できること
- `.qmlcontextload` で JSON から context property を読み込めること
- `.qmlget` / `.qmlobjects` / `.qmlexpr` が動くこと
- QML 構文エラー時に、整形されたエラーメッセージが出ること

## 実行方法

ビルド後に次を実行します。

```text
ctest --test-dir build --output-on-failure
```

`CMakeLists.txt` では `BUILD_TESTING` が有効な場合に、このテストが登録されます。

## 補足

- テストはシェルスクリプトベースです
- QML のテストは `QT_QPA_PLATFORM=offscreen` で実行します
- 追加のテストを書く場合は、既存の `run_tests.sh` にケースを足す形を基本にしてください
