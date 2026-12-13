#!/bin/zsh
set -e
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
ff=$(python -c 'import imageio_ffmpeg as f; print(f.get_ffmpeg_exe())')
./orbit.sh
./.orbit "$tmp/orbit.mp4"
"$ff" -loglevel error -y -i "$tmp/orbit.mp4" -stream_loop -1 -i assets/forest.wav -map 0:v:0 -map 1:a:0 -vf scale=1080:1920:flags=lanczos -af "afade=in:st=0:d=0.36,afade=out:st=11.2:d=0.8" -t 12 -c:v libx264 -preset fast -crf 15 -pix_fmt yuv420p -c:a aac -b:a 160k -movflags +faststart ../山水行_旅拍环绕.mp4
