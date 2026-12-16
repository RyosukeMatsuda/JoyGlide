<h1 align="center">JoyGlide</h1>

<p align="center"><a href="README.md">English</a> · <a href="README.ja.md">日本語</a></p>

<h3 align="center">Control your Mac with one Joy-Con 2.</h3>

<p align="center">Move the pointer with the stick, click with A, and hold ZR to scroll through a paper.</p>

<p align="center">
  <a href="https://github.com/RyosukeMatsuda/JoyGlide/releases/download/v0.4.5/JoyGlide-v0.4.5-macOS-arm64.zip"><img src="assets/download.svg" width="256" alt="Download for Mac"/></a>
</p>

<p align="center">v0.4.5 prerelease · Apple silicon · macOS 13+ · <a href="LICENSE">MIT</a><br/>
  <a href="https://github.com/RyosukeMatsuda/JoyGlide/releases/tag/v0.4.5">Release notes</a> · <a href="https://github.com/RyosukeMatsuda/JoyGlide/releases/download/v0.4.5/JoyGlide-v0.4.5-macOS-arm64.zip.sha256">SHA-256</a> · <a href="https://ryosukematsuda.github.io/JoyGlide/?lang=en">JoyGlide Studio</a>
</p>

**Language** · Choose English or Japanese beside the version on Mac or in the top right of Studio. Each remembers its own selection.

> This build is ad hoc signed and has no Apple notarization. macOS may block it.

![JoyGlide Studio with both controllers and all 23 mappings](assets/studio-en.png)

## Try it in a minute

1. Download the ZIP above and compare its checksum with the linked SHA-256 file. Extract **JoyGlide.app**, move it to your Applications folder and open it. If blocked, verify the source before allowing this specific app in Privacy & Security. Leave Gatekeeper enabled. You can also [build from source](guides/DEVELOPMENT.md).
2. Allow **Bluetooth** for controller input and **Accessibility** for pointer and keyboard output. Start with other controllers turned off.
3. Choose **Joy-Con 2 (R)** for the right controller. Hold SYNC until the lights cycle, then release the stick while it calibrates. Try A on a harmless target and ZR + stick on a long page.
4. **JG → Pause** pauses output. Closing the window keeps JoyGlide running. Click the Dock icon to reopen it or press ⌘Q to quit.

## Choose your controls

The ZIP above is v0.4.5. For the current Studio defaults, [build v0.4.12 from source](guides/DEVELOPMENT.md). Press either stick to send Tab and accept a suggestion in apps that support it. Tap ZR (ZL on a single left controller) to lock or unlock scrolling. Hold for 0.45 seconds or longer to scroll temporarily. Tap + or − to cycle through open windows. Hold R and tap + for the next tab, or use L and − in single-left mode. [Control guide](guides/Controls.md)

| Controller | Connection and defaults |
| --- | --- |
| Right or left Joy-Con 2 | Direct Bluetooth LE. Right uses A and ZR. Left uses → and ZL in v0.4.10. |
| Both Joy-Con 2 or Switch 2 Pro | Right stick moves, left stick scrolls. Pair both halves separately. |
| Original Switch Pro or generic gamepad | Pair in macOS. Generic mode uses the first extended gamepad recognized by macOS. |
| Original Joy-Con (L), (R) or both | [Pairing guide](guides/Legacy.md). Button mapping via Bluetooth HID in v0.4.10. |

Hardware testing is incomplete. Button availability may vary with macOS. [Controller details in Japanese](guides/Controls.md).

![Mac app showing connection state, stick roles and button assignments](assets/mac-en.png)

## Make a button do more

Click a button in Studio’s diagram to edit it. Click a stick to choose what tilting or pressing it does. Pointer and scroll speeds each range from 2 to 92. See [Nintendo’s Joy-Con 2 diagram](https://en-americas-support.nintendo.com/app/answers/detail/a_id/68499) for button locations.


- Assign a tap, a 450 ms hold, a double press within 260 ms, or a chord. Set the modifier’s own tap to “None” if it should do nothing alone.
- Choose **Record keys…**, press a shortcut, then Return to save or Esc to cancel. For system shortcuts, select modifiers manually and enter the final key.
- Add an app under **Default layout** to switch layouts automatically. Speed and scroll direction are shared.
- In Studio, choose **Create macro…** for up to 16 steps. Each step waits 0–5000 ms before running. Check the foreground app first. Pausing, disconnecting the controller or switching layouts stops playback.

<img src="assets/shortcut-en.png" alt="Shortcut preview showing Shift, Command and K" width="420"/>

## Connect Studio on the same Mac

Select **Open Web Settings**, then **Connect to Mac** in [Studio](https://ryosukematsuda.github.io/JoyGlide/?lang=en). Paste the code within 60 seconds. If asked for local network access, check the address first. Read the layout with **Read from Mac**, edit it, choose **Apply to Mac** and review the overwrite prompt on your Mac. You can also copy your own layout with **Copy settings** and import it using **Import clipboard**.

The code grants access to settings and live input for up to 30 minutes. Keep it private. Reopening Web Settings replaces it. Studio stores drafts in the browser. You can close Studio after applying changes. [Security and privacy](SECURITY.md)

## Contribute

[Build and test](guides/DEVELOPMENT.md) · [Setup assistant prompt](guides/SETUP-PROMPT.md) · [Agent instructions](AGENTS.md) · [Report a bug](https://github.com/RyosukeMatsuda/JoyGlide/issues)

JoyGlide is an independent, unofficial project. The [MIT license](LICENSE) permits reuse and distribution with the copyright and license notices. The software is provided as is, without warranty, subject to applicable law. Review [credits and third-party rights](NOTICE.md).
