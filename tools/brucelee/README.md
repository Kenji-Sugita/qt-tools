# Bruce Lee Quotes

[English](README.en.md)

バージョン：1.1.0。変更点は [CHANGELOG.md](CHANGELOG.md) を参照してください。

Bruce Lee の短い引用と、出典に基づく編集要約を英語・日本語で表示する Qt Widgets アプリです。
「前へ」「次へ」で 90 件（短い引用50件・編集要約40件）を順番に表示し、末尾から先頭へ循環します。
起動時は最初の名言を表示します。通信は行いません。

## 直訳・意訳と解釈の切り替え

- 「直訳」で従来の日本語訳、「意訳」で背景や過程の解釈を含む日本語訳を表示します。
- 意訳には原文に明示されていない補足を含みます。本人の発言を復元したものではありません。
- 「解釈1」「解釈2」で異なる解釈を表示します。
- 要約項目では「日本語要約」と表示し、「意訳」ボタンは表示しません。
- 意訳を選んで要約項目へ進むと日本語要約を表示し、意訳のある引用項目へ戻ると意訳表示に戻ります。
- 直訳で意味が伝わる10件（6・12・16・18・23・26・35・36・47・49番）では意訳ボタンを無効化し、理由を表示します。
- 意訳表示中にこれらの項目へ移動すると直訳を表示し、意訳のある項目へ進むと意訳表示に戻ります。
- 全90項目に、それぞれ2通りの解釈を収録しています。
- 英語と出典は常に表示し、日本語部分の表示内容を切り替えます。
- 「前へ」「次へ」でも表示モードを維持します。起動時は直訳モードです。
- 長文は中央の領域をスクロールして読めます。

解釈は本アプリの編集案です。本人の意図を断定するものでも、公式見解でもありません。
要約項目の解釈は、その編集要約についての編集案です。
短い引用のうち40件の意訳は `idiomaticJapanese` に保持し、別の意訳が不要な10件は `nullptr` としています。編集要約40件の日本語はレビュー済みの文章に更新しています。
データの `interpretation1` と `interpretation2` に項目ごとの解釈を保持しています。

## ビルドと起動

Qt 6.3 以降（Widgets）、CMake 3.16 以降、C++17 コンパイラが必要です。

```sh
cmake -S . -B build -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x/macos
cmake --build build
open build/src/BruceLeeQuotes.app
```

`CMAKE_PREFIX_PATH` は利用環境の Qt インストール先に置き換えてください。
Qt が自動検出される環境では指定不要です。
Linux では `./build/src/BruceLeeQuotes`、Windows ではビルド先の
`BruceLeeQuotes.exe` を実行します（構成によって `Debug` / `Release` 配下）。
Qt Creator ではルートの `CMakeLists.txt` を開き、Qt 6 のキットで実行できます。

## 出典

