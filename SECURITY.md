# Security policy / セキュリティ

[Report privately on GitHub](https://github.com/RyosukeMatsuda/JoyGlide/security/advisories/new) · [非公開で報告する](https://github.com/RyosukeMatsuda/JoyGlide/security/advisories/new)

Please include the version, macOS version, controller model, expected behavior and minimal reproduction with dummy data. Remove connection codes, personal mappings, device identifiers and private screenshots. Avoid public issues for unpatched vulnerabilities. The current prerelease is the review target. There is no guaranteed response time.

未修正の脆弱性は公開Issueに書かず、上記の非公開窓口にバージョン、機種、最小の再現手順をお送りください。接続コード、個人の設定、端末識別子は含めないでください。

## Trust boundaries

- Accessibility permits synthetic keyboard and mouse events, including in other apps. A controller can operate the foreground app. Pair in a controlled space, keep other controllers out of sync mode and quit JoyGlide before sensitive tasks. Bluetooth discovery by model does not verify device ownership.
- The optional Studio runs on GitHub Pages. Opening it contacts GitHub. The app accepts requests on IPv4 loopback only, with a fixed Host and browser origin, a random session code and bounded inputs. An origin covers the whole hosting domain, not just the JoyGlide path. Non-browser clients can set headers. Protect the code and use only the linked site.
- A code authorizes reading settings, registered profile names, live controller input and permission status. It expires after 30 minutes. Opening Web Settings again rotates it. Disconnect attempts server-side revocation. Quit the app to invalidate all codes. Clipboard history or sync tools may retain copies even after the clipboard clears.
- Browser drafts persist in local storage. The active code stays in page memory. Mac settings use user defaults. Clear website data to remove drafts. Never store passwords or other secrets in shortcuts or macros.
- Web and clipboard writes require a local confirmation. Review the source, device, profile and action sequence first. A macro can send clicks and keystrokes to the current foreground app, including after focus changes. Pause or quit to interrupt it.
- The prerelease uses an ad hoc signature with hardened runtime. No Developer ID or Apple notarization. A SHA-256 check detects file differences but cannot establish publisher identity if the release page is compromised. No independent security audit has been completed.

## 利用時の注意

アクセシビリティを許可すると、前面のアプリにクリックやキー入力を送れます。機種の識別だけでは機器の所有者を確認できません。近くで別の機器を同期せず、重要な操作の前には終了してください。接続コードで設定・アプリ別配置名・入力状況などが読めます。公式リンク以外に貼らず、履歴や同期にもご注意ください。ブラウザの下書きはサイトデータに残ります。マクロに秘密情報を含めないでください。Web・クリップボード経由の上書きはMacで確認し、心当たりがなければ取り消してください。第三者監査は未実施です。
