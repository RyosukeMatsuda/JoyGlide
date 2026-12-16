# JoyGlide v0.4.12 ・ Appleシリコン向け実験版
macOS 13以降。Joy-Con 2 は縦持ち。右単体での移動とZRの機能は前版を継承します。機種ごとの実機検証は進行中です。

## ソースからの更新（配布ZIPは[日本語ガイド](../README.ja.md)を参照）
1. 展開したフォルダで Install.command を実行します。公証されていないため、実行前にソースと配布元を確認してください。必要ならシステム設定 → プライバシーとセキュリティでこのファイルのみ「このまま開く」を選択します。
2. テスト・コンパイル・ローカル署名の検証後、旧版を `~/Library/Application Support/JoyGlide/Backups/` にZIPで退避して、新版を ~/Applications/JoyGlide.app として開きます。開発ツールが未導入ならインストール後に再実行します。
3. Bluetoothとアクセシビリティを許可します。前版の権限が残り操作できない場合はアクセシビリティで旧項目を削除し、新版を追加して再起動します。戻す場合は終了後に新版を別の場所へ移し、退避したアプリを JoyGlide.app に戻してください。

## 速度 / Speed

v0.4.5 ではカーソル速度とスクロール速度をそれぞれ2〜92で調整できます。以前の設定値は維持されます。

JoyGlide v0.4.5 supports pointer and scrolling speeds from 2 to 92. Existing values retain their previous behavior.

## 電池とランプ / Battery and player lights

v0.4.5 では Joy-Con 2 の接続欄に、電圧から推定した残り使用時間の割合を左右別に表示します。充電直後や負荷の変化で誤差があります。充電中の表示は推定で、表示がない場合も充電していないとは限りません。点灯するランプの数は電池残量を表しません。

JoyGlide v0.4.5 estimates remaining play time from each Joy-Con 2 controller's reported voltage. Readings may vary after charging or under load. Charging detection is experimental. The single steady player light indicates player one, not battery level.

## 接続と初期設定
v0.4.5 では Joy-Con 2 の入力受信開始後、プレイヤーランプを1灯点灯に設定します。左右モードでは両方が1灯です。ランプは接続状態の保証ではないため、実際の入力はアプリでも確認してください。
左上で機種を選びます。初回は右Joy-Con 2。速度とスクロール反転は全モード共通で旧版から引き継ぎます。未割り当てボタンは何もしません。

| モード | 接続 | カーソル | スクロール | 左クリック |
|---|---|---|---|---|
| Joy-Con 2 右 | 右のSYNCを長押し | 右 | ZR＋右 | A |
| Joy-Con 2 左 | 左のSYNCを長押し | 左 | ZL＋左 | → |
| Joy-Con 2 左右 | 両方のSYNCを順に長押し | 右 | 左 または ZR＋右 | A |
| Switch 2 Pro | 本体のSYNCを長押し | 右 | 左 または ZR＋右 | A |
| Switch Pro（初代） | MacのBluetooth設定で同期 | 右 | 左 または ZR＋右 | A相当 |

Switch 2系はMacのBluetooth一覧に登録せずアプリが直接接続。近くの別の同型機は同期モードにしないでください。切断後は再検索し、左右モードなら両方を再度同期してください。両方の接続が揃うまで出力は停止します。スティックを離して中央を記録します。初代Joy-Conは[接続ガイド](Legacy.md)を参照してください。

## カスタマイズ
- 右側のボタン名は押すと色が変わります。「一時停止」を押すとクリックなどを送らずにボタン名を確認できます。初代ProはmacOSの配置や予約ボタンの影響があるので、反応した項目に割り当ててください。HOMEボタン、キャプチャーボタンなどは入力が届かない場合があります。
- 例として B → 戻る、Y → 右クリック、R → 次のタブ。意図せず閉じないよう「タブを閉じる」は初期状態では未設定です。
- 「キーを記録…」を選び、JoyGlideを前面にしたままMacのキーを1回押します。⌘・⌥・⌃・⇧を組み合わせられます。Escで取消。Esc自体はメニューから選択。Returnで確定。予約キーは修飾キーを画面で選択して入力します。Fn・メディアキーは機種により利用できません。マクロはWebで設定します。キーは物理位置を保存し、配列やアプリで動作が変わります。キー入力は記録モード時の1組だけを設定に保存します。
- 「押下中スクロール」を指定したボタンを押すとカーソル用スティックが縦スクロールになります。他の操作は押した瞬間に1回実行。左と右の役割は左側で変更可能。各モードの変更は自動保存。「この配置を初期化」は選択中のモードだけをリセットします。
- ウィンドウを閉じても常駐します。再表示は JG、完全終了は「終了」。

