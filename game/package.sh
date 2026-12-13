#!/bin/zsh
set -e
cd "$(dirname "$0")"
./build.sh
dst="../蜀南竹海·山水行.app"
mkdir -p "$dst/Contents/"{MacOS,Resources/assets}
cp Zhuhai "$dst/Contents/MacOS/"
cp forest.metal 署名.txt Icon.icns "$dst/Contents/Resources/"
cp assets/*.{png,wav,bin,json,jpg} "$dst/Contents/Resources/assets/"
cp Info.plist "$dst/Contents/"
codesign --force --sign - "$dst"
codesign --verify --deep --strict "$dst"
