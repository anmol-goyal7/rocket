# rocket

Rocket simulation in C++ with raylib, built up in stages.

## Progress till now

![burn](media/02_burn.gif)

Stage 2: the Falcon 9 burns its 395.7 t of first-stage propellant, getting lighter as it climbs; the engines cut off when the tanks run dry (~144 s), then it coasts and falls back. Broadcast-style HUD: T+ clock, speed, altitude, fuel, engine status and flight phase.

## Stages

| Stage | Folder | Goal | Video |
|---|---|---|---|
| 1 | `stages/01_fly` | A rectangle launches from the bottom of the window and speeds up under thrust and gravity | [mp4](media/01_fly.mp4) |
| 2 | `stages/02_burn` | The engine burns fuel, so the rocket gets lighter and accelerates harder until the tanks run dry | [mp4](media/02_burn.mp4) |
| 3 | `stages/03_drag` | Air drag, with air that thins out with altitude, slows the rocket on the way up and on the way down | |

## Build and run

```
cmake -S . -B build
cmake --build build
./build/rocket_01_fly    # stage 1, 800x800 window
./build/rocket_02_burn   # stage 2, fullscreen (esc to quit)
./build/rocket_03_drag   # stage 3, fullscreen (esc to quit)
```

Each stage folder becomes its own program, `stages/<name>` -> `rocket_<name>`. A stage only gets built once its `main.cpp` is non-empty.

Web, into `build-web/` (one `.html`, `.js` and `.wasm` per stage):

```bash
scripts/build_web.sh
python -m http.server -d build-web 8000   # then open localhost:8000/02_burn.html
```

Needs Emscripten (emsdk in `~/tools/emsdk`, or `sudo pacman -S emscripten`). raylib is downloaded and built for the web. In the browser, stage 2 fills the whole window at the screen's real resolution (devicePixelRatio) and re-fits on resize, so a fullscreen browser looks the same as the native build.

Stage 2 runs live on [anmol-goyal7.github.io/demos/rocket](https://anmol-goyal7.github.io/demos/rocket/).

## Recording

```bash
scripts/record.sh 02_burn                                        # drag a box with slurp, Ctrl+C to stop
WINDOW="stage 02 - burning fuel" scripts/record.sh 02_burn 25    # that window, 25 seconds, no input
GEOMETRY="0,0 1920x1080" scripts/record.sh 02_burn 25            # an exact region, e.g. the whole fullscreen sim
```

`GEOMETRY="x,y WxH"` records an exact region and `FPS` changes the frame rate (default 60). It writes `media/<name>.mp4` (H.264, yuv420p, even-sized and faststart, so it can go straight onto X) and `media/<name>.gif`. Needs wf-recorder, slurp, ffmpeg and jq (Wayland / Hyprland).

To make the recordings in `media/`:

| Stage | Window title | Length |
|---|---|---|
| 1 | `stage 01 - flying rocket` | 22 s |
| 2 | `stage 02 - burning fuel` | 25 s (liftoff; the full flight is ~10 min) |

```bash
./build/rocket_02_burn &
sleep 1   # let the window finish opening
WINDOW="stage 02 - burning fuel" scripts/record.sh 02_burn 25
```

Stage 2 is fullscreen, so if the `WINDOW` lookup fails, use `GEOMETRY` with your monitor size (`hyprctl monitors -j`).
