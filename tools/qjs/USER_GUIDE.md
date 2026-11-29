---
genpdf:
  Format: book
  Title: QJS 利用ガイド
  Subtitle: 1.0 版
  Author: (株) SRA
---

# 1. 概要

`qjs` は、Qt の `QJSEngine` または `QQmlEngine` を使って JavaScript を対話的に試せる REPL です。

このガイドでは、単に `qjs` のコマンドを説明するのではなく、**`qjs` で作った JavaScript を QML で使う**という観点で使い方を整理します。

前提として重要なのは次の点です。

- `qjs` と QML は、JavaScript の基本部分を多く共有します
- ただし実行環境は同じではありません
- そのため、**QML に依存しない純粋なロジックを `qjs` で作る**のが基本です

`qjs` は、QML の UI やバインディングを再現する道具ではなく、**QML に持ち込む前の JavaScript ロジックを試す道具**として使うのが適しています。

# 2. `qjs` で作ったものは QML で使えるか

答えは、**ものによる**です。

そのまま流用しやすいのは次のようなコードです。

- 計算処理
- 文字列処理
- 配列やオブジェクトの整形
- 入力値から出力値を返す純粋な関数

一方で、そのままでは流用しにくいのは次のようなコードです。

- `parent`、`model`、`id` など QML 文脈を前提にしたコード
- プロパティ束縛の再評価を前提にしたコード
- REPL で手動実行することを前提にしたコード
- `qjs` のコマンド操作そのもの

つまり、`qjs` は **QML 用の JavaScript モジュールの中身を育てる場所** と考えると分かりやすくなります。

# 3. 基本方針

QML で再利用しやすくするには、`qjs` では次の方針で書きます。

- 関数の入力を引数で受け取る
- 結果を戻り値で返す
- 外部状態への依存を減らす
- QML オブジェクト名を直接参照しない

よい例:

```javascript
function fullName(firstName, lastName) {
    return (firstName + " " + lastName).trim();
}
```

この関数は、`qjs` でも試せて、QML 側からも呼びやすい形です。

避けたい例:

```javascript
function fullName() {
    return userModel.firstName + " " + userModel.lastName;
}
```

この形だと、`userModel` が何かに依存するため、`qjs` では試しにくく、QML でも再利用範囲が狭くなります。

# 4. 起動

通常は `QJSEngine` で起動します。

```text
$ qjs
>
```

QML に近いエンジンで確認したい場合は、`QQmlEngine` に切り替えて起動できます。

```text
$ qjs --engine qml
>
```

`>` が入力待ちのプロンプトです。

# 4.1 QML 文脈を使った確認

`--engine qml` で起動した場合は、QML ファイルを読み込んでオブジェクト文脈を確認するコマンドも使えます。

```text
> .load examples/qml/01_width_binding.qml
Loaded QML root: root (QQuickItem_QML_0)
> .qmlget label text
wide
> .qmlset root width 100
ok
> .qmlget label text
narrow
> .qmlcall root doubledWidth()
200
```

ここでオブジェクト指定に使う名前は、QML の `id` ではなく `objectName` です。

`.load` 用の JavaScript サンプルは `examples/qjs/`、QML 文脈確認用のサンプルは `examples/qml/` にあります。

QML アプリ開発支援として、次のような確認もできます。

```text
> .qmlcontext userName "Ada"
Set context property: userName
> .load examples/qml/06_nested_object_lookup.qml
Loaded QML root: root (QQuickItem_QML_0)
> .qmlobjects
root (QQuickItem_QML_0)
panel (QQuickItem)
message (QQuickText)
```

- `.qmlcontext <name> <value>` で QML へ context property を渡せます
- `.qmlcontexts` で現在の context property を確認できます
- `.qmlcontextclear [name]` で 1 件または全件を削除できます
- `.qmlobjects` で読み込まれた `objectName` 付きオブジェクトを一覧できます
- `.qmlexpr` では `root` に加えて、`objectName` が JavaScript 識別子として有効なオブジェクトを名前で参照できます

