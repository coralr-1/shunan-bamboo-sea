#!/bin/zsh
set -e
cd "$(dirname "$0")"
clang++ -O3 -std=c++20 -ffast-math -Wno-c++11-narrowing -fobjc-arc -framework CoreMedia -framework CoreVideo -framework AVFoundation -framework Cocoa -framework Metal -framework MetalKit -framework QuartzCore collisiontest.mm -o .collisiontest
