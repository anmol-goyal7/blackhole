# blackhole

my attempt to simulate a blackhole from interstellar in c++

source - [arxiv.org/pdf/1502.03808](https://arxiv.org/pdf/1502.03808)

## progress till now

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
