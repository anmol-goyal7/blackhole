#!/usr/bin/env bash
# Join build/frames/<name>/frame_0000.png, frame_0001.png, ... into media/<name>.mp4 and media/<name>.gif
# Usage: scripts/frames_to_video.sh 04_camera_rise
#   FPS=30            frames per second (default 30)
# The MP4 is ready to post (X etc.): H.264 High, yuv420p (tv range), even size, faststart.
# Needs: ffmpeg
set -euo pipefail

name="${1:?usage: scripts/frames_to_video.sh <name>   e.g. 04_camera_rise}"
fps="${FPS:-30}"
root="$(cd "$(dirname "$0")/.." && pwd)"
frames="$root/build/frames/$name"
out="$root/media"

command -v ffmpeg >/dev/null || { echo "missing: ffmpeg (sudo pacman -S --needed ffmpeg)"; exit 1; }
[ -f "$frames/frame_0000.png" ] || { echo "no frames in build/frames/$name (expected frame_0000.png first)"; exit 1; }

echo "Encoding MP4..."
ffmpeg -loglevel error -y -framerate "$fps" -i "$frames/frame_%04d.png" -an \
  -vf "crop=trunc(iw/2)*2:trunc(ih/2)*2,scale=out_range=tv,format=yuv420p" -color_range tv \
  -c:v libx264 -preset slow -crf 14 -profile:v high -movflags +faststart \
  "$out/$name.mp4"

echo "Making GIF..."
ffmpeg -loglevel error -y -i "$out/$name.mp4" \
  -vf "fps=15,scale=480:-1:flags=lanczos,split[a][b];[a]palettegen[p];[b][p]paletteuse" \
  "$out/$name.gif"

ls -lh "$out/$name.mp4" "$out/$name.gif"