QML ファイルは `.qmlopen` でも開けますが、`--engine qml` では `.load file.qml` でも同じように読み込めます。

はじめに同梱サンプルを確認したい場合は、次のコマンドが使えます。

```text
> .examples
[qjs]
  examples/qjs/01_basic_math.js
...
[qml]
  examples/qml/01_width_binding.qml
...
```

# 5. まず試すべき最小例

QML に持っていく前提なら、まずは小さな関数を `qjs` で作って試します。

```text
> function fullName(firstName, lastName) {
>     return (firstName + " " + lastName).trim();
> }
>
undefined
> fullName("Ada", "Lovelace")
>
Ada Lovelace
```

ここで確認したいのは次の点です。

- 文法が正しいか
- 戻り値が期待通りか
- 入力を変えたときの振る舞いが安定しているか

このような関数は、あとで `.save` して QML から使う形にしやすくなります。

# 6. QML で使いやすいコードの作り方

## 6.1 まず `qjs` で関数を作る

たとえば表示用のラベルを組み立てる関数を作ります。

```text
> function statusLabel(count, isActive) {
>     return (isActive ? "Active" : "Inactive") + " (" + count + ")";
> }
>
undefined
> statusLabel(3, true)
>
Active (3)
```

## 6.2 ファイルへ保存する

```text
> .save status.js
Saved: status.js
```

保存されるのは、編集バッファに入っている JavaScript です。

## 6.3 QML 側で呼び出す

QML では、たとえば次のように JavaScript ファイルの関数として使う形が考えられます。

```qml
import QtQuick
import "status.js" as Status

Text {
    text: Status.statusLabel(3, true)
}
```

このとき、`qjs` で試したロジック部分をそのまま使いやすくなります。

# 7. `qjs` で試してよいもの、QML で確認すべきもの

## 7.1 `qjs` で試してよいもの

- 整形関数
- 入力チェック関数
- 集計処理
- 値変換処理
- ソートや抽出などの配列処理

例:

```javascript
function clamp(value, min, max) {
    return Math.max(min, Math.min(max, value));
}
```

## 7.2 QML で確認すべきもの

- `parent`、`children`、`id` に依存する処理
- `model` に依存する処理
- シグナルハンドラの中での振る舞い
- プロパティ束縛としての再評価
- UI オブジェクトの生成や参照

例:

```qml
Text {
    text: parent.width > 100 ? "wide" : "narrow"
}
```

このような式は QML の文脈に依存するため、`qjs` だけで確認しても十分ではありません。

# 8. 基本的な使い方

## 8.1 1行の式を実行する

```text
> 1 + 2
>
3
```

入力後、空行を送ると現在の入力ブロックが評価されます。

## 8.2 複数行のコードを実行する

```text
> function add(a, b) {
>     return a + b;
> }
>
undefined
> add(1, 2)
>
3
```

- 入力した行は現在の入力ブロックにたまります
- 空行を送ると、その入力ブロックが評価されます
- 成功すると、その内容は編集バッファへ取り込まれます

# 9. 重要な考え方

## 9.1 編集バッファ

`qjs` には、現在見えているコード全体を表す「編集バッファ」があります。

編集バッファには次が含まれます。

- すでに評価済みで確定したコード
- まだ空行で確定していない現在の入力ブロック

`.show` や `.save` を使うときは、この編集バッファ全体を対象にしていると考えると分かりやすくなります。

## 9.2 セッション

通常入力で評価したコードや `.load` で読み込んだコードは、現在の JavaScript セッションに残ります。

そのため、関数を一度定義すれば、同じセッション中で何度でも試せます。

## 9.3 QML 再利用の観点での注意

セッションに残って動いているからといって、そのまま QML 再利用しやすいとは限りません。

大事なのは次の点です。

- 依存する入力が明示されているか
- 単体の関数として切り出せるか
- 保存したときに `.js` として読みやすい形になっているか

