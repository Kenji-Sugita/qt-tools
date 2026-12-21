# qeyes

`qeyes` は、マウスポインターの方向を追いかける 2 つの目をデスクトップ上に表示する小さな Qt Widgets アプリケーションです。

## 特徴

- 透明背景のフレームレスウィンドウ
- 既定では常に最前面で表示
- 虹彩と瞳孔がマウスポインターの位置を追従
- 左ドラッグで移動
- 左ダブルクリックで終了
- 右クリックで外観設定ダイアログを表示

## ビルド方法

```text
$ cmake -S . -B build
$ cmake --build build
```

## 起動方法

macOS:

```text
$ open build/qeyes.app
```

その他の環境:

```text
$ ./build/qeyes
```

## 基本操作

- 左ドラッグ: ウィンドウ移動
- 左ダブルクリック: 終了
- 右クリック: 外観設定ダイアログを開く
- macOSで最前面表示をOFFにした場合: Command-Tabで前面へ戻す。設定・色選択ダイアログが開いていれば、そのダイアログへ戻る

## 関連文書

- 現行の利用ガイド: [USER_GUIDE.md](USER_GUIDE.md) · [PDF](USER_GUIDE.pdf)
- docs の案内: `docs/README.md`
- 利用ガイド 1.0: [Markdown](docs/guides/USER_GUIDE-1.0.md) · [PDF](docs/pdf/USER_GUIDE-1.0.pdf)
- 利用ガイド 1.1: [Markdown](docs/guides/USER_GUIDE-1.1.md) · [PDF](docs/pdf/USER_GUIDE-1.1.pdf)
- 利用ガイド 1.2: [Markdown](docs/guides/USER_GUIDE-1.2.md) · [PDF](docs/pdf/USER_GUIDE-1.2.pdf)
- リリースノート 1.0: `docs/releases/ReleaseNote-1.0.md`
- リリースノート 1.1: `docs/releases/ReleaseNote-1.1.md`
- リリースノート 1.2: `docs/releases/ReleaseNote-1.2.md`
- 変更履歴: `docs/history/RELEASE_HISTORY.md`
