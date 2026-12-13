#!/bin/zsh
set -e
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
ff=$(python -c 'import imageio_ffmpeg as f; print(f.get_ffmpeg_exe())')
./reveal.sh
./.reveal "$tmp/shot.mp4"
"$ff" -loglevel error -y -i "$tmp/shot.mp4" -stream_loop -1 -i assets/brook.wav -stream_loop -1 -i assets/forest.wav -filter_complex "[1:a][2:a]amix=inputs=2:weights='1 0.46',afade=in:st=0:d=0.28,afade=out:st=7.38:d=0.62[s]" -map 0:v:0 -map "[s]" -t 8 -c:v copy -c:a aac -b:a 160k -movflags +faststart ../山水行_飞瀑留影.mp4
