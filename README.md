<h1 align="center">JoyGlide</h1>

<p align="center"><a href="README.md">English</a> · <a href="README.ja.md">日本語</a></p>

<h3 align="center">Control your Mac with one Joy-Con 2.</h3>

<p align="center">Move the pointer with the stick, click with A, and hold ZR to scroll through a paper.</p>

<p align="center">
  <a href="https://github.com/RyosukeMatsuda/JoyGlide/releases/download/v0.4.0/JoyGlide-v0.4.0-macOS-arm64.zip"><img src="assets/download.svg" width="256" alt="Download for Mac"/></a>
</p>

<p align="center">v0.4.0 prerelease · Apple silicon · macOS 13+ · <a href="LICENSE">MIT</a><br/>
  <a href="https://github.com/RyosukeMatsuda/JoyGlide/releases/tag/v0.4.0">Release notes</a> · <a href="https://github.com/RyosukeMatsuda/JoyGlide/releases/download/v0.4.0/JoyGlide-v0.4.0-macOS-arm64.zip.sha256">SHA-256</a> · <a href="https://ryosukematsuda.github.io/JoyGlide/">JoyGlide Studio</a>
</p>

> The app and editor currently use Japanese. This build is ad hoc signed and has no Apple notarization. macOS may block it.

![JoyGlide Studio with both controllers and all 23 mappings](assets/studio.png)

## Try it in a minute

1. Download the ZIP above and compare its checksum with the linked SHA-256 file. Extract **JoyGlide.app**, move it to your Applications folder and open it. If blocked, verify the source before allowing this specific app in Privacy & Security. Leave Gatekeeper enabled. You can also [build from source](guides/DEVELOPMENT.md).
2. Allow **Bluetooth** for controller input and **Accessibility** for pointer and keyboard output. Start with other controllers turned off.
3. Choose **Joy-Con 2 / 右** for the right controller. Hold SYNC until the lights cycle, then release the stick while it calibrates. Try A on a harmless target and ZR + stick on a long page.
4. **JG → 一時停止** pauses output. Closing the window keeps JoyGlide running. Click the Dock icon to reopen it or press ⌘Q to quit.

## Choose your controls

| Controller | Connection and defaults |
| --- | --- |
| Right or left Joy-Con 2 | Direct Bluetooth LE. Right uses A and ZR. Left uses L and ZL. |
| Both Joy-Con 2 or Switch 2 Pro | Right stick moves, left stick scrolls. Pair both halves separately. |
| Original Switch Pro or generic gamepad | Pair in macOS. Generic mode uses the first extended gamepad recognized by macOS. |
| Original right Joy-Con | [Legacy calibration](Legacy.md) only. No custom layouts. |

Hardware testing is incomplete. Button availability may vary with macOS. [Controller details in Japanese](Controls.md).

![Mac app showing connection state, stick roles and button assignments](assets/mac.png)

## Make a button do more

- Assign a tap, a 450 ms hold, a double press within 260 ms, or a chord. Set the modifier’s own tap to “なし” if it should do nothing alone.
- Choose **キーを記録…**, press a shortcut, then Return to save or Esc to cancel. For system shortcuts, select modifiers manually and enter the final key.
- Add an app under **共通の配置** to switch layouts automatically. Speed and scroll direction are shared.
- In Studio, choose **マクロを作成…** for up to 16 steps. Each step waits 0–5000 ms before running. Check the foreground app first. Pausing, disconnecting the controller or switching layouts stops playback.

<img src="assets/shortcut.png" alt="Shortcut preview showing Shift, Command and K" width="420"/>

## Connect Studio on the same Mac

Select **Web 設定を開く**, then **Macと接続** in [Studio](https://ryosukematsuda.github.io/JoyGlide/). Paste the code within 60 seconds. If asked for local network access, check the address first. Read the layout with **Macから読み込む**, edit it, choose **Macに反映** and review the overwrite prompt on your Mac. You can also copy your own layout with **設定をコピー** and import it using **コピーを取込**.

The code grants access to settings and live input for up to 30 minutes. Keep it private. Reopening Web Settings replaces it. Studio stores drafts in the browser. You can close Studio after applying changes. [Security and privacy](SECURITY.md)

## Contribute

[Build and test](guides/DEVELOPMENT.md) · [Setup assistant prompt](guides/SETUP-PROMPT.md) · [Agent instructions](AGENTS.md) · [Report a bug](https://github.com/RyosukeMatsuda/JoyGlide/issues)

JoyGlide is an independent, unofficial project. The [MIT license](LICENSE) permits reuse and distribution with the copyright and license notices. The software is provided as is, without warranty, subject to applicable law. Review [credits and third-party rights](NOTICE.md).
