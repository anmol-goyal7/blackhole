#!/usr/bin/env bash
# Download the sky photo used by stage 5 into assets/sky.png
# Photo: The Milky Way panorama, ESO/S. Brunier, CC BY 4.0
#        https://www.eso.org/public/images/eso0932a/
# Needs: curl, ffmpeg
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
mkdir -p "$root/assets"

for tool in curl ffmpeg; do
  command -v "$tool" >/dev/null || { echo "missing: $tool (sudo pacman -S --needed curl ffmpeg)"; exit 1; }
done

tmp="$(mktemp --suffix=.jpg)"
trap 'rm -f "$tmp"' EXIT

echo "Downloading the sky photo (about 8 MB)..."
curl -fL --progress-bar -o "$tmp" https://cdn.eso.org/images/large/eso0932a.jpg

echo "Converting to PNG..."
ffmpeg -loglevel error -y -i "$tmp" "$root/assets/sky.png"
ls -lh "$root/assets/sky.png"
