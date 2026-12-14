# rocket

Rocket simulation in C++ with raylib, built up in stages.

## Progress till now

![fly](media/01_fly.gif)

A Falcon 9 (549,054 kg, 7,607 kN at sea level) lifting off in a vacuum with constant mass, with a HUD showing time, altitude and speed.

## Stages

| Stage | Folder | Goal | Video |
|---|---|---|---|
| 1 | `stages/01_fly` | A rectangle launches from the bottom of the window and speeds up under thrust and gravity | [mp4](media/01_fly.mp4) |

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
