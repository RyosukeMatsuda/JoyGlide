# JoyGlide · Attribution and scope

JoyGlide is an independent project by Ryosuke Matsuda. Nintendo, Joy-Con, Nintendo Switch, Apple and macOS are names or marks of their respective owners. They identify compatible platforms and devices. No sponsorship, endorsement or affiliation is claimed.

## Protocol references

The original JoyGlide notes identify two sources for Bluetooth device identification, characteristic UUIDs, input report fields and timing. The first also cites Joycon2forMac. These links credit the technical research. This distribution does not include copies of the linked source files or documentation.

- [JoeGeC / joycon2android — protocol notes](https://github.com/JoeGeC/joycon2android/blob/main/docs/protocol.md) · repository marked GPL-3.0
- [Nadeflore / switch2-controllers — controller.py](https://github.com/Nadeflore/switch2-controllers/blob/main/controller.py) · no repository license identified during review
- [seitanmen / Joycon2forMac — BLE receiver](https://github.com/seitanmen/Joycon2forMac/blob/main/src/Joycon2BLEReceiver.mm) · MIT
- [dekuNukem / Nintendo Switch Reverse Engineering — standard input report](https://github.com/dekuNukem/Nintendo_Switch_Reverse_Engineering/blob/master/bluetooth_hid_notes.md) · original Joy-Con Bluetooth field layout

Joy-Con 2 power estimates use voltage observations from the [battery measurements](https://github.com/JoeGeC/joycon2android/blob/main/docs/protocol.md#battery) and the [common BLE report layout](https://github.com/novakpetya/linux-switch2/blob/main/PROTOCOL.md). Charge detection is experimental.

The MIT license in this repository covers JoyGlide's original work. It does not grant rights to third-party trademarks, external projects or platform software. Consult the respective owners before reusing external material.

## 日本語

JoyGlideは独立した非公式プロジェクトです。製品名・商標は各権利者に帰属します。任天堂やAppleの公認・提携を示すものではありません。上記はBluetooth通信仕様の参考資料です。JoyGlideのMITライセンスは外部資料や商標の利用許諾を含みません。
