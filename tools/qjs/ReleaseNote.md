件名: `qjs` 更新のお知らせ: QML 文脈対応と開発支援機能を追加

本文:

`qjs` を更新しました。今回の更新では、従来の `QJSEngine` ベースの JavaScript REPL に加えて、`QQmlEngine` 上で QML 文脈を確認できる機能を追加しています。

主な追加点は次の通りです。

- `--engine qml` で `QQmlEngine` ベースで起動可能
- `.load file.qml` または `.qmlopen file.qml` で QML を読み込み可能
- `.qmlget` / `.qmlset` / `.qmlcall` / `.qmlexpr` で QML オブジェクトを確認・操作可能
- `.qmlcontext` / `.qmlcontextload` で context property を注入可能
- `.qmlobjects` で `objectName` 付きオブジェクトを一覧可能
- `.reset` で JavaScript / QML の状態をまとめて初期化可能
- `.examples` で同梱サンプルを一覧可能

使い分けは次の想定です。

- 純粋な JavaScript ロジック確認: `examples/qjs`
- QML バインディングやオブジェクト文脈確認: `examples/qml`

基本的な使い方の例です。

```text
$ ./build/qjs --engine qml
> .examples qml
> .load examples/qml/01_width_binding.qml
> .qmlget label text
> .qmlset root width 100
> .qmlget label text
```

context property を使う例です。

```text
$ ./build/qjs --engine qml
> .qmlcontext userName "Ada"
> .load examples/qml/06_nested_object_lookup.qml
> .qmlget message text
> .qmlobjects
```

同梱サンプルは次のディレクトリーにあります。

- `examples/qjs`
- `examples/qml`

操作方法を含む利用ガイドは `USER_GUIDE.md` にまとめています。

QML アプリ開発中の局所確認や、QML に持ち込む前の JavaScript ロジック確認に活用してください。
