# blackhole

my attempt to simulate a blackhole from interstellar in c++

source - [arxiv.org/pdf/1502.03808](https://arxiv.org/pdf/1502.03808)

## progress till now

![camera rise](media/04_camera_rise.gif)

stage 4 video: the camera rises above the disk and the arch opens into a full ring ([full video](media/04_camera_rise.mp4))

![brightness](media/04_brightness.png)

stage 4: the gas now moves around the black hole, the side coming towards the camera looks brighter and the side going away looks darker

![disk](media/03_disk.png)

stage 3: a flat orange disk around the black hole, gravity bends light from its far side so it shows above and below the shadow

![shadow](media/02_shadow.png)

stage 2: one ray per pixel, the ones that fall in make the black shadow and the rest show a checkerboard sky

![rays](media/01_rays.gif)

stage 1: light rays bending around a black hole ([full video](media/01_rays.mp4))

## build

needs cmake, raylib and eigen

```
cmake -B build
cmake --build build
```

each stage becomes its own program, like `./build/blackhole_01_rays`
