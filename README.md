# blackhole

my attempt to simulate calculations from interstellar

## Progress till now

![rays](media/01_rays.gif)

Stage 1: light rays bending around a black hole. Rays aimed closer than 3√3 ≈ 5.2 units from the centre fall in; the rest escape, some after wrapping around the hole.

## Stages

| Stage | Folder | Goal | Status | Video |
|---|---|---|---|---|
| 1 | `stages/01_rays` | Light rays bend around a black hole | done | [mp4](media/01_rays.mp4) |

## Recording

```bash
scripts/record.sh 01_rays                                   # drag a box with slurp, Ctrl+C to stop
WINDOW="blackhole: 01 rays" scripts/record.sh 01_rays 12    # that window, 12 seconds, no input
```

`GEOMETRY="x,y WxH"` records an exact region and `FPS` changes the frame rate (default 60). It writes `media/<name>.mp4` (H.264, yuv420p, even-sized and faststart, so it can go straight onto X) and `media/<name>.gif`. Needs wf-recorder, slurp, ffmpeg and jq (Wayland / Hyprland).

To make the recordings in `media/`:

| Stage | Window title | Length |
|---|---|---|
| 1 | `blackhole: 01 rays` | 12 s |

```bash
./build/blackhole_01_rays &
sleep 1   # let the window finish opening
WINDOW="blackhole: 01 rays" scripts/record.sh 01_rays 12
```
