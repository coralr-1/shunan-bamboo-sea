#!/bin/zsh
set -eo pipefail
cd "$(dirname "$0")"
ff=$(python -c 'import imageio_ffmpeg as f; print(f.get_ffmpeg_exe())')
zsh temple.sh
if [[ -n "$PROOF" ]]; then
 ./.temple | "$ff" -loglevel error -y -f rawvideo -s 540x960 -pix_fmt bgra -r 30 -i - -vf "scale=180:320,tile=7x1" -frames:v 1 /tmp/zh_temple.jpg
else
 ./.temple final | "$ff" -loglevel error -y -f rawvideo -s 2160x3840 -pix_fmt bgra -r 30 -i - -stream_loop -1 -i assets/forest.wav -map 0:v:0 -map 1:a:0 -af "afade=in:st=0:d=0.36,afade=out:st=11.2:d=0.8" -t 12 -c:v libx264 -preset fast -crf 15 -pix_fmt yuv420p -c:a aac -b:a 160k -movflags +faststart ../山水行_寺前留影4K.mp4
fi
