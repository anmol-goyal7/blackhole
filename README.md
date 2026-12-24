# blackhole

my attempt to simulate calculations from interstellar

## Progress till now

![disk](media/03_disk.png)

Stage 3: a flat orange disk around the black hole, from 6 to 12 units out. The camera is level with the disk, so without gravity it would only be a thin line; light from the far side bends over and under the hole, so it shows up as a full ring around the shadow.

![shadow](media/02_shadow.png)

Stage 2: one ray per pixel traced through the black hole's gravity. Rays that fall in make the black shadow; the rest show a checkerboard sky, bent into rings near the edge (gravitational lensing).

![rays](media/01_rays.gif)

Stage 1: light rays bending around a black hole. Rays aimed closer than 3√3 ≈ 5.2 units from the centre fall in; the rest escape, some after wrapping around the hole.

## Stages

| Stage | Folder | Goal | Status | Video |
|---|---|---|---|---|
| 1 | `stages/01_rays` | Light rays bend around a black hole | done | [mp4](media/01_rays.mp4) |
| 2 | `stages/02_shadow` | 3D camera, one ray per pixel: the shadow against a warped sky | done | [png](media/02_shadow.png) |
| 3 | `stages/03_disk` | A flat disk around the black hole, bent into a ring by gravity | done | [png](media/03_disk.png) |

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
