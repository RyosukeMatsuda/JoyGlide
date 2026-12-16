# Build and verify / ビルドと検証

Use Apple silicon, macOS 13 or later and Xcode Command Line Tools. Node.js is only used to check the static editor. No external runtime libraries or package installation are required.

| Command | Effect |
| --- | --- |
| `JG_SIGN_IDENTITY=- ./Dev.command check` | Run native tests, compile and check an ad hoc signature without installing. |
| `node --check docs/app.js` | Check browser JavaScript syntax. |
| `./Dev.command` | Test, archive the old app, install to `~/Applications/JoyGlide.app` and relaunch. |
| `./Dev.command package` | Produce the ad hoc signed ZIP and SHA-256 file under `dist/`. Does not replace the installed app. |

Appleシリコン搭載MacとCommand Line Toolsが必要です。検証だけなら上の1、2行を使います。通常の更新は3行目、配布用ZIP作成は4行目です。ソース版のインストール時に旧アプリを `~/Library/Application Support/JoyGlide/Backups/` に退避します。設定は別管理のため旧アプリを戻しても設定は戻りません。

## Local signing

Keep one signing identity for development if possible. Store its 40-character SHA-1 identifier in `~/.config/joyglide/signing-identity`. Keep the private key in Keychain. An explicit `JG_SIGN_IDENTITY` overrides the identity and skips comparison with the installed app. Without a configured identity, builds are ad hoc signed. Changing signatures may require granting permissions again. Packaging always uses ad hoc signing.

開発時は署名鍵、アプリID、配置先を維持してください。署名証明書の40桁の指紋だけを上記ファイルに保存し、秘密鍵はキーチェーンから出さないでください。署名が変わると権限の再許可が必要になる場合があります。

## Release verification

Download the ZIP and its matching digest into the same directory, then run the following command. Confirm that the output ends in `OK`. Do not use a mismatched archive.

```sh
shasum -a 256 -c JoyGlide-v0.4.12-macOS-arm64.zip.sha256
```

ZIPとチェックサムを同じフォルダに置き、そのフォルダで上記を実行します。不一致の場合は開かないでください。

GitHub Pages serves Studio directly from `main` → `/docs`. Changes under `docs/` go live when pushed to main. A fork needs its own reviewed origin and path in Local.h and Web.inc before pairing. Never put secrets in public site files.

GitHub Pagesは `main` の `/docs` を配信します。変更をプッシュする前に、公開内容と日英両方の表示を確認してください。