## 検証と参考資料
test.c は左右の広告、Pro識別、63バイトの模擬入力、軸と各ボタン、同時操作、スクロール切替を検証します。通信は独自仕様のため特にSwitch 2 Proは実機での確認が必要です。入力が違う場合は機種、表示されたボタン名や左右軸、接続状態を確認してください。
https://github.com/JoeGeC/joycon2android/blob/main/docs/protocol.md
https://github.com/Nadeflore/switch2-controllers/blob/main/controller.py

## アプリとタブの切り替え / Switching apps and tabs

v0.4.10では＋または−を押すと、接続中のディスプレイに表示中の通常ウィンドウを順番に前面に出します。Chromeで別ウィンドウとして開いた画面は個別に扱い、ウィンドウ内のタブは切り替えません。非表示・最小化した画面は対象外です。最初の画面に戻ったときに一覧を更新し、開いたままの画面の順番を保ちます。

Rを押しながら＋を押すと、前面アプリに「次のタブ」（Control＋Tab）を送ります。左単体ではLと−を使います。両手モードでは「同時押し」で選んだボタンが共通で使われます。タブの動作はアプリによって異なります。

In v0.4.10, tap + or − to cycle through standard windows on connected displays. Separate Chrome windows count individually. Tabs stay selected. Hidden and minimized windows are excluded. The list refreshes on each lap, preserving the order of windows that remain open.

Hold R and tap + to send Next tab (Control+Tab) to the frontmost app. Use L and − in single-left mode. Paired mode uses the shared chord modifier. Tab behavior depends on the app.

## Skydive 音声 / Skydive voice

MacのJGメニューで「YでSkydive音声を切り替え」を有効にすると、このMacでのみYの通常押しが切り替わります。オフにすると保存済みの操作に戻ります。Skydiveを起動し、JoyGlideのアクセシビリティ権限を許可してください。

押すたびにSkydiveのSessionメニューを確認します。Start Voiceが有効なら開始し、Stop Voiceが有効なら音声だけを停止します。停止を確認した後に小窓を隠します。専用の非表示操作がない場合、通常のウィンドウが開いていなければSkydiveを非表示にします。状態が判定できない場合は操作を送りません。メニュー名が異なるバージョンでは動作しないことがあります。

In the Mac app’s JG menu, enable **Toggle Skydive voice with Y** to override a single Y tap on this Mac. Disable it to restore your saved action. Keep Skydive running and grant JoyGlide Accessibility access.

Each tap checks the Session menu for an enabled Start Voice or Stop Voice command. After confirming that voice has stopped, JoyGlide hides the composer. If no separate hide command exists, JoyGlide hides Skydive only when no normal windows are open. An unknown state sends no command. Versions with different menu labels may not support this feature.

## スクロール切替 / Toggle scroll

v0.4.12の初期配置ではZR（左単体はZL）にスクロール切替、左右のスティック押し込みにTabを割り当てています。スティックを傾けたときの役割は変わりません。v0.4.11から「通常押し」で「スクロール切替」を選べます。短押しでスクロールを固定し、もう一度短押しすると解除します。0.45秒以上押すと、離したときに元の状態へ戻ります。固定中の表示は「JG ↕ ●」です。一時停止や切断で固定は解除されます。固定を使わない場合は「押下中スクロール」を選びます。

In v0.4.12, ZR (ZL on a single left controller) defaults to Toggle scroll. Clicking either stick sends Tab without changing its tilt action. From v0.4.11, select **Toggle scroll** under **Tap**. Tap once to lock scrolling and again to unlock. Hold for at least 0.45 seconds to scroll temporarily and restore the previous mode on release. **JG ↕ ●** indicates a lock. Pausing or disconnecting clears it. Choose **Hold to scroll** for momentary scrolling only.
