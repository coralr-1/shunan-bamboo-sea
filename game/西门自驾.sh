#!/bin/zsh
set -e
cd "$(dirname "$0")"
tmp=$(mktemp -d)
./motorfilm.sh
./.motorfilm "$tmp/video.mp4" > "$tmp/drive"
python3 drive_audio.py "$tmp" "../山水行_西门自驾.mp4"
ff=$(python3 -c 'import imageio_ffmpeg as f;print(f.get_ffmpeg_exe())')
"$ff" -loglevel error -y -i "../山水行_西门自驾.mp4" -vf "select='eq(n,0)+eq(n,170)+eq(n,424)',scale=448:252:flags=lanczos,tile=3x1" -frames:v 1 -q:v 2 "../山水行截图/西门自驾三帧.jpg"
rm -f "$tmp/video.mp4" "$tmp/mix.wav" "$tmp/drive"
rmdir "$tmp"
