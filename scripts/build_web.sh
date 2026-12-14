#!/usr/bin/env bash
# Build the stages/ sims for the browser (WebAssembly) into build-web/
# Each sim becomes build-web/<name>.html + .js + .wasm, e.g. build-web/02_burn.html
# Usage: scripts/build_web.sh            then: python -m http.server -d build-web 8000
# Needs: emscripten (emsdk in ~/tools/emsdk, or sudo pacman -S emscripten), cmake, eigen.
# raylib is downloaded and built for the web.
set -euo pipefail

root="$(cd "$(dirname "$0")/.." && pwd)"
out="$root/build-web"

# Find emscripten if it is not on PATH: emsdk (EMSDK or ~/tools/emsdk), then Arch's /usr/lib/emscripten
if ! command -v emcmake >/dev/null; then
  emsdk="${EMSDK:-$HOME/tools/emsdk}"
  if [ -f "$emsdk/emsdk_env.sh" ]; then
    source "$emsdk/emsdk_env.sh" >/dev/null 2>&1
  elif [ -x /usr/lib/emscripten/emcmake ]; then
    export PATH="/usr/lib/emscripten:$PATH"
  fi
fi
command -v emcmake >/dev/null || { echo "missing: emscripten (emsdk in ~/tools/emsdk, or sudo pacman -S emscripten)"; exit 1; }

emcmake cmake -S "$root" -B "$out" -DCMAKE_BUILD_TYPE=Release
cmake --build "$out" -j"$(nproc)"

ls -lh "$out"/*.html "$out"/*.js "$out"/*.wasm