# 10. コマンド一覧

| コマンド | 短縮形 | 説明 |
|---|---|---|
| `.help` | `.h`, `.?` | ヘルプを表示します |
| `.examples [qjs|qml]` |  | 同梱サンプルを一覧表示します |
| `.edit` | `.e` | 編集バッファを外部エディターで開き、閉じた後に全体を最初から再評価します |
| `.show [range]` | `.sh` | 編集バッファを行番号付きで表示します |
| `.run` | `.r` | 編集バッファ全体を最初から再評価します |
| `.discard` | `.d` | 編集バッファと現在の入力ブロックを消去します。JavaScript セッション自体は初期化しません |
| `.open <file>` | `.o <file>` | ファイル内容で編集バッファを置き換えます。評価はしません |
| `.load <file>` | `.l <file>` | JavaScript ファイルは現在のセッションへ評価します。`--engine qml` で `.qml` を指定した場合は QML ファイルとして読み込みます |
| `.save [file]` | `.s [file]` | 編集バッファを保存します |
| `.reset` |  | JavaScript セッション、QML ランタイム、編集バッファを初期状態に戻します |
| `.quit` | `.q` | 終了します |

`--engine qml` のときは、次のコマンドも使えます。

| コマンド | 説明 |
|---|---|
| `.qmlopen <file>` | QML ファイルを読み込んでルートオブジェクトを生成します |
| `.qmlreload` | 現在読み込んでいる QML ファイルを再読み込みします |
| `.qmlroot` | 現在のルートオブジェクトを表示します |
| `.qmlobjects` | 読み込まれた `objectName` 付きオブジェクトを一覧表示します |
| `.qmlget <object> <property>` | QML オブジェクトのプロパティ値を読みます |
| `.qmlset <object> <property> <value>` | QML オブジェクトのプロパティ値を書き換えます |
| `.qmlcall <object> <method(args)>` | QML オブジェクト上の関数を呼びます |
| `.qmlexpr <expr>` | QML ルート文脈で式を評価します |
| `.qmlcontext <name> <value>` | 次回ロード時に使う context property を設定します |
| `.qmlcontextload <file>` | JSON ファイルから context property を一括設定します |
| `.qmlcontexts` | 設定済みの context property を表示します |
| `.qmlcontextclear [name]` | context property を 1 件または全件削除します |

# 11. QML 再利用のためのコマンド活用

## 11.1 `.show`

編集バッファを行番号付きで確認します。

```text
> .show
```

QML に持ち込む前に、余計な試行コードが残っていないか確認するのに向いています。

## 11.2 `.edit`

編集バッファを外部エディターで開きます。

```text
> .edit
```

QML に持ち込む `.js` ファイルとして整える直前の仕上げに向いています。

エディターを閉じると、編集後の内容で**編集バッファ全体を最初から再評価**します。単に表示や保存をするだけではなく、`.run` に近い動作も同時に行う点に注意してください。

再評価に失敗した場合でも、**表示中の編集バッファは編集後の内容に置き換わったまま**です。一方で JavaScript セッションは成功した時点の状態のままなので、表示中のコードとセッション状態が一時的にずれることがあります。

エディターの選択順は次の通りです。

1. `QJS_EDITOR`
2. `VISUAL`
3. `EDITOR`
4. `vim`

## 11.3 `.save [file]`

編集バッファをファイルへ保存します。

```text
> .save util.js
Saved: util.js
```

QML で使い回したい関数群を `.js` として切り出すときの中心になるコマンドです。

## 11.4 `.open <file>`

ファイル内容で編集バッファを置き換えます。評価はしません。

```text
> .open util.js
Loaded into edit buffer: util.js
```

既存の JavaScript ファイルを見直して、QML 向けに整理したいときに使えます。

## 11.5 `.load <file>`

ファイルを現在のセッションへ追加評価し、その内容で編集バッファを置き換えます。

```text
> .load util.js
undefined
```

保存済みの関数群を読み込み、動作確認したいときに向いています。

