#!/usr/bin/env bash
# Record a running simulation window into media/<name>.mp4 and media/<name>.gif
# Usage: scripts/record.sh 01_fly [seconds]
#   no seconds:       press Ctrl+C to stop
#   WINDOW="title"    record that Hyprland window instead of dragging a box with slurp
#   GEOMETRY="x,y WxH" record exactly that region
#   FPS=60            capture frame rate (default 60, same as the sims)
# The MP4 is ready to post (X etc.): H.264 High, yuv420p (tv range), even size, faststart.
# Needs: wf-recorder, slurp, ffmpeg (Wayland / Hyprland), jq for WINDOW
set -euo pipefail

name="${1:?usage: scripts/record.sh <name> [seconds]   e.g. 01_fly 22}"
seconds="${2:-}"
fps="${FPS:-60}"
root="$(cd "$(dirname "$0")/.." && pwd)"
out="$root/media"
mkdir -p "$out"

for tool in wf-recorder slurp ffmpeg; do
  command -v "$tool" >/dev/null || { echo "missing: $tool (sudo pacman -S --needed wf-recorder slurp ffmpeg)"; exit 1; }
done

if [ -n "${GEOMETRY:-}" ]; then
  geometry="$GEOMETRY"
elif [ -n "${WINDOW:-}" ]; then
  geometry="$(hyprctl clients -j | jq -r --arg t "$WINDOW" \
    'map(select(.title == $t)) | first | select(.) | "\(.at[0]),\(.at[1]) \(.size[0])x\(.size[1])"')"
  [ -n "$geometry" ] || { echo "no window titled '$WINDOW'"; exit 1; }
else
  echo "Drag a box around the simulation window."
  geometry="$(slurp)"
fi

raw="$(mktemp --suffix=.mp4)"
trap 'rm -f "$raw"' EXIT

if [ -n "$seconds" ]; then
  echo "Recording $geometry for ${seconds}s at ${fps} fps..."
  timeout -s INT "$seconds" wf-recorder -r "$fps" -g "$geometry" -f "$raw" -y >/dev/null 2>&1 || true
else
  echo "Recording $geometry at ${fps} fps. Press Ctrl+C to stop."
  wf-recorder -r "$fps" -g "$geometry" -f "$raw" -y || true
fi

echo "Encoding MP4..."
ffmpeg -loglevel error -y -i "$raw" -an \
  -vf "crop=trunc(iw/2)*2:trunc(ih/2)*2,scale=out_range=tv,format=yuv420p" -color_range tv \
  -c:v libx264 -preset slow -crf 18 -profile:v high -r "$fps" -movflags +faststart \
  "$out/$name.mp4"

echo "Making GIF..."
ffmpeg -loglevel error -y -i "$out/$name.mp4" \
  -vf "fps=30,scale=480:-1:flags=lanczos,split[a][b];[a]palettegen[p];[b][p]paletteuse" \
  "$out/$name.gif"

ls -lh "$out/$name.mp4" "$out/$name.gif"
