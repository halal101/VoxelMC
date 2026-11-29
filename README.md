# VoxelMC

An original, modular **C++23 voxel engine** under active development. MIT licensed;
independent of Minecraft code and assets.

The current implementation is a tested headless foundation: generate, query,
edit, mesh, compress, save and reload voxel sections. **The playable SDL3/Vulkan
sandbox is not implemented yet.**

## Implemented

- Explicit engine lifetime, bounded fixed simulation steps, logging, typed TOML
  configuration and mutation-safe owner-thread events.
- Bounded native worker pool: priority/FIFO, dependencies, cooperative
  cancellation, exception propagation and graceful draining shutdown.
- Signed 64-bit world coordinates, negative-coordinate conversion,
  camera-relative arithmetic and 16³ palette/bit-packed sections.
- Namespaced block registry, frozen read access, chunk revision/state guards,
  atomic edit batches and bounded asynchronous generation requests.
- Seeded gradient/fractal terrain, climate samples, five biome classifications,
  strata, surface materials and sea level. Forest classification has no trees yet.
- CPU reference, hidden-face and greedy meshing with neighbor boundaries and
  separate opaque/cutout/transparent quad lists.
- Versioned Zstandard single-section archives: stable names, CRC32, bounded
  parsing, unknown-version rejection and atomic replacement.
- GoogleTest, Google Benchmark, CMake presets and desktop GitHub Actions.

## Build and run

Requires CMake 3.25+, Ninja, Git and a C++23 standard library with `std::expected`.
Linux is tested with GCC 14.2. Windows presets target current x64 MSVC; local
Windows execution is not verified. First configure downloads pinned sources.
No GPU or display server is required.

```sh
git clone https://github.com/halal101/VoxelMC.git
cd VoxelMC
cmake --preset linux-debug
cmake --build --preset linux-debug --parallel 4
ctest --preset linux-debug
./build/linux-debug/voxelmc_world_demo /tmp/example.vxc 42
./build/linux-debug/voxelmc_server configs/headless.toml
```

The world demo asynchronously generates nine sections, edits and meshes the
central section, saves it and verifies every reloaded block. Provide an existing
output directory and an optional unsigned 64-bit seed. See the
[headless tutorial](docs/tutorials/headless-world.md).
The server target currently runs a finite lifecycle diagnostic without sockets.

On Windows, open an x64 MSVC developer prompt and use `windows-debug`; use
`build/windows-debug/voxelmc_world_demo.exe example.vxc 42` to run the demo.

Other presets: `linux-release`, `linux-asan`, `linux-ubsan`, `linux-tsan`,
`windows-release`. CMake options:

| Option | Default | Purpose |
| --- | --- | --- |
| VOXELMC_BUILD_TESTS | ON | Headless GoogleTest/CTest suite |
| VOXELMC_BUILD_WORLD_DEMO | ON | Generate/edit/mesh/save example |
| VOXELMC_BUILD_SERVER | ON | Finite lifecycle diagnostic |
| VOXELMC_BUILD_BENCHMARKS | OFF | Google Benchmark executable |
| VOXELMC_SANITIZER | empty | address, undefined or thread on supported compilers |

Only implemented feature switches are exposed. Rendering, Lua, networking,
Android, editor and plugin switches will arrive with functional subsystems.

## Modules and documentation

`voxelmc_core` owns lifecycle, configuration, events and jobs. `voxelmc_world`
contains coordinate, block, section, terrain, mesh and archive APIs. Applications
own these objects and use the public `engine/include/voxelmc` interfaces.
Neither module includes graphics or windowing dependencies.

- [Architecture and ownership](ARCHITECTURE.md)
- [Chunk lifecycle](docs/architecture/chunk-lifecycle.md)
- [Coordinates](docs/architecture/coordinates.md)
- [Scheduler](docs/architecture/jobs.md)
- [CPU meshing](docs/architecture/meshing.md)
- [Binary archive format](docs/architecture/storage-format.md)
- [Tests](docs/TESTING.md) and [dependencies](docs/DEPENDENCIES.md)
- [Development status](docs/DEVELOPMENT_STATUS.md), [known limits](docs/KNOWN_ISSUES.md)
- [Performance evidence](docs/PERFORMANCE.md) and [roadmap](ROADMAP.md)

Full region storage, automatic camera-driven streaming, lighting, physics,
rendering, player controls, ECS, SDK/Lua, multiplayer, Android and editor remain
future work. CI configuration is not evidence of a completed CI run; platform
verification is tracked explicitly. See [CONTRIBUTING.md](CONTRIBUTING.md) and
[LICENSE](LICENSE).
