#!/bin/zsh
set -eo pipefail
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
./cliff.sh
if [[ -n "$PROOF" ]];then
 ff=$(python -c 'import imageio_ffmpeg as f; print(f.get_ffmpeg_exe())')
 ./.cliff | "$ff" -loglevel error -y -f rawvideo -s 540x960 -pix_fmt bgra -r 30 -i - -vf "scale=144:256,tile=7x3" -q:v 1 -frames:v 1 /tmp/zh9/cliffProof.jpg
else
 ./.cliff "$tmp/video.mp4" > "$tmp/steps"
 python mix.py "$tmp" "../山水行_崖道至天宝寨.mp4"
fi
