# blackhole

my attempt to simulate a blackhole from interstellar in c++

source - [arxiv.org/pdf/1502.03808](https://arxiv.org/pdf/1502.03808)

## build

needs cmake, raylib and eigen

```
cmake -B build
cmake --build build
```

each stage becomes its own program, like `./build/blackhole_01_rays`
