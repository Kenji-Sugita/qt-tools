# Sites正本・公開先・旧配置の対応 / Publication Map

正本は `~/Sites`、このリポジトリーはGitHub公開用です。正本は今回移動しません。
The canonical sources remain in `~/Sites`; this repository holds the public distribution.

| Sites source (relative to ~/Sites) | Published directory | Previous directory |
|---|---|---|
| `tools/LaserPointer/` | [tools/LaserPointer/](tools/LaserPointer/) | `LaserPointer/` |
| `technical-document/ai-cmake/` | [workflows/ai-cmake/](workflows/ai-cmake/) | `ai-cmake/` |
| `tools/anker-layout/` | [tools/anker-layout/](tools/anker-layout/) | `anker-layout/` |
| `technical-document/app-generation-workflow/` | [workflows/app-generation-workflow/](workflows/app-generation-workflow/) | `app-generation-workflow/` |
| `tools/qtcling/` | [tools/cling/](tools/cling/) | `cling/` |
| `tools/cutter/` | [tools/cutter/](tools/cutter/) | `cutter/` |
| `tools/dateorder/` | [tools/dateorder/](tools/dateorder/) | `dateorder/` |
| `tools/dtree/` | [tools/dtree/](tools/dtree/) | `dtree/` |
| `tools/icpp/` | [tools/icpp/](tools/icpp/) | `icpp/` |
| `tools/genpdf/` | [tools/markdown/](tools/markdown/) | `markdown/` |
| `tools/now/` | [tools/now/](tools/now/) | `now/` |
| `tools/objectselector/` | [tools/objectselector/](tools/objectselector/) | `objectselector/` |
| `tools/propertyeditor/` | [tools/propertyeditor/](tools/propertyeditor/) | `propertyeditor/` |
| `tools/qeyes/` | [tools/qeyes/](tools/qeyes/) | `qeyes/` |
| `tools/qmlprofileranalyzer/` | [tools/qmlprofileranalyzer/](tools/qmlprofileranalyzer/) | `qmlprofileranalyzer/` |
| `tools/qmlprop/` | [tools/qmlprop/](tools/qmlprop/) | `qmlprop/` |
| `tools/seminartimer/` | [tools/seminartimer/](tools/seminartimer/) | `seminartimer/` |
| `tools/tl/` | [tools/tl/](tools/tl/) | `tl/` |
| `tools/vu-stereo/` | [tools/vu-stereo/](tools/vu-stereo/) | `vu-stereo/` |
| `tools/whiteboard/` | [tools/whiteboard/](tools/whiteboard/) | `whiteboard/` |
| `work-templates/ + tools/work-templates/` | [workflows/work-templates/](workflows/work-templates/) | `work-templates/` |
| `technical-document/threekeydoctolargesystem/` | [docs/development/three-key-documents/](docs/development/three-key-documents/) | 新規 / New |
| `technical-document/tech-seminar/next-md/` | [docs/seminars/next-md/](docs/seminars/next-md/) | 新規 / New |
| `technical-document/ai-assisted-book-writing/` | [docs/practice/ai-assisted-book-writing/](docs/practice/ai-assisted-book-writing/) | 新規 / New |
| `technical-document/markdown/` | [docs/basics/markdown-for-ai/](docs/basics/markdown-for-ai/) | 新規 / New |
| `technical-document/ai-usage-tips/` | [docs/basics/ai-usage-tips/](docs/basics/ai-usage-tips/) | 新規 / New |
| `technical-document/codex/` | [docs/safety/personal-ai-usage-rules/](docs/safety/personal-ai-usage-rules/) | 新規 / New |
| `technical-document/prompt_tips/` | [docs/basics/prompt-tips/](docs/basics/prompt-tips/) | 新規 / New |
| `technical-document/how-we-use-ai-general/` | [docs/practice/ai-workbook-general/](docs/practice/ai-workbook-general/) | 新規 / New |
| `technical-document/slide_for_ai/` | [docs/practice/ai-presentations/](docs/practice/ai-presentations/) | 新規 / New |
| `technical-document/codex-safe-work-guide/` | [docs/safety/codex-at-work/](docs/safety/codex-at-work/) | 新規 / New |
| `technical-document/apply-workflow-to-waterfall/` | [docs/development/waterfall-ai-workflow/](docs/development/waterfall-ai-workflow/) | 新規 / New |
| `technical-document/ai-codegen-reproducibility/` | [docs/development/ai-codegen-reproducibility/](docs/development/ai-codegen-reproducibility/) | 新規 / New |
| `technical-document/qtcreator-mcp/` | [docs/development/qtcreator-mcp/](docs/development/qtcreator-mcp/) | 新規 / New |
| `tools/fileservermcp/` | [tools/fileservermcp/](tools/fileservermcp/) | 新規 / New |
| `tools/warikan/` | [tools/warikan/](tools/warikan/) | 新規 / New |
| `technical-document/programmer-value-change/` | [docs/perspectives/programmer-value/](docs/perspectives/programmer-value/) | 新規 / New |
| `tools/qjs/` | [tools/qjs/](tools/qjs/) | 新規 / New |
| `technical-document/qstringview/` | [docs/development/qstringview/](docs/development/qstringview/) | 新規 / New |
| `tools/latest/` | [tools/latest/](tools/latest/) | 新規 / New |
| `technical-document/human-in-the-loop/` | [docs/development/spec-first-ai-workflow/](docs/development/spec-first-ai-workflow/) | 新規 / New |
| `tools/brucelee/` | [tools/brucelee/](tools/brucelee/) | 新規 / New |
| `tools/chatinstructor/` | [tools/chatinstructor/](tools/chatinstructor/) | 新規 / New |

