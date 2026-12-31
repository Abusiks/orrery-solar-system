# ORRERY

**A living, interactive solar system in C++**

ORRERY is a small, atmospheric 3D desktop planetarium. Glide between all eight planets, watch them orbit, and explore at your own pace. Built with C++17 and raylib.

## Explore

- Smooth scroll zoom and drag-to-orbit camera
- Eight orbiting planets, orbital paths, starfield and animated Saturn rings
- Earth’s moon, atmospheric edge glow and selected-planet locator
- Planet facts, simulation clock, pause and three time speeds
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

## License

MIT. See [LICENSE](LICENSE).
