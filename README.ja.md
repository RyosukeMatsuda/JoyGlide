<h1 align="center">JoyGlide</h1>

<p align="center"><a href="README.md">English</a> · <a href="README.ja.md">日本語</a></p>

<h3 align="center">Joy-Con 2を片手に、Macを操作。</h3>

<p align="center">スティックでカーソルを動かし、Aでクリック。ZRを押しながら論文をスクロール。</p>

<p align="center">
  <a href="https://github.com/RyosukeMatsuda/JoyGlide/releases/download/v0.4.5/JoyGlide-v0.4.5-macOS-arm64.zip"><img src="assets/download-ja.svg" width="256" alt="Mac版をダウンロード"/></a>
</p>

<p align="center">v0.4.5 プレリリース · Apple silicon · macOS 13+ · <a href="LICENSE">MIT</a><br/>
  <a href="https://github.com/RyosukeMatsuda/JoyGlide/releases/tag/v0.4.5">リリース情報</a> · <a href="https://github.com/RyosukeMatsuda/JoyGlide/releases/download/v0.4.5/JoyGlide-v0.4.5-macOS-arm64.zip.sha256">SHA-256</a> · <a href="https://ryosukematsuda.github.io/JoyGlide/?lang=ja">JoyGlide Studio</a>
</p>

**表示言語** · Mac版ではバージョンの横、Studioでは右上から日本語と英語を選べます。選択はそれぞれ保存されます。

> アドホック署名のため開発元の身元は検証できず、Appleの公証も受けていません。macOSが起動を制限する場合があります。

![JoyGlide Studioで左右のコントローラーと23項目の配置を一覧表示](assets/studio-ja.png)

上の配布ZIPは v0.4.5 です。最新のStudioの初期配置を使うには、[ソースから v0.4.12 をビルド](guides/DEVELOPMENT.md)してください。左右のスティックを押し込むとTabを送信し、対応アプリでは入力候補を確定できます。ZR（左単体はZL）は短押しでスクロールを固定・解除、0.45秒以上の長押しで一時スクロールです。＋または−で画面を循環し、R＋プラスで次のタブへ移ります。左単体ではL＋マイナスです。[操作ガイド](guides/Controls.md)

## 最初の接続

1. 上のボタンからZIPを取得し、同じリリースのSHA-256と照合します。展開した **JoyGlide.app** をアプリケーションフォルダに移して開きます。起動が制限された場合は入手元を確認し、許可する場合も対象アプリだけに限定してください。[ソースからのビルド](guides/DEVELOPMENT.md)も選べます。
2. 「システム設定 → プライバシーとセキュリティ」で、入力を受けるための **Bluetooth** と、クリックやキー操作を送るための **アクセシビリティ** を許可します。
3. 左上で「Joy-Con 2 (R)」を選び、右のSYNCをランプが流れるまで長押しします。ほかの機器は同期させず、中央位置の確認中はスティックを離します。長いページでZRを押しながら上下に倒してみてください。
4. メニューバーの **JG → 一時停止** で出力を止められます。ウィンドウを閉じても動作は続きます。Dockから再表示、⌘Qで終了できます。

## コントローラーと初期設定

| 機種 | 接続と操作 |
| --- | --- |
| Joy-Con 2 右・左 | アプリから直接接続。右はAでクリック、ZRでスクロールに切り替え。v0.4.10の左単体は→とZL。 |
| Joy-Con 2 左右・Switch 2 Pro | 右スティックで移動、左でスクロール。左右は別々に同期。 |
| 初代Switch Pro・汎用パッド | macOSのBluetooth設定で接続。汎用モードは認識した拡張ゲームパッドの先頭1台を使用。 |
| 初代Joy-Con 左・右・左右 | [接続ガイド](guides/Legacy.md)。v0.4.10ではBluetooth HIDでボタン割り当てに対応。 |

全機種の実機検証は完了していません。macOSや機種によって使えないボタンがあります。[機種別の接続手順](guides/Controls.md)

![Mac版の接続状態、スティック設定、ボタン割り当て](assets/mac-ja.png)

## ボタンに操作を割り当てる

Studioでは図のボタンをクリックして割り当てを変更できます。スティックを選ぶと、傾けたときと押し込んだときの動作を設定できます。カーソル速度とスクロール速度はそれぞれ2〜92で調整できます。[任天堂の各部の名前](https://support.nintendo.com/jp/switch2/prepare/partsname/index.html)もご覧ください。

- 通常押し、長押し（0.45秒）、二度押し（離してから0.26秒以内）、同時押しを選べます。同時押しの修飾側を単独で使わない場合は、通常押しを「なし」にします。
- 「キーを記録…」でショートカットを押し、Returnで確定、Escで取消。Macが先に反応する組み合わせは、修飾キーを画面で選んでから最後のキーを入力します。
- Mac版の「共通の配置」からアプリを追加すると、前面のアプリに合わせて配置が切り替わります。速度とスクロール方向は共通です。
- Webの「マクロを作成…」では最大16操作を登録できます。待ち時間は操作ごとに0〜5000ミリ秒です。実行前に操作先を確認してください。一時停止、コントローラーの切断、配置の変更で中断します。

<img src="assets/shortcut-ja.png" alt="⇧・⌘・Kを押したときの入力プレビュー" width="420"/>

## ブラウザで設定する

同じMacで「Web 設定を開く」を押し、[JoyGlide Studio](https://ryosukematsuda.github.io/JoyGlide/?lang=ja) の「Macと接続」に60秒以内にコードを貼り付けます。ローカルネットワークへのアクセスを求められたらURLを確認してください。

「Macから読み込む」で現在の配置を取得し、変更後に「Macに反映」を押します。Macに表示される対象と上書き内容を確認してください。接続できない場合は「設定をコピー」→「コピーを取込」で自分が作った設定を取り込めます。

コードで設定や入力状況を最長30分間読み取れるため、他人に共有しないでください。「Web 設定を開く」を押すと新しいコードに切り替わります。下書きはブラウザに保存され、反映後はWebを閉じても使えます。[セキュリティとプライバシー](SECURITY.md)

## 開発・サポート

[ビルドとテスト](guides/DEVELOPMENT.md) · [設定支援プロンプト](guides/SETUP-PROMPT.md) · [開発エージェント向けガイド](AGENTS.md) · [不具合報告](https://github.com/RyosukeMatsuda/JoyGlide/issues)

JoyGlideは独立した非公式プロジェクトです。[MITライセンス](LICENSE)に基づき、著作権表示と許諾文を残して改変・再配布できます。本ソフトウェアは現状のまま無保証で提供され、法令で認められる範囲で作者は利用に伴う損害について責任を負いません。[参考資料と権利表記](NOTICE.md)
