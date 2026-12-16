# 初代 Joy-Con（右） / Original Joy-Con (R)

## v0.4.1 開発版

1. JoyKeyMapperなど同じコントローラーを使うアプリを終了します。JoyGlideで「Joy-Con（初代・右）」を選びます。
2. 「Bluetooth 設定を開く」からMacの設定へ進みます。初回はレール側のSYNCをランプが流れるまで長押しして **Joy-Con (R)** を接続します。
3. 「初代 ・ Bluetooth HID」と表示されたら、ボタンとスティックを離して中央位置を確認します。右手で縦に持ち、スティックで移動、Aで左クリック、ZRを押しながら上下でスクロールします。初代右は固定配置です。
4. 「一時停止」で出力を止めたまま、座標やボタン表示を確認できます。入力停止のままなら、他の入力アプリを終了してから再接続し、「再検索」を押します。表示だけ変わる場合はアクセシビリティを確認してください。

## v0.4.0 と GameController 経由の接続

「1 / 3」が表示された場合だけ、スティックを真上に倒して中央に戻し、ZRを押して離し、Aを押して離します。再設定は「入力を再登録」。macOSのGameControllerに表示されない機器はv0.4.0では認識できません。

## English

Quit competing mapping apps, select the original right Joy-Con, hold SYNC and pair **Joy-Con (R)** in macOS Bluetooth settings. In the v0.4.1 development build the standard Bluetooth HID report works without manual calibration. Release all controls to center the stick. Move with the stick, click with A and scroll with ZR plus the stick. If prompted for three calibration steps, point up, release, press and release ZR, then press and release A. The original right controller uses fixed controls.

The HID reader matches only Bluetooth vendor 0x057e and product 0x2007. It uses shared read access and discards stale samples after 200 ms. See [Apple pairing instructions](https://support.apple.com/ja-jp/111099) and [standard report layout](https://github.com/dekuNukem/Nintendo_Switch_Reverse_Engineering/blob/master/bluetooth_hid_notes.md).
