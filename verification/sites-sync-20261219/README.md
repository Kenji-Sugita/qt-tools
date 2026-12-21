# Sites配布物の取り込み 2026年12月19日

Sitesの照合時点は `51a878b`。Bruce Lee Quotes 1.1.0 は同コミット、ChatInstructor初版は `1151749` の配布物を使用した。

| 配布元 | 収録内容 | 照合資料 |
|---|---|---|
| `~/Sites/tools/brucelee/` | macOSユニバーサルDMG、Windows x64・ARM64 ZIP、ソースZIP、展開したソースと文書 | [配布マニフェスト](../../tools/brucelee/manifest.json)・[SHA-256](../../tools/brucelee/SHA256SUMS.txt) |
| `~/Sites/tools/chatinstructor/` | プロトタイプのソースZIP、展開したソース6ファイルと利用ガイド、操作画像2点 | [配布ZIP](../../tools/chatinstructor/ChatInstructor-prototype-20261128-source.zip) |

ChatInstructorのソースZIPのSHA-256は `f5be418cba336093744b6b13a7909fdb13fe6506bfd50c2d40099492f8660c08`。5点の配布物と操作画像2点をSitesと全バイト照合し、ZIP4点のCRCを確認した。両ツールの展開内容は配布ZIPと照合した。Bruce Lee Quotesの日本語READMEには言語切り替えと配布案内を加えた。ChatInstructorのREADMEと両ツールの英語利用ガイドを追加した。ローカルリンク54件と差分の空白を確認した。

papi3のmacOS 26.6.2 arm64で、両ツールをQt 6.12.1・Ninjaでビルドした。個別の一時設定でoffscreen起動し、各プロセスが3秒間イベントループを継続したことを確認した。ChatInstructorは、macOSの `/tmp` を経由した別ディレクトリーでのビルド時に、MOCが生成した相対インクルードで失敗した。チェックアウトの近くにビルド先を置いて再実行すると成功した。Bruce Lee Quotesではフォントの代替検索に関するログが出た。操作確認、通しリハーサル、Windows・Intel Macでの実行は今回の検証範囲外。
