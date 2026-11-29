# Release History

## 2026-04-14

### 追加

- `--engine qml` を追加し、`QQmlEngine` ベースで起動できるようにした
- `--engine qml` 時に `.load file.qml` と `.qmlopen file.qml` で QML を読み込めるようにした
- `.qmlget` / `.qmlset` / `.qmlcall` / `.qmlexpr` を追加し、QML オブジェクトの確認と操作をできるようにした
- `.qmlcontext` / `.qmlcontexts` / `.qmlcontextclear` / `.qmlcontextload` を追加し、context property を管理できるようにした
- `.qmlobjects` を追加し、`objectName` 付きオブジェクトを一覧できるようにした
- `.examples` を追加し、同梱サンプルを一覧できるようにした
- `.reset` を追加し、JavaScript セッションと QML ランタイムをまとめて初期化できるようにした

### サンプルと文書

- `examples/qjs` に JavaScript サンプルを 10 件追加した
- `examples/qml` に QML サンプルを 10 件追加した
- 各サンプルの先頭に、日本語の説明コメントと操作例を追加した
- `USER_GUIDE.md` を現在の実装に合わせて更新した
- `QJS_QML_COMPARISON.md` を現在の実装に合わせて更新した
- `ReleaseNote.md` と `ReleaseNote.txt` を追加した

### テスト

- `tests/run_tests.sh` を追加し、主要な統合フローを自動確認できるようにした
- `tests/README.md` を追加し、テストの目的と実行方法を記載した
- `ctest --test-dir build --output-on-failure` で実行できるようにした
