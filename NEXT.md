# NEXT

このファイルを読む、または更新する前に、`~/AGENTS.next.md` を読み、その指示に従うこと。
`~/AGENTS.next.md` が存在しない場合は、このファイルを整理・削除せず、利用者に確認すること。
このルールは、ユーザーから明示的な指示がない限り変更しない。
このファイルは、コピー先で次回再開に必要な最小限の情報へ置き換えて使う。

## 現在の状態

- 2026-12-21、Sites の配布資料を GitHub の `main`（`4d7e168`）と照合した。仕様先行型AI活用法、ChatInstructor 初版、Work Templates の12月9日版、Bruce Lee Quotes 1.1.0 は公開済み。マルチAIコーディネーターの外部公開は当面見送りとする。
  - 文書更新候補 `0.1.0-38bf9bfd88d1-001` は Sites の `b70cb5a` に収録済み。社内サーバーへの反映は利用者報告で確認した。配布URLからの取得・ハッシュ・アクセス範囲の確認結果は Sites の記録上、受領待ち。配布と検証の経緯は Sites の `reports/multi-ai-coordinator-docs-20261219/README.md` を参照する。
  - pooh.local で、共同編集者の権限確認（`19bf026`）を含むローカルの `main`（`ee88c32`）と `origin/main`（`4d7e168`）を統合した。12月21日に、統合コミット `fe0a83a` と GitHub の `main` が一致することを確認した。

- 2026-12-19、SitesからBruce Lee Quotes 1.1.0（`51a878b`）とChatInstructor初版（`1151749`）を取り込んだ。日英のツール索引と公開先対応表を更新した。
  - Bruce Lee QuotesはソースとmacOSユニバーサルDMG、Windows x64・ARM64 ZIP、日英の利用ガイドを収録した。[Bruce Lee Quotes](tools/brucelee/README.md)
  - ChatInstructorはプロトタイプのソース、操作画面2枚、日英の利用ガイドを収録した。[ChatInstructor](tools/chatinstructor/README.md)
  - 配布物5点をSitesと全バイト照合した。papi3のmacOS arm64・Qt 6.12.1で両ツールをビルドし、offscreenで起動を確認した。ChatInstructorのMOCが `/tmp` 経由で失敗する場合は、チェックアウトの近くにビルド先を置く。[検証記録](verification/sites-sync-20261219/README.md)

- 2026-12-11: papi3 で genpdf形式の公開原稿と既存PDFを調査し、単独PDFが未収録だった25件（計247ページ）をgenpdfで生成した。日英の利用ガイド等と索引を更新し、[日英の資料一覧](verification/english-publications/README.md) は190件となった。
  - Markdown702件のうちgenpdf形式181件を分類した。既存の単独・結合PDF、ZIP内PDFは保持し、雛形2件と記法検証用サンプル5件は配布物に追加しない。正本Sites・既存PDF・ZIP・原稿本文・実装は変更していない。
  - 既存PDF158件とZIP内の重複を除く34件をテキスト抽出で調査し、docs配下46件の表紙・冒頭92ページを描画確認した。利用者もデスクトップで全PDFを確認し、問題なしと報告した。既存PDFを再生成する必要はない。iPadで一時的に見えたフロントマターは再現できず、キャッシュの可能性はあるが原因は未確定。
  - 新規PDF全ページの描画・一覧確認、表紙のフロントマター非表示、追加リンク110件、差分の空白を確認した。生成・調査結果とSHA-256の一覧は [検証記録](verification/genpdf-audit-20261211/README.md) を参照する。
  - PDF・索引・検証記録・管理記録をコミット `cb6f11d` に保存した。12月19日にGitHubの `main` への反映を確認した。iPadで同じ表示が再発した場合は対象ファイルまたはURLを照合する。

