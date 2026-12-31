# ORRERY

**A living, interactive solar system in C++**

ORRERY is an interactive 3D desktop planetarium built with C++17 and raylib. The eight planets use NASA's textured GLB models, including Saturn's modeled ring system; the Sun and Moon use high-resolution procedural maps. A custom shader adds directional sunlight, subtle relief and an animated solar glow.

## Explore

- Smooth scroll zoom and drag-to-orbit camera
- NASA textured 3D models for Mercury, Venus, Earth, Mars, Jupiter, Saturn, Uranus and Neptune
- Directional solar lighting, relief shading and animated solar glow
- Eight orbiting planets, orbital paths, starfield and Saturn's modeled rings
- Earth’s Moon and a selected-planet locator
- Overview-to-planet camera flight, planet profiles, simulation clock, pause and three time speeds
- Keyboard: `Tab` next planet, `Space` pause, `1`/`2`/`3` speed, `O` orbits, `L` labels, `T` trails. Right or middle drag to rotate. Scroll to zoom.

## Download

Open the [Releases](../../releases) page for Windows, macOS and Linux builds. Build artifacts are generated automatically for each tagged release.

## Build from source

Requires CMake 3.20+, a C++17 compiler and an internet connection for the first configure (raylib is fetched automatically).

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
./build/orrery
```

On Windows, run `build/Release/orrery.exe` after building with Visual Studio. macOS and Linux run `build/orrery`.

## 3D model credits

Planet models are from NASA's [3D Resources](https://science.nasa.gov/3d-resources/) collection. NASA credits for these assets:

- Mercury, Venus, Jupiter, Saturn, Uranus and Neptune: NASA Visualization Technology Applications and Development (VTAD)
- Earth and Mars: NASA/JPL-Caltech

See NASA's pages for [Mercury](https://science.nasa.gov/resource/mercury-3d-model/), [Venus](https://science.nasa.gov/resource/venus-3d-model/), [Earth](https://science.nasa.gov/learn/heat/resource/earth-3d-model/), [Mars](https://science.nasa.gov/resource/planet-mars-3d-model/), [Jupiter](https://science.nasa.gov/resource/jupiter-3d-model/), [Saturn](https://science.nasa.gov/resource/saturn-3d-model/), [Uranus](https://science.nasa.gov/resource/uranus-3d-model/) and [Neptune](https://science.nasa.gov/resource/neptune-3d-model/).

## License

MIT. See [LICENSE](LICENSE).
