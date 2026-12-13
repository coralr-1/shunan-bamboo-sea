#!/bin/zsh
set -e
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
./reel.sh
./.reel "$tmp/video.mp4" > "$tmp/steps"
if [[ -n "$DECK" ]];then
 python mix.py "$tmp" "../山水行_竹尖漫步横屏.mp4"
else
 python mix.py "$tmp" "../山水行_连续实机.mp4"
fi
