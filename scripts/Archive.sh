#!/bin/bash
set -eu
src=$1
root="$HOME/Library/Application Support/JoyGlide/Backups"
mkdir -p "$root"
dir=$(mktemp -d "$root/$(date +%Y%m%d-%H%M%S).XXXXXX")
ditto -c -k --keepParent "$src" "$dir/JoyGlide.zip"
unzip -tq "$dir/JoyGlide.zip"
echo "旧版を保存しました $dir/JoyGlide.zip"
