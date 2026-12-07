# Sites 同期検証 / Sites synchronization, 2026-12-07

- 正本 / Canonical source: Sites `102faf4` (distribution changes in `5c894d4`); the subsequent commit changes the Sites update journal only. Compared with the previously synchronized `618894e`.
- 既公開の Work Templates 日英テンプレート、README、利用ガイド、改善履歴、実践ガイドを更新。対象ホストの識別・照合、バックアップ対象と確認日時の記録を追加した。ツール実装に更新なし。
- Updated the existing Japanese and English Work Templates documents and practical guide. The new rules identify and verify the target host and record the host and time of backup verification.
- 日本語のテンプレート3件・実践ガイドPDF、および未変更のDECISIONS/backlogは正本と全バイト一致。README・利用ガイドは正本の差分を統合し、公開用の汎用コピー例・実践ガイド案内・作業の区切りでの案内を保持した。英語版は同じ変更を反映した。
- The six byte-matched files and PDF hashes are listed in [manifest.json](manifest.json). Both public READMEs and user guides retain the repository-specific additions. Ten local Markdown links resolved; link targets and code-fence balance were preserved.
- Japanese practical-guide PDF copied from Sites; English PDF regenerated via the existing render_pdf.py. Both have 22 pages. All pages rendered to PNG and checked as contact sheets, with page 8 inspected at full size; the English contents page numbers still match the chapter starts. Neither PDF has a bookmark outline.
- 既公開資料の同期に限定し、未収録の Work Templates の ZIP・利用ガイドPDF、SitesのHTML・検索索引・作業用原稿等は追加しない。既存の公開用ガイドをWeb配布用PDFで置き換えない。
- No new ZIPs, user-guide PDFs, Sites HTML, search indexes, or internal working materials were added. No tool build or runtime testing was required for this documentation-only change.