英文は [Bruce Lee 公式サイト「The Philosophies」](https://brucelee.com/philosophies/)
および公式ポッドキャスト記事、下記の映画台詞の掲載資料からの短い抜粋です。各名言の出典名は画面に表示し、出典にマウスを重ねるとURLを表示します。
原文の一部を抜粋しているため、文頭が小文字の項目もあります。日本語は本アプリ独自訳で、公式訳ではありません。

ソースは `src/`、クラスのヘッダは `include/` に配置しています。

名言データは `src/quotes.h` に収録しています。英語・日本語訳・出典名・URLを一組で追加すると、表示件数は自動的に更新されます。

## 確認した出典

- [The Philosophies](https://brucelee.com/philosophies/)
- [#53 Meaning of Life](https://brucelee.com/podcast-blog/2017/6/28/53-meaning-of-life)
- [#69 The Easy Life](https://brucelee.com/podcast-blog/2017/10/25/69-the-easy-life)
- [#63 Research Your Own Experience](https://brucelee.com/podcast-blog/2017/9/12/63-research-your-own-experience)
- [#93 Conquer Yourself Part 2 – The Keys](https://brucelee.com/podcast-blog/2018/4/11/93-conquer-yourself-part-2-the-keys)
- [#82 How You Give](https://brucelee.com/podcast-blog/2018/1/23/82-how-you-give)
- [#52 Hack Away the Unessentials](https://brucelee.com/podcast-blog/2017/6/28/52-hack-away-the-unessentials)
- [#10 Simplicity, Directness, Freedom](https://brucelee.com/podcast-blog/2016/9/14/10-simplicity-directness-freedom)
- [#68 Defeat is a State of Mind](https://brucelee.com/podcast-blog/2017/10/18/68-defeat-is-a-state-of-mind)
- [#3 TAKE ACTION!](https://brucelee.com/podcast-blog/2016/7/27/3)
- [#81 Natural Action](https://brucelee.com/podcast-blog/2018/1/17/81-natural-action)
- [#96 5 Ways of Flow](https://brucelee.com/podcast-blog/2018/5/1/96-5-ways-of-flow)
- [#6 Goals, Mistakes, Success](https://brucelee.com/podcast-blog/2016/8/17/6-goals-mistakes-success)
- [#106 The Void](https://brucelee.com/podcast-blog/2018/7/10/106-the-void)
- [#78 Motivation When You’re Stuck](https://brucelee.com/podcast-blog/2017/12/27/78-motivation-when-youre-stuck)
- [#61 Confrontation](https://brucelee.com/podcast-blog/2017/8/30/60-confrontation)
- [#74 To Hell With Circumstances](https://brucelee.com/podcast-blog/2017/11/28/74-to-hell-with-circumstances)
- [#102 The Intelligent Mind](https://brucelee.com/podcast-blog/2018/6/13/102-the-intelligent-mind)
- [#92 Conquer Yourself Part 1 – The Fetters](https://brucelee.com/podcast-blog/2018/4/4/92-conquer-yourself-part-1-the-fetters)
- [#107 Obstacles in the Way](https://brucelee.com/podcast-blog/2018/7/17/107-obstacles-in-the-way)
- [#25 The Art of Dying](https://brucelee.com/podcast-blog/2016/12/21/25-the-art-of-dying)
- [#29 In My Own Process](https://brucelee.com/podcast-blog/2017/1/18/29-in-my-own-process)
- [#37 On Being Human](https://brucelee.com/podcast-blog/2017/3/14/37-a-human-being)

## 映画の台詞（5件）

既存40件の後に、Bruce Lee が演じた人物の台詞を追加しています。
本人の発言録と区別するため、出典欄に映画名・公開年・役名を表示します。

- 『燃えよドラゴン』（Enter the Dragon, 1973）：リーの台詞4件。
  照合先：[Movie Quotes の作品別台詞集](https://www.moviequotes.com/s-movie/enter-the-dragon/)。
- 『ドラゴン怒りの鉄拳』（Fist of Fury, 1972）：チェン・ジェンの台詞1件。
  照合先：[Criterion の作品解説](https://www.criterion.com/current/posts/7019-water-and-vessel-the-kung-fu-movies-of-bruce-lee)。
  英語表記は同記事の英訳に従っています。

映画本編の映像・音声との直接照合ではなく、上記の掲載資料で確認しています。
日本語は本アプリ独自訳で、公開版の日本語字幕・吹替台詞ではありません。
「技を持たないこと」は最高の技について問われた際の答えです。
『ドラゴン怒りの鉄拳』の台詞は、中国人への蔑称に抗議する場面のものです。

## 追加した本人の言葉（5件）

46〜50件目には、映画の台詞とは別に、公式記事で確認した本人の言葉を収録しています。
成功した人物をまねることについての発言と、自分自身であることへの問いを含みます。

- [#31 The Root](https://brucelee.com/podcast-blog/2017/2/1/31-the-root)：2件
- [#131 2019 Goals](https://brucelee.com/podcast-blog/2019/1/2/131-2019-goals)：2件
- [#8 Change](https://brucelee.com/podcast-blog/2016/8/31/8-change)：1件

収録内容は確認した資料に基づく選集であり、全発言を網羅したものではありません。

## 要約と調査範囲

51〜90件目は編集要約です。英語・日本語のどちらも原文そのものではありません。
画面には「要約 / Summary」と資料の種類を明記します。
公式ポッドキャスト記事の要約には司会者による解説も含みます。
本人の直接発言、司会者の解説、映画の役柄の台詞を同一視しないでください。
短い引用50件の英文と順序は維持しています。

調査範囲・資料の位置・項目別の根拠は [SOURCES.md](SOURCES.md) に記録しています。
新しい引用の追加時は `isSummary = false`（既定値）、要約は `true` を指定します。
`sourceKind` には公式記事・インタビュー掲載記録・映画台詞の掲載資料を指定します。

## 配布物

| 対象 | ファイル |
|---|---|
| macOS 14.4以降（Apple Silicon・Intel） | [ユニバーサルDMG](brucelee-1.1.0-macos-universal.dmg) |
| Windows x64 | [Windows x64 ZIP](BruceLeeQuotes-1.1.0-windows-x64.zip) |
| Windows ARM64 | [Windows ARM64 ZIP](BruceLeeQuotes-1.1.0-windows-arm64.zip) |
| ソースコード | [ソースZIP](brucelee-1.1.0-source.zip) |

インストール条件と操作は[利用ガイド](USER_GUIDE.md)を参照してください。4配布物の来歴と照合値は[配布マニフェスト](manifest.json)と[SHA-256一覧](SHA256SUMS.txt)にあります。配布元は `~/Sites/tools/brucelee/` です。