## 同期・移行時の注意 / Synchronization and Migration

- 個別プロジェクトの内部構成、API、ビルドターゲット、ZIP・PDFは保持する。 / Preserve internal project layouts, APIs, build targets, ZIPs, and PDFs.
- Whiteboardの現行ソースZIPは `tools/whiteboard/whiteboard-app/` に対応する。アプリ生成ワークフローの内側の配布本体は `workflows/app-generation-workflow/app-generation-workflow/` に対応する。 / These nested distribution roots remain unchanged.
- 新規の横断文書は `docs/` のカテゴリーへ資料単位で配置し、各資料のREADMEへ正本の場所を記録する。 / Add new cross-project documents as self-contained resources under the appropriate docs category and record their canonical source in their README.
- 日本語・英語・PDF・付属物は資料ごとにまとめる。 / Keep languages, PDFs, and supporting files together.
- 公開する日本語版の正本は `~/Sites`。GitHub 用の英訳、英語 PDF、英語の付属資料はこのリポジトリーで管理し、日本語版の改訂時に照合する。英語 README から対応する英語資料にリンクする。
- Maintain the Japanese distribution in `~/Sites`. Maintain English text, PDFs and supporting materials here, review them when the Japanese edition changes, and link to them from the English README.
- [日英の公開資料対応表 / Japanese and English publication inventory](verification/english-publications/README.md) は、同じ内容の PDF を1件と数える。VuStereo の日本語 PDF は配布 ZIP 内にある。 / Duplicate copies of the same PDF count once. The Japanese VuStereo PDF is inside its release archive.
- 英語 Markdown の PDF を再生成するには / To rebuild an English PDF with public GitHub links: `python3 verification/english-publications/render_pdf.py path/to/guide.en.md` (requires `genpdf` on PATH). The two single-page concept sheets in `workflows/app-generation-workflow/docs/` use their respective `generate_*.py --english` commands. Qeyes stage PDFs combine the documents in the order listed in [the assembly instructions](tools/qeyes/docs/pdf/AGENTS.md).
- 同じ本文を複数箇所にコピーせず、索引から参照する。 / Link from indexes instead of duplicating documents.
- 古いGitHub URLやcheckout直下のパスは変更される。過去版はGit履歴で参照できる。 / Old GitHub URLs and checkout-relative paths change; Git history preserves earlier layouts.
- 過去のPDF・ZIP内のパスは配布時点の記録として残す。 / Paths inside existing PDFs and ZIPs describe their original distribution.

## GitHub公開用の文書補正 / GitHub-only Documentation Corrections

