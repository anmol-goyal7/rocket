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

## Build and run

```
cmake -S . -B build
cmake --build build
./build/rocket_01_fly
```

A stage only gets built once its `main.cpp` is non-empty.

## Recording

```bash
scripts/record.sh 01_fly                                       # drag a box with slurp, Ctrl+C to stop
WINDOW="stage 01 - flying rocket" scripts/record.sh 01_fly 22  # that window, 22 seconds, no input
```

`GEOMETRY="x,y WxH"` records an exact region and `FPS` changes the frame rate (default 60). It writes `media/<name>.mp4` (H.264, yuv420p, even-sized and faststart, so it can go straight onto X) and `media/<name>.gif`. Needs wf-recorder, slurp, ffmpeg and jq (Wayland / Hyprland).

To make the recording in `media/`:

```bash
./build/rocket_01_fly &
sleep 1   # let the window finish opening
WINDOW="stage 01 - flying rocket" scripts/record.sh 01_fly 22
```
