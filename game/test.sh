#!/bin/zsh
set -e
cd "$(dirname "$0")"
tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT
./collisiontest.sh
./.collisiontest
./walktest.sh
./.walktest > "$tmp/routes.csv"
python3 accuracy.py "$tmp/routes.csv"
for name in drivetest field journey; do
  "./$name.sh"
  "./.$name" "$tmp/$name"
done
