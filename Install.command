#!/bin/bash
set -eu
case "${1:-}" in
 ""|check|package) ;;
 *) echo "Usage: $0 [check|package]" >&2; exit 2 ;;
esac
cd "$(dirname "$0")"
if ! xcode-select -p >/dev/null 2>&1; then
 echo "Command Line Tools のインストール後にもう一度実行してください。"
 xcode-select --install
 exit 1
fi
dest="$HOME/Applications/JoyGlide.app"
mkdir -p "$HOME/Applications"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
app="$tmp/JoyGlide.app"
flags=(-arch arm64 -Isrc/controllers -Isrc/input -Isrc/ui -Isrc/web)
xcrun clang "${flags[@]}" tests/test.c -o "$tmp/tests"
"$tmp/tests"
xcrun clang "${flags[@]}" tests/test_local.c -o "$tmp/localtest"
"$tmp/localtest"
xcrun clang "${flags[@]}" -fobjc-arc tests/test_macro.m -framework Foundation -o "$tmp/macrotest"
"$tmp/macrotest"
xcrun clang "${flags[@]}" -fobjc-arc tests/test_voice.m -framework Cocoa -framework ApplicationServices -o "$tmp/voicetest"
"$tmp/voicetest"
xcrun clang "${flags[@]}" -fobjc-arc tests/test_focus.m -framework Cocoa -framework ApplicationServices -o "$tmp/focustest"
"$tmp/focustest"
mkdir -p "$app/Contents/MacOS"
cp config/Info.plist "$app/Contents/"
mkdir -p "$app/Contents/Resources"
cp resources/JoyGlide.icns "$app/Contents/Resources/"
cp -R resources/*.lproj "$app/Contents/Resources/"
xcrun clang "${flags[@]}" -mmacosx-version-min=13.0 -O2 -fobjc-arc src/main.m -framework UniformTypeIdentifiers -framework IOKit -framework CoreBluetooth -framework Cocoa -framework GameController -framework ApplicationServices -o "$app/Contents/MacOS/JoyGlide"
identity="${JG_SIGN_IDENTITY:-}"
identity_file="$HOME/.config/joyglide/signing-identity"
if [ "${1:-}" = package ]; then
 identity=-
 cp LICENSE NOTICE.md "$app/Contents/Resources/"
elif [ -z "$identity" ] && [ -f "$identity_file" ]; then
 identity=$(cat "$identity_file")
 if ! [[ "$identity" =~ ^[[:xdigit:]]{40}$ ]]; then
  echo "署名IDを確認してください: $identity_file" >&2
  exit 1
 fi
fi
codesign --force --options runtime --sign "${identity:--}" "$app"
if [ "${1:-}" != package ] && [ -d "$dest" ] && [ -z "${JG_SIGN_IDENTITY:-}" ]; then
 requirement=$(codesign -dr - "$dest" 2>&1 | sed -n 's/^.*designated => //p')
 if [[ "$requirement" == *certificate* ]]; then
  codesign --verify -R="$requirement" "$app" || {
   echo "署名が旧版と異なるため更新を中止しました。" >&2
   exit 1
  }
 fi
fi
codesign --verify "$app"
file "$app/Contents/MacOS/JoyGlide"
if [ "${1:-}" = check ]; then exit 0; fi
if [ "${1:-}" = package ]; then
 version=$(plutil -extract CFBundleShortVersionString raw config/Info.plist)
 zip="JoyGlide-v$version-macOS-arm64.zip"
 mkdir -p dist
 ditto -c -k --norsrc --keepParent "$app" "$tmp/$zip"
 ditto -x -k "$tmp/$zip" "$tmp/verify"
 codesign --verify --strict "$tmp/verify/JoyGlide.app"
 mv "$tmp/$zip" "dist/$zip"
 (cd dist && shasum -a 256 "$zip" > "$zip.sha256" && shasum -a 256 -c "$zip.sha256")
 exit 0
fi
if [ -e "$dest" ]; then bash scripts/Archive.sh "$dest"; fi
if pgrep -x JoyGlide >/dev/null; then
 osascript -e 'tell application id "local.joyglide.mac" to quit'
 for i in {1..50}; do
  if ! pgrep -x JoyGlide >/dev/null; then break; fi
  sleep 0.1
 done
 if pgrep -x JoyGlide >/dev/null; then echo "JoyGlide を終了して再実行してください。"; exit 1; fi
fi
if [ -e "$dest" ]; then
 backup="$tmp/previous.app"
 mv "$dest" "$backup"
fi
if ! mv "$app" "$dest"; then
 if [ -n "${backup:-}" ]; then mv "$backup" "$dest"; fi
 exit 1
fi
open "$dest"