`--engine qml` では、QML ファイルを直接読み込む用途にも使えます。

```text
> .load examples/qml/01_width_binding.qml
Loaded QML root: root (QQuickItem_QML_0)
> .qmlget label text
wide
```

この場合、JavaScript 評価ではなく QML オブジェクトの生成が行われます。

## 11.6 `.run`

編集バッファ全体を最初から再評価します。

```text
> .run
```

QML へ渡す前に、ファイル全体として評価できるかを確認する用途に向いています。

## 11.7 `.discard`

編集バッファと現在の入力ブロックを消去します。

```text
> .discard
Edit buffer cleared.
```

ただし、消えるのは**見えている編集内容だけ**です。すでに評価済みの関数や変数は JavaScript セッションに残るため、クリーンな状態からやり直したい場合は `qjs` を再起動してください。

## 11.8 `.reset`

JavaScript セッション、QML ランタイム、編集バッファをまとめて初期化します。

```text
> .reset
Session reset.
```

純粋に最初からやり直したい場合は、`.discard` より `.reset` のほうが適しています。

## 11.9 `.examples [qjs|qml]`

同梱サンプルを一覧表示します。

```text
> .examples qml
[qml]
  examples/qml/01_width_binding.qml
  examples/qml/02_parent_child.qml
```

引数を省略すると `qjs` と `qml` の両方を表示します。

# 12. 実践例

## 12.1 `qjs` で関数を作る

```text
> function priceWithTax(price, rate) {
>     return Math.round(price * (1 + rate));
> }
>
undefined
> priceWithTax(100, 0.1)
>
110
```

## 12.2 保存する

```text
> .save price.js
Saved: price.js
```

## 12.3 QML から使う

```qml
import QtQuick
import "price.js" as Price

Text {
    text: Price.priceWithTax(100, 0.1)
}
```

この流れなら、ロジックを `qjs` で先に固めてから、QML 側へ持ち込めます。

## 12.4 QML 文脈を確認する

```text
$ qjs --engine qml
> .qmlcontext userName "Ada"
Set context property: userName
> .load examples/qml/06_nested_object_lookup.qml
Loaded QML root: root (QQuickItem_QML_0)
> .qmlget message text
Hello, Ada
> .qmlobjects
root (QQuickItem_QML_0)
panel (QQuickItem)
message (QQuickText)
> .qmlexpr message.text
Hello, Ada
```

この流れでは、context property の注入、QML オブジェクトの探索、バインディング結果の確認をまとめて行えます。

context property を JSON でまとめて読み込みたい場合は、次のようにします。

```text
> .qmlcontextload values.json
Loaded 2 context properties from values.json
> .qmlcontexts
userName = Ada
theme = light
```

`values.json` の先頭はオブジェクトである必要があります。

# 13. 避けたほうがよい進め方

次のような書き方は、`qjs` では一時的に試せても、QML 再利用の観点では扱いづらくなります。

- グローバル変数に強く依存する
- 入力値を引数で受けず、外部状態に直接依存する
- テスト用のその場コードと再利用したい関数を混在させる
- UI オブジェクト前提の名前をロジック層に持ち込む

避けたい例:

```javascript
let currentRate = 0.1;

function priceWithTax(price) {
    return Math.round(price * (1 + currentRate));
}
```

この形より、次の形のほうが QML に持ち込みやすくなります。

```javascript
function priceWithTax(price, rate) {
    return Math.round(price * (1 + rate));
}
```

# 14. まとめ

`qjs` は、QML そのものを再現する道具ではありませんが、**QML で使う JavaScript ロジックを先に作る道具**としては有効です。

実用上は、次の使い分けが基本になります。

- `qjs` では純粋な関数を作って試す
- `.save` で `.js` ファイルとして切り出す
- QML では UI 文脈やバインディングと組み合わせて使う

この前提で使うと、`qjs` は「QML に持ち込む前の JavaScript 作業台」として機能します。
