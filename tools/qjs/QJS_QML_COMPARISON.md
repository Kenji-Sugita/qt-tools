<!--
genpdf --title 'qjs と QML JavaScript の違い' --author='(株)SRA' QJS_QML_COMPARISON.md
-->

# 1. 結論

`qjs` で使う JavaScript と、Qt QML 内で使う JavaScript は、**言語の土台は近いが、実行環境は同じではありません**。

- どちらも Qt の JavaScript エンジン系を使います
- ただし `qjs` の既定動作は `QJSEngine` を使う REPL です
- `--engine qml` を付けると `QQmlEngine` ベースでも確認できます
- QML 内の JavaScript は `QQmlEngine` と QML オブジェクト・バインディングの文脈で動きます

そのため、**文法や基本演算はかなり共通**ですが、**見えるオブジェクト、使える API、評価のされ方**が異なります。

現在の `qjs` は、次の 2 つの使い方を持ちます。

- 既定の `QJSEngine` ベース REPL
- `--engine qml` で起動し、`.load file.qml` や `.qmlopen file.qml` で QML オブジェクトを生成して確認するモード

# 2. ひと目で分かる違い

| 観点 | `qjs` | QML 内の JavaScript |
|---|---|---|
| 主な用途 | JavaScript や QML 断片を対話的に確認する | UI 記述、バインディング、シグナル処理 |
| 実行エンジン | 既定は `QJSEngine`、`--engine qml` で `QQmlEngine` | `QQmlEngine` 上の JavaScript |
| 実行方式 | REPL で明示的に評価。`--engine qml` では QML オブジェクト生成も可能 | バインディングやハンドラが必要時に評価 |
| 見えるオブジェクト | 既定はグローバルオブジェクト中心。`--engine qml` では読み込んだ QML の `objectName` 付きオブジェクトを参照可能 | QML の `id`、プロパティ、`parent`、`model` などの文脈を参照可能 |
| QML 要素へのアクセス | 既定ではできない。`--engine qml` で読み込んだオブジェクトにはアクセスできる | できる |
| `import QtQuick` | 使えない | 使える |
| `console.log()` | 使える | 使える |
| ブラウザ DOM / Node.js API | 使えない | 使えない |
| プロパティ束縛 | 既定ではない。`--engine qml` で読み込んだ QML 内ではある | ある |
| 再評価の契機 | Enter や `.run`。QML ロード後は `.qmlset` や関数呼び出しで結果を確認可能 | 依存プロパティ変更時に自動再評価 |

# 3. 共通する部分

`qjs` と QML JavaScript で共通しているのは、主に「JavaScript の基本部分」です。

- 数値、文字列、配列、オブジェクト、関数といった基本データ型
- `if`、`for`、`while`、`switch` などの基本構文
- 算術演算、比較演算、論理演算
- 関数定義、クロージャ、スコープといった基本概念

たとえば次のようなコードは、どちらでもほぼ同じ感覚で読めます。

```javascript
function add(a, b) {
    return a + b;
}

console.log(add(1, 2));
```

# 4. 違いの本質

## 4.1 `qjs` は素の JavaScript 評価に近い

この `qjs` は既定では `QJSEngine` を直接使って JavaScript を評価するツールです。ここでは QML コンポーネントやオブジェクト文脈は存在しません。

たとえば `qjs` では次のような QML 前提の参照はできません。

```javascript
button.text
parent.width
model.name
```

これらは QML のオブジェクト文脈があって初めて意味を持つためです。

ただし現在の `qjs` では、`--engine qml` を付けて起動し、`.load file.qml` または `.qmlopen file.qml` を使うと、QML オブジェクトを生成して確認できます。つまり、既定モードと `qml` モードでは到達できる範囲が違います。

## 4.2 QML JavaScript は QML の文脈に埋め込まれている

QML では JavaScript が単独で存在するのではなく、QML のプロパティ、オブジェクト階層、シグナル、バインディングの中で使われます。

```qml
Rectangle {
    width: parent.width / 2

    MouseArea {
        anchors.fill: parent
        onClicked: {
            console.log(parent.width)
        }
    }
}
```

この例では JavaScript が QML オブジェクトの文脈で実行されるため、`parent` をそのまま参照できます。

現在の `qjs --engine qml` では、この文脈を完全に QML アプリそのままの形で再現するわけではありませんが、QML ファイルを読み込んでルートオブジェクトを生成し、`objectName` 経由でプロパティやメソッドを確認できます。また、`context property` の注入や、`.qmlexpr` による式確認もできます。

## 4.3 QML にはプロパティ束縛がある

QML JavaScript の大きな特徴は、式が一度評価されて終わりではなく、**依存先が変わると再評価される**点です。