- 2026-12-09、[Work Templates の12月9日版](https://github.com/Kenji-Sugita/qt-tools/tree/151d5a315b6a899cc4daf3cfbf983e78b2834920/workflows/work-templates) をコミット `151d5a3` で GitHub の `main` に公開した。ログインせずに取得した全17ファイルが公開コミットとバイト単位で一致し、日英のREADMEと利用ガイドで、既存案件を初めて整理する依頼例と以後の通常更新の方法が表示されることを確認した。
  - 次の改訂は、Sites の正本に変更が入ったときに [PUBLICATION_MAP.md](PUBLICATION_MAP.md) の対応表から再開する。今回の説明は[日本語の利用ガイド](workflows/work-templates/USER_GUIDE.md)と[英語の利用ガイド](workflows/work-templates/USER_GUIDE.en.md)を参照する。
  - 日英のテンプレート・改善履歴・README・利用ガイド・実践ガイドに、着手待ちの再開条件、版や日程が変わった際の旧指示の照合、検証詳細の参照方法を反映した。日本語の共通ルール・NEXTテンプレート・改善履歴と実践ガイドPDFは Sites の正本・配布版とバイト単位で一致した。実践ガイドは日英とも全22ページで、改訂箇所は9ページ。[テンプレートの改善履歴](workflows/work-templates/NEXT_HISTORY.md)

- 2026-12-09: GitHubの [Collaborators（Manage access）](https://github.com/Kenji-Sugita/qt-tools/settings/access) を所有者のログイン後に確認した。公開リポジトリーであり、直接アクセス権を持つ共同編集者は0人。一般利用者は閲覧・clone・Fork・Pull Requestによる変更提案ができるが、元のリポジトリーへ直接pushする権限は持たない。利用者も確認結果を了承した。
  - アクセス設定は変更していない。今回の確認は共同編集者の権限を対象とし、アプリ・デプロイキー等の別の認証経路の監査や実際の第三者によるpush試験は行っていない。必要になったときは同じ設定画面で最新状態を確認する。今回の確認に未完了の作業はない。

- 2026-12-08: papi3 で Sites 正本 `a8e9680` の新規資料 [未決事項を解消してから実行する――仕様先行型AI活用法](docs/development/spec-first-ai-workflow/README.md) を利用者の依頼により収録した。
  - 日本語PDFはSites配布版、日本語Markdownは制作元 `~/prj/ai/Human-in-the-loop/` から収録し、Sitesの検証記録のSHA-256と一致することを確認した。英語本文・PDFと日英READMEを追加し、文書一覧・開発カテゴリーの日英索引、PUBLICATION_MAP、英語版一覧（180件）を更新した。
  - 日英各13ページを全ページ描画・一覧確認し、英語版の図2件は拡大確認した。10章・表・図・プロンプトテンプレートの構成を照合し、追加リンクと差分の空白を確認した。詳細は [同期検証記録](verification/sites-sync-20261208/README.md)。Sites自体は変更していない。
  - GitHub の12月7日同期済みコミットと papi3 の移行記録をマージコミット `3fcfba3` に統合した。新規資料と管理記録は `a27dff4` に収録し、12月9日に GitHub の `main` がこのコミットを指すことを確認した。
  - Sitesの `102faf4` から `a8e9680` までの配布資料の更新は今回の新規資料のみで、既公開資料の追加同期は不要。未追跡 `release-order.txt` は対象外として保持する。

- 2026-12-07: Sites正本 `102faf4`（配布物の更新は `5c894d4`）から Work Templates の既公開資料を同期し、コミット `e2e0ad7` で GitHub の `main` へ反映した。
  - [work-templates](workflows/work-templates/README.md) の日英テンプレート・README・利用ガイド・改善履歴と、実践ガイドの英語原稿・日英PDFを更新した。複数ホスト間の引き継ぎで実機のホスト名を記録・照合し、バックアップの保存先・対象ホスト・確認日時を記録するルールを反映した。
  - 公開用の汎用コピー手順、既存の英訳・補足を保持した。実践ガイドの日本語PDFは正本からコピー、英語PDFは既存の生成手順で再生成した。未収録の利用ガイドPDF・ZIPやSitesのHTML・検索索引は追加していない。
  - pooh.local で正本との6ファイルの全バイト一致、ローカルリンク10件、日英PDF各22ページの全ページ描画・一覧確認と変更箇所（8ページ）の拡大確認、英語版の目次ページ番号、差分の空白を確認した。文書のみの更新のためツールの再ビルド・実機試験は行っていない。
  - push後にリモートの `main` とコミットの一致、およびログインせず取得した日英の共通ルール・NEXTテンプレート・実践ガイドPDFの計6ファイルの全バイト一致を確認した。公開済み資料の今回の同期に未完了はない。詳細は [同期検証記録](verification/sites-sync-20261207/README.md) と [PUBLICATION_MAP.md](PUBLICATION_MAP.md) を参照する。

- 2026-12-01: papi3 の作業場所を `~/prj/zenn/qt-tools` から `~/prj/qt-tools` へ移動した。今後は新しい場所から再開する。
  - `.git` を含めて移動し、Git管理データを除く3,625ファイルのSHA-256一致、HEAD `6140976` と未追跡 `release-order.txt` の保持を確認した。
  - 2つの既存worktreeは `git worktree repair` で参照を修復し、それぞれの共通Gitディレクトリーが移動先を指すことを確認した。
  - 親 `~/prj` の除外設定を移動先へ変更し、コミット `dcbbd3315` に保存した。Codexのプロジェクト設定、定期調査 `qt-ai` の参照先、シェルのPATHも更新した。PATHは現在の内部配置 `~/prj/qt-tools/tools/markdown/bin` を使う。
  - 設定のTOML解析、シェル構文、Gitの除外状態、差分の空白を確認した。ホーム配下の設定は今回の2リポジトリーのコミットには含まれない。移動だけでGitHubのURLや公開内容は変わらない。

- 2026-12-01 に英語版179件をコミット `22c96fb` で GitHub に公開し、リモートの `main` と一致することを確認した。両言語のトップ README から[日英の資料一覧](verification/english-publications/README.md)を開ける。
  - [NEXT.md 実践ガイドの英語原稿](workflows/work-templates/next_md_practice_guide.en.md)と[英語 PDF](workflows/work-templates/next_md_practice_guide.en.pdf)を追加した。英語 PDF は全体で74タイトル・77ファイル。Whiteboard とアプリ生成ワークフローが共有する3タイトルは両方の配布先に置いた。
  - 英語の配布 ZIP は QStringView、仕様三点セット、一般業務向け AI 練習帳、VuStereo の4件。残りの資料には、テンプレート、セミナーの進行資料、ツールの操作例・早見表などがある。
  - 対象179件の英語版がそろい、英語化に伴う文書・PDF・索引のリポジトリー内参照1,250件と、英語 ZIP 4件の CRC を確認した。
  - 公開後、Safari で英語 README から資料一覧をたどり、実践ガイドの英語 PDF の表紙「A Practical Guide to NEXT.md」が表示されることを確認した。ログインせずに取得した日英 README、資料一覧、英語 PDF の4ファイルは、コミット内の内容と全バイト一致した。

- 2026-11-29: Sites 正本 `618894e` から選定した3件を取り込み、日英 README・各索引・`PUBLICATION_MAP.md` を更新した。
  - [qjs](tools/qjs/README.md) を QML Tools に追加。配布 ZIP、ソース、JavaScript と QML のサンプル各10本、利用ガイドと比較資料の英訳を収録した。展開時の補正はテスト説明書の相対リンク1か所。macOS ARM64・Qt 6.12.0 でビルドし、統合テスト1件が成功した。
  - [QStringView と関連ビュー](docs/development/qstringview/README.md) は日本語原稿・PDF・配布 ZIP・章別サンプルを収録し、日英 README から案内した。同じ環境で第2〜14章のサンプル13本すべてをビルド・実行した。
  - [latest](tools/latest/README.md) を汎用コマンドラインツールに追加。実行ファイルと日本語ガイドを正本からコピーし、英語ガイドを追加した。実行権限、更新日時の順序・順位範囲・NUL 区切りなど11ケースを確認した。
  - 上記3件の配布ファイルを正本と照合し、収録資料と索引にある相対リンク235件の参照先を確認した。
  - コミット `f6eb2cd` に収録し、12月1日に GitHub の `main` と一致することを確認した。

- 2026-11-24: Sites正本 `618894e`（4ツールの配布更新は `9365591`）を公開用へ同期した。着手前にGitHubの `8f2f471` までfast-forwardし、対外紹介の記録を保持した。
  - qtcling・icpp・ObjectSelector・PropertyEditorのQt 6.12.0対応を反映。起動スクリプト、関連テスト、日英利用ガイド、日本語PDF、配布ZIPを更新した。製品版番号は維持。
  - Work Templatesの `next_md_practice_guide.pdf` を追加し、日英READMEから日本語PDFとして参照できるようにした。
  - 公開用の文書補正、icppの新しいQt Creatorガイド・管理記録、旧版ZIPを保持。qtclingはPDFを収録したため日英READMEのPDF案内を復元した。
  - 配布物26対応のSHA-256、ZIP4件のCRC、変更シェル7件の構文、既定キット選択・上書き5ケース、qtclingの設定と `--check` を確認。PropertyEditorはQt 6.12.0/macOS ARM64でビルドし、offscreen CTest 1件が成功した。リンク・コードフェンス・差分の空白も確認済み。
  - 検証の詳細と `/tmp` のビルドパス問題の回避は `verification/sites-sync-20261124/README.md`、正本との対応は同ディレクトリーの `manifest.json` を参照する。PDF全ページ表示・再生成、Cling/LLVM全体の再ビルド、対話GUI、Linux/Windows実機試験は未実施。
  - 同期内容と管理記録は `eeec651` に保存し、11月29日に GitHub の `main` と一致することを確認した。未追跡 `release-order.txt` は対象外。

- 2026-11-23: Qt GUIをClingから対話操作したいという公開の関心を調査し、qtclingの紹介文を作成した。古い投稿が中心で、現在の利用希望は未確認。
  - Mail.appにherrgahr向け「Qt + Cling today: qtcling, following your Qling demo」とjuangburgos向け「Using Qt from Cling: following up on your ROOT Forum question」の英文下書きを保存した。コード例、icpp・ObjectSelector・PropertyEditorの紹介、導入順序を含む。メールアドレスは未確認で宛先は空欄、メールは未送信。下書き本体はMail.appにあり、Gitには含まれない。
  - 利用者の投稿指示により、Safariからherrgahrの動画へ短い紹介コメントを `@picky2129` で投稿した。qtclingと補助ツールの概要、英語ガイドへのリンク、意見を求める文面を掲載。投稿後の画面表示を確認し、利用者も確認済み。[投稿済みコメント](https://www.youtube.com/watch?v=BrjV1ZgYbbA&lc=UgySfLATBLrNjF0UCjZ4AaABAg)。同じ紹介を重複投稿しない。
  - ROOT Forumは利用者から承認待ちとの報告あり。[juangburgosの質問](https://root-forum.cern.ch/t/how-to-include-qt-libraries/20587)への返信は未投稿。YouTubeへの投稿指示をROOT Forumへの投稿指示として扱わない。
  - 紹介内容を利用ガイド・CMake設定・icppのライブラリー探索処理と照合し、英語資料へのリンクを確認した。今回ツールのビルドやコード例の実行検証はしていない。紹介方針は `DECISIONS.md` 第14項を参照する。

- 2026-11-13: 利用者の「qt-toolsに公開」の依頼により、Sites `ee33ffd` の改訂10候補を追加収録した。
  - docsへ8資料群、toolsへfileservermcpとwarikanを追加。正本の原稿・PDF・ZIP35ファイルと、ZIP内39ファイルの内容一致を照合した（重複を除いた公開先70ファイル）。13 PDFは正本の既存配布物をそのままコピーし、公開用に再生成していない。
  - 一般業務向け練習帳は4冊・README・TRYOUT・ZIPを収録。社内向けQt関連業務練習帳は除外した。Codex安全利用は本編・Windows補足・紹介資料だけで、別のヒアリングPDF・codex.pdf・NEXT.pdfは収録しない。
  - Qt Creator MCPは19.0.0・macOS・旧HTTP+SSEの手順例。現行版の接続・操作を今回検証したとは扱わない。fileservermcpの教材上の制約、warikanの保存復元なしと過去の試行メモの位置付けを維持した。
  - 資料の日英README、索引・トップ、PUBLICATION_MAPを更新。ツール2件に英語利用ガイドを追加し、fileservermcpの82コード例はMermaidの翻訳ラベル以外を保持した。横断文書8資料群は日本語本文への英語案内であり、全文英訳ではない。
  - fileservermcpを別作業先でQt 6.12.0/macOS arm64によりビルドし、ループバック・ダミーファイルで13項目を確認。warikanは構文・Node.jsの7ロジック項目と永続化API検索を確認。ブラウザーGUI・別OS・実案件の効果測定は未実施。
  - `verification/next10-20261113/` に正本対応ハッシュ・ZIP照合・リンクとコードフェンスの確認・実行結果を保存。差分の空白は正本由来の空白と公開用の追加文書を区別する。SitesのHTML・作業記録・バックアップはコピーしない。既存のWhiteboard旧ワークフローも保持する。
  - 追加120ファイルは `3f68a99e322d5ed9c6f35eeb84e958314bba84e4` にコミットし、GitHub mainへpush済み。公開コミットとリモートmainの一致、公開HTTP48ファイルの全バイト／ハッシュ一致を確認した（`remote-verification.json`）。ブラウザー上のGitHub描画確認は未実施。この後続記録も公開用へ保存する。

- 2026-11-13: 利用者の依頼で、Sitesで見直したAI公開候補1～3を公開用へ追加した。
  - `docs/basics/markdown-for-ai/` と `docs/basics/ai-usage-tips/` に原稿・既存PDF、`docs/safety/personal-ai-usage-rules/` に原稿を収録。正本はSitesの `6846fa7` に保存済みの2026-11-13改訂版で、本文・PDFはバイト一致のコピーとする。
  - 各資料の日英README、カテゴリーと文書一覧・トップの日英索引、`PUBLICATION_MAP.md` を更新。日本語本文への英語案内であり、本文の英訳を追加したものではない。
  - 正本側ではPDF7ページと4ページの全ページ画像確認・通常サイト検査（表示664件、エラー0・警告1）を実施済み。この公開用作業ではPDFを再生成せず、同一性を照合する。
  - 原稿3件・PDF2件の正本とのバイト一致、変更・追加文書のローカルリンク139件、コードフェンス、公開内容、差分を確認した。利用者の指示によりコミットしGitHubの `main` へpushする。既存未追跡 `release-order.txt`、Sitesの作業記録・HTML・検査設定は収録しない。
  - Whiteboardの旧ワークフローは意図的な履歴保持として変更しない。Sites正本・他ツールの実装も今回変更しない。

- 2026-11-12: 利用者の依頼で、公開用リポジトリーを `tools/`（18件）、`workflows/`（3件）、`docs/`（7カテゴリー）へ再構成した。
  - トップREADMEを3系統への入口とし、既存の詳しい紹介・用途別一覧を各系統の日英READMEへ移した。文書カテゴリーは既存資料への索引で、新規候補10件の本文はまだ追加していない。
  - 移動した3,090ファイル中3,088件はGitの内容が同一。残る2件は参照修正のみで、実装・CMake・PDF・ZIPは保持した。正本は移動せず、対応は `PUBLICATION_MAP.md` に記録した。
  - 日英の一覧（18ツール・3ワークフロー）、新規案内のローカルリンク・見出し参照、既存ファイルの保持を確認した。既存の未解決Markdownリンク70件は増えていない。
  - macOS arm64 / Qt 6.11.2でAnker Layoutとicppを新配置からビルド。Anker Layoutのoffscreen CTest 1件、icppの統合・MCP・ソース構成CTest 3件がすべて成功した。全ツール・別OS・手動GUIを再検証したものではない。
  - 利用者からコミット・pushまで依頼された。構成変更と管理記録を `53da469` に保存し、GitHubの `main` へ反映した。既存の未追跡 `release-order.txt` は対象外として保持する。

- 2026-11-12: `work-templates` のトップ紹介と Anker Layout の公開を完了した。
  - トップの日英READMEへ「Featured: Work Templates」を追加し、3ファイルの役割、開始・更新・再開の流れ、人とAIの役割を説明した。コピー手順は既存ファイルを上書きしない案内を日英で揃えた。`c867697` でコミット・push済みで、SafariのGitHub画面でも追加節の表示を確認した。
  - 正本 `/Users/sugita/Sites/tools/anker-layout/anker-layout.zip` の27ファイルを `anker-layout/` に展開し、元ZIPも収録した。26ファイルはバイト一致し、`iccp/README.md` だけ公開用の相対パスと `go()` 呼び出しを含む手順へ調整した。実装・CMake・日本語利用ガイド・PDF・元ZIPは正本のまま保持した。
  - Anker Layoutの日英README、英語利用ガイド、対話操作例の英語READMEを追加。トップの日英READMEに「Qt Widgets Layouts」分類を設け、一覧は全21ツールになった。公開用補足と正本の扱いは `DECISIONS.md` 第10・11項を参照する。
  - macOS arm64 / Qt 6.11.2でライブラリー・6サンプル・テストの全体ビルドと `basic_form` 単体ビルドが成功。offscreenで実行したCTestは1ターゲットが成功し、その中の6振舞いテストと初期化・終了処理を合わせて8 passedだった。日英文書・リンク・配布物との対応・`git diff --check` も確認した。
  - Anker Layoutは `1b92fa2` でコミット・push済み。SafariでGitHubトップの分類と、`anker-layout/` のREADME・配布物の掲載を確認した。GUIの手動操作、対話REPLでの実行、別OS、PDF再生成・全ページ表示確認は未実施で、追加検証の条件は `backlog.md` を参照する。
  - この時点では管理記録更新は未コミット・未pushだった。後続の構成変更と合わせ、コミット・push依頼の対象に含めた。既存の未追跡 `release-order.txt` は対象外として保持する。

- 2026-11-12: 利用者の依頼で、トップの日英READMEに「Featured: App Generation Workflow」を追加した。
  - Safariの公開画面で `main` の最新コミット `db5f779` を確認。ローカルを `git fetch origin` とfast-forwardで同コミットへ更新してから、最新のワークフロー0.2.3を参照した。
  - Qt Cling／icppなどの紹介に続けて、要求整理から実装・テスト・設計文書化までの流れ、UC・UI・ビジネスレイヤーの三点セット、「ファイルを開く」の説明例、人とAIの役割、修正時の戻り先、始め方を追加した。
  - 独立レビューで原資料との整合と日英対応を確認。コピー元は内側の `app-generation-workflow/app-generation-workflow/`、コピー先は作業場所の `app-generation-workflow/` と明記した。紹介の継続方針は `DECISIONS.md` 第9項を参照する。
  - 参照したワークフロー本体のREADME・利用ガイド・`three_key_documents_workflow.md`・`review_and_rework.md` はSites正本とバイト一致を確認。今回の編集対象はトップREADME2件で、正本やワークフロー本体・PDF・ZIPは変更していない。
  - 追加節以外のREADME本文がHEADと一致すること、各READMEのローカルリンク26件、全20ツールの重複・欠落がないこと、コードフェンス、`git diff --check` を確認した。今回アプリ生成・ビルド・実機試験は行っていない。
  - 利用者のpush依頼を受け、README2件と管理記録2件を `8b4a325` でコミットし、GitHubの `main` へpushした。SafariでトップREADMEを再読込し、追加節・導入文・工程図・三点セットの表の表示を確認した。英語版も同コミットに収録したが、英語ページの描画確認は未実施。既存の未追跡 `release-order.txt` は変更せず保持した。

- 2026-11-09: 利用者の依頼で、Sites正本の更新をGitHub公開用へ同期した。着手時のローカルは古かったため、`git fetch origin` とfast-forwardでGitHubの `915e678` を取得してから比較した。
  - `work-templates/` の11月5日の更新はGitHubに反映済みで、今回の追加変更は不要。テンプレートと改善履歴はSites正本と一致し、公開用の汎用パス・英語版・ガイド補足は保持した。
  - `app-generation-workflow/` を0.2.3へ同期。レビュー・手戻り手順、記録テンプレート、事例文書、ガイドMD/PDFを反映し、既存の日英README・ガイドを整合した。
  - `whiteboard/whiteboard-app/` を配布中の1.3.0へ同期。通常保存・復元失敗の保護、保存再試行、終了確認、MCP保存状態、関連テストとガイドを反映し、新版のソースZIPを追加した。
  - `dateorder/` は11月8日の改訂ガイドMD/PDFと配布ZIP、`dtree/` は1.0.1の実装・版番号・履歴・ガイドMD/PDF・ZIPを反映。`qeyes/` はmacOS復帰処理と起動・操作説明を同期した。各英語ガイドも同じ差分に追随した。
  - `icpp/` はSitesの修復済み69ページPDFと配布ZIPを同期。旧ZIPとの内容差はPDF1件だけで、他の284ファイルは一致。実装とQt Creatorガイド0.3.1は保持した。
  - 正本ZIPと公開用の対応ファイルを全バイト照合し、ワークフロー38件・Whiteboard122件・dateorder4件・dtree5件・qeyes21件の一致、各ZIPのCRCを確認。PDF・配布ZIPは再生成せず正本を使用した。
  - macOS arm64 / Qt 6.12.0でWhiteboardとqeyesを公開用ツリーから一時ディレクトリーへビルド。WhiteboardはoffscreenでCTest 19件が成功。dtreeは構文・版表示・除外・件数上限・日時ソート・隠し項目・symlink非再帰・不正引数を確認。日英の変更箇所を独立レビューし、差分の空白も確認した。
  - qeyesのCommand-Tab・モーダルダイアログの実機操作、Windowsなど別OS、実ディスク障害、PDF再生成・全ページ目視を今回やり直したものではない。ワークフローの実案件での運用・自動反復も未検証。
  - Sitesの旧版ZIPにしかない差分、BOMのみの差分、未収録であるだけのPDFは追加しなかった。全20ツールの対応を確認した結果と、保留すべき版の差は `backlog.md` を参照。Sites自体と既存の旧版ZIPは変更していない。

- 2026-11-05: 正本 `/Users/sugita/Sites/work-templates` の更新を反映済み。`NEXT_HISTORY.md` と日英 README の案内は `192e712` に収録済み。
- 共通ルールの「作業の区切りでの案内」は、日本語版を `073c5ba`、英語版と日英利用ガイドを `192e712` で同期済み。
- 公開用の汎用コピー手順と既存の英語版・利用ガイドを維持した。改善履歴は新規プロジェクトへコピーするテンプレートには含めない。
- 今回の同期作業に未完了はない。未追跡の `release-order.txt` は今回の対象外として保持する。

- 2026-09-29: 日英 README の分類を各ツールの説明と照合し、全20ディレクトリーの掲載と日英の分類一致を確認した。
- 日英 README の分類整理を完了。WhiteboardApp を「Documents, Images and Diagrams」に配置し、「Presentation and Seminar Tools」から参照を追加した。汎用コマンドは「General-purpose Command-line Utilities」、デスクトップアクセサリーは「Desktop Accessories」に整理した。分類の判断理由は `DECISIONS.md` を参照する。
- 全20項目の重複・欠落がないこと、各項目のリンク先の存在、追加した分類内リンクの見出し、`git diff --check` を確認済み。今回の分類整理に未完了の作業はない。
- 以前未コミットだった README と `LaserPointer/` は追跡・コミット済み。今回の確認では、既存の未追跡ファイルは `release-order.txt` のみ。

- README.en.md を最新の README.md に沿って再翻訳し、Windows とコマンド系ツールの対象環境を反映済み。
- 日英 README に qmlprofileranalyzer の概要と利用ガイドへのリンクを追加済み。
- qmlprop と qmlprofileranalyzer を両 README の「QML Tools」にまとめた。
- README.en.md から直接リンクする日本語文書18件の英語版を作成し、リンク先を切り替え済み。icpp と VuStereo は既存の英語文書を利用する。
- 英語版の見出し構成、コードブロック、リンク先の存在、書式を確認済み。`tl` の日本語入力例は英語の説明を添えて保持した。
- 追加依頼により、英語版がなかった `USER_GUIDE.md` 8件に対応する `USER_GUIDE.en.md` を作成済み。対象は `cling`、`icpp`、`propertyeditor`、`qeyes`、`qmlprop`、`vu-stereo`、`whiteboard/app-generation-workflow`、`work-templates`。
- 追加8件も原文との見出し構成、コードブロック、画像・文書リンク、空白エラーを確認済み。`icpp` の日本語表示例・翻訳教材は英語の説明を添えて保持した。
- `qeyes/README.en.md` に英語利用ガイドへのリンクを追加済み。
- `work-templates` に `AGENTS.next.en.md`、`NEXT.en.md`、`DECISIONS.en.md`、`backlog.en.md` を追加済み。既存の日本語版とディレクトリー構成は保持した。
- `work-templates/README.en.md` の個人環境依存パスを除去済み。英語利用ガイドにも案内を追加した。コピー手順は日本語版に合わせて `WORK_TEMPLATES_DIR` で配置先を指定する方式へ更新し、作業対象のディレクトリーで英語版を標準ファイル名へコピーする。
- 英語テンプレート4件の見出し対応、README のリンク・コピー先、日本語版が未変更であること、空白エラーを確認済み。
- トップの日英 README の「Documentation」末尾に、ルート3ファイルが maintainer の実運用用コンテキストであること、複数ホスト・AI セッション間の共有のため Git 管理していること、再利用用テンプレートは `work-templates/` にあることを追記済み。
- 今回依頼された文書の英語化は完了。実装の変更はない。
- `work-templates/README.md` の個人環境依存パスはコミット `93b3f96` で汎用化済み。`WORK_TEMPLATES_DIR` に指定するのは `work-templates` ディレクトリーの配置先であることを明確にし、英語 README にも反映済み。

## 次にやること

- マルチAIコーディネーターは、社内配布の確認結果と試用で見つかった課題がそろった段階で、外部公開の準備を再検討する。判断基準は `DECISIONS.md` 第18項、確認項目は `backlog.md` の保留事項を参照する。
- Bruce Lee QuotesとChatInstructorは、公開先の配布リンクと配布物のハッシュを照合する。
- Work Templatesの次の改訂では、[公開中の版](https://github.com/Kenji-Sugita/qt-tools/tree/main/workflows/work-templates)とSitesの正本を照合し、日英のガイド・テンプレートへ更新内容を反映する。
- pooh.local では `~/prj/qt-tools` に移行済み。2026-12-21 に worktree の参照と親リポジトリーの除外設定を確認した。PATH・Codex 設定などに旧パスが残っていないかは未確認。

- ROOT Forumの承認後、利用者の依頼に応じてログイン・返信可否を確認し、juangburgos向け下書きを公開返信用に短縮する。実際の投稿は対象と文面に対する利用者の指示に従う。
- アプリ生成ワークフローと `work-templates` のトップREADMEでの紹介、Anker Layoutの公開はGitHubへ反映済み。
- 次の依頼時はGitの状態と該当ツールのSites正本を確認する。追加の実機・環境別検証を行う場合は `backlog.md` の条件を参照する。

## 未完了

- ROOT Forumへの紹介は承認待ちで未投稿。メール2通も宛先未確認のため未送信。YouTubeへの今回の紹介は完了。
- 未解決リンクなど既存の課題は [backlog.md](backlog.md) を参照する。

## 触るファイル

- 次の作業対象は追加依頼に応じて決める。現時点でREADMEや公開用ツール本体への未完了の編集はない。
- 新規候補を追加する場合は `docs/` の適切なカテゴリーを使う。公開済み資料の同期先は `PUBLICATION_MAP.md` を参照する。

## 注意

- README 更新時と翻訳文書の継続方針は `DECISIONS.md` を参照する。
- 翻訳は英語 README の直接のリンク先、利用ガイド8件、work-templates のテンプレート4件から始めた。12月1日に追加した補助文書・PDF・配布資料の範囲は[日英の資料一覧](verification/english-publications/README.md)で確認できる。
- `tools/whiteboard/app-generation-workflow/USER_GUIDE.en.md` は同じ場所の日本語原文（0.1.0）に対応する。別ディレクトリーの `workflows/app-generation-workflow/app-generation-workflow/USER_GUIDE.en.md`（0.2.3）とは版が異なる。
- `work-templates` の軽量な構成と英語版の配置・コピー時の命名方針は `DECISIONS.md` を参照する。日英 README のコピー例では、`WORK_TEMPLATES_DIR` を実際の `work-templates` ディレクトリーのパスへ置き換える。

## 関連ファイル

- `workflows/work-templates/NEXT_HISTORY.md`: 正本から取り込んだテンプレートの改善履歴。文中の Git コミット番号は正本側のリポジトリーを指す。
- `workflows/work-templates/README.md` / `workflows/work-templates/README.en.md`: 正本・コピーの位置付けと汎用コピー手順。
- `tools/anker-layout/README.md` / `tools/anker-layout/README.en.md`: 機能、通常・単体ビルド、サンプル、元配布物と公開用補足の案内。
- `tools/anker-layout/iccp/README.md` / `tools/anker-layout/iccp/README.en.md`: Qt Cling／icppでの対話操作例。`iccp/` は元配布物のディレクトリー名を保持している。

- `README.md` / `README.en.md`: リポジトリー全体の案内とツール一覧。
- 各ツールの `README.en.md` / `USER_GUIDE.en.md`、`tools/cling/README.en.txt`: 日本語文書に対応する英語版。
- `tools/qmlprofileranalyzer/USER_GUIDE.md` / `tools/qmlprofileranalyzer/USER_GUIDE.en.md`: QML Profiler トレース解析・比較・形式変換の利用方法。
- `DECISIONS.md`: 継続する判断、仕様、運用制約。
- `backlog.md`: 長期の残作業、問題点、保留事項。