- icpp 技術記事の英語 HTML には公開元の記事で使った11点の画面図を `tools/icpp/article-images/` に同梱した。図の制作元は `~/src/tools/icpp/article-images/icpp/`。仕組み・操作の比較図と生成ファイルの例は英語の表とテキストで掲載した。
- The English icpp article includes 11 illustrations from the original article. The component diagram, workflow comparison and generated-files example are available as English tables and text.
- QML Profiler の英語の SameGame 資料は、ローカルにインストールした例へのリンクを Qt 6.10.2 の公開ソースへのリンクにした。アプリ生成の事例集で参照する未収録デモは、制作時の参照ファイル名として記載した。
- The English SameGame materials link to the Qt 6.10.2 example sources. The application workflow case studies identify unpublished demo files by their historical paths.

- qjs の配布 ZIP を展開した際に、`tools/qjs/tests/README.md` から同梱のテストスクリプトを参照するリンクを相対パスにした。 / The extracted qjs test README uses a relative link to the included test script.

- 2026-11-14: 利用者の指定により、`tools/markdown/USER_GUIDE{,.en}.md` の導入・ローカル依存配置、`tools/objectselector/USER_GUIDE{,.en}.md` のテスト無効化、`tools/seminartimer/USER_GUIDE{,.en}.md` の最前面設定、`tools/cling/README{,.en}.txt` の未同梱PDF一覧を公開用だけで補正した。Sites正本・実装・PDF・ZIPは変更していない。今後の同期では、これらの補正を一括コピーで上書きせず、正本の更新と現行実装を照合して保持または統合する。
- These are public-repository documentation corrections only; the Sites originals, implementation, PDFs, and ZIPs remain unchanged. Preserve or reconcile these corrections against canonical updates and the current implementation during future synchronization.

- 2026-11-24: Qt 6.12.0 対応の4ツールを同期。ObjectSelector のテスト無効化説明は正本にも反映されたが、公開用の明示的なコマンド例を保持した。qtcling の `USER_GUIDE.pdf` を今回収録したため、日英 README の PDF 案内を復元した。icpp の新しい Qt Creator ガイドと公開側管理記録は、旧版を含む配布 ZIP で上書きしない。同期範囲・照合結果は [検証記録](verification/sites-sync-20261124/README.md) を参照する。
- The Qt 6.12.0 synchronization preserves ObjectSelector’s explicit test-disable commands and icpp’s newer Qt Creator guides and repository-specific work records. The qtcling PDF listing is restored now that the PDF is included. Work Templates also includes the canonical Japanese NEXT.md practical guide PDF.

- 2026-12-07: Work Templates の複数ホスト間の引き継ぎルールを Sites `5c894d4` から同期。公開用の汎用コピー手順と利用ガイドの既存補足を保持し、日英の実践ガイドPDFを更新した。既公開の資料に限定し、未収録の利用ガイドPDF・ZIPは追加していない。[検証記録 / Verification](verification/sites-sync-20261207/README.md)
- The host-identification and backup-record rules are synchronized in both languages, including the practical-guide PDFs. Repository-specific instructions remain intact; previously unbundled user-guide PDFs and ZIPs are not newly added.

- 2026-12-08: 仕様先行型AI活用法のPDFはSites `a8e9680` の配布物を保持し、日本語MarkdownはSitesの検証記録とSHA-256が一致した制作元 `~/prj/ai/Human-in-the-loop/` から収録した。英語原稿・PDFを公開用に追加した。 / The Japanese PDF is the unchanged Sites distribution; the Japanese Markdown is from the authoring directory and matches the recorded source hash. The English Markdown and PDF are public-repository additions. [検証記録 / Verification](verification/sites-sync-20261208/README.md).

- 2026-12-11: genpdf形式の既存原稿のうち単独PDF未収録の25件を、利用者の依頼により公開用リポジトリーでgenpdfから生成した。既存PDF・ZIP・正本は変更しない。既存の結合PDF、ZIP収録PDF、雛形、記法検証用サンプルは重複収録しない。生成範囲と正本との区別は[検証記録 / Verification](verification/genpdf-audit-20261211/README.md)を参照。
- Public-repository PDFs were generated with genpdf for 25 previously unbundled documents; existing distributions, archives, and canonical sources remain unchanged. The linked verification record distinguishes new PDFs from the original distributions.

- 2026-12-19に取り込んだ Bruce Lee Quotes 1.1.0 と ChatInstructor 初版は、Sitesの配布ZIPを展開し、英語の案内と利用ガイドを追加した。アーカイブの照合とビルド結果は検証記録を参照。 / The English README and user guides accompany the extracted Sites distributions. [検証記録 / Verification](verification/sites-sync-20261219/README.md)