```qml
Text {
    text: slider.value.toFixed(1)
}
```

この `text:` の式は、`slider.value` が変わるたびに再評価されます。既定の `qjs` にはこのようなプロパティ束縛の仕組みはありません。

一方で `qjs --engine qml` で QML を読み込んだ場合は、生成された QML オブジェクト内のバインディングは働きます。たとえば `.qmlset root width 100` のように値を書き換えた後、`.qmlget label text` で追従結果を確認できます。

# 5. 具体例

## 5.1 `qjs` ではそのまま使える例

```javascript
let total = 0;
for (let i = 0; i < 3; ++i) {
    total += i;
}
console.log(total);
```

これは通常の JavaScript として評価できます。

## 5.2 QML では意味があるが `qjs` では使えない例

```qml
Text {
    id: label
    text: parent.title
}
```

ここでの `parent` や `label` は QML オブジェクトの関係から提供される名前です。既定の `qjs` にそのまま持ち込んでも動きません。

ただし `qjs --engine qml` でこの QML を読み込めば、`parent` を使うバインディング自体は成立します。外から参照するときは `id` ではなく `objectName` を使います。

## 5.3 同じ見た目でも評価タイミングが異なる例

QML:

```qml
Rectangle {
    width: sourceItem.width * 2
}
```

`sourceItem.width` が変わると `width` も追従します。

`qjs`:

```javascript
let width = sourceItem.width * 2;
```

こちらは代入時に一度計算されるだけで、自動追従はしません。

# 6. API の違い

## 6.1 どちらにもブラウザ API や Node.js API はない

`qjs` も QML JavaScript も、ブラウザの JavaScript ではありません。そのため次のようなものは前提にできません。

- `window`
- `document`
- DOM API
- Node.js の `fs`、`process`、`require`

## 6.2 `qjs` で見えるもの

この `qjs` 実装では、既定モードでは `QJSEngine` の拡張として少なくとも次が入っています。

- `console`
- `gc()`
- `global`

つまり、QML 固有の補助機能ではなく、REPL として試しやすい最小限のグローバル環境が中心です。

`--engine qml` では、これに加えて次のような確認ができます。

- `.load file.qml` または `.qmlopen file.qml` による QML オブジェクト生成
- `.qmlget` / `.qmlset` / `.qmlcall` / `.qmlexpr` による確認
- `.qmlcontext` / `.qmlcontextload` による context property 注入
- `.qmlobjects` による `objectName` 一覧
- `.reset` によるセッション初期化

## 6.3 QML で見えるもの

QML JavaScript では、QML 側から多くの名前や機能が文脈依存で入ります。

- `id` で名前付けしたオブジェクト
- `parent`
- `model`
- コンポーネントのプロパティ
- シグナルハンドラ内の引数
- `import` した QML モジュールに由来する型や機能

この差が、実用上いちばん大きい違いです。

# 7. 使い分け

`qjs` が向いているのは次のような用途です。

- JavaScript の文法確認
- 小さな関数や処理の試作
- `QJSEngine` での評価結果の確認
- QML に入れる前のロジックの切り出し確認
- QML ファイルを軽くロードして、バインディングや関数を局所確認すること

QML 内の JavaScript が向いているのは次のような用途です。

- プロパティ束縛
- UI の状態に応じた値計算
- シグナルハンドラの処理
- QML オブジェクト同士を参照する処理

# 8. 実務上の見方

実務上は、次のように考えると分かりやすくなります。

- **純粋な JavaScript の書き方を試す**なら既定の `qjs`
- **QML 文脈の局所確認をしたい**なら `qjs --engine qml`
- **実際の UI やアプリ全体で成立するか確かめる**なら本物の QML アプリ上で確認

特に、次のコードは既定の `qjs` で確認しても QML でそのまま通る保証はありません。

- `id` を参照するコード
- `parent` や `model` を参照するコード
- プロパティ束縛に依存するコード
- QML のシグナルハンドラ前提のコード

# 9. まとめ

`qjs` と QML JavaScript は、**同じ JavaScript 系の知識を多く共有できる**一方で、**ホスト環境が違うため同一視はできません**。

短く言えば、次の理解が実用的です。

- 文法や基本ロジックはかなり近い
- 使える API と名前解決は違う
- QML にはバインディングとオブジェクト文脈がある
- `qjs` は既定では QML を持たない `QJSEngine` ベースの確認用環境である
- `qjs --engine qml` では QML ファイルを読み込み、`objectName` や `context property` を使って局所的な確認ができる
- ただし `id`、`modelData`、delegate 文脈、画面全体の挙動まで完全に再現する道具ではない
