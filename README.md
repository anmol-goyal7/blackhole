# blackhole

my attempt to simulate a blackhole from interstellar in c++

source - [arxiv.org/pdf/1502.03808](https://arxiv.org/pdf/1502.03808)

## progress till now

![video](media/05_video.gif)

stage 5 video: the gas moves around the black hole while the camera rises ([full video in 1080p](media/05_video.mp4))

![look](media/05_look.png)

stage 5: thick glowing gas with dust in it, coloured by its heat, and the milky way behind the black hole

sky: [ESO/S. Brunier](https://www.eso.org/public/images/eso0932a/), CC BY 4.0, darkened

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

stage 5 also needs the sky photo, `scripts/get_sky.sh` downloads it
