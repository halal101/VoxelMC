# VoxelMC

An original C++23 voxel engine under active development, licensed under MIT.
The current milestone is a reusable, headless engine foundation. A playable
SDL3/Vulkan sandbox is planned; this repository does not yet contain one.

## Build

Requirements: CMake 3.25+, Ninja, Git, and a C++23 compiler with `std::expected`
(GCC 14+ or current MSVC). Initial configuration downloads pinned dependencies.

```sh
cmake --preset linux-debug
cmake --build --preset linux-debug --parallel 4
ctest --preset linux-debug
./build/linux-debug/voxelmc_server configs/headless.toml
```

Windows: use an x64 MSVC developer prompt and the `windows-debug` preset.
The server target currently runs a finite headless diagnostic, without sockets.
Use `linux-release`, `linux-asan`, or `linux-ubsan` for other configurations.
No GPU, display server, Vulkan SDK, or proprietary game assets are required.

## Architecture and status

`voxelmc_core` provides configuration, lifecycle, events, fixed simulation steps,
and priority jobs. Application code owns the engine and its worker pool.
Public headers live in `engine/include/voxelmc`. Tests use GoogleTest.

See [implementation plan](docs/IMPLEMENTATION_PLAN.md),
[roadmap](ROADMAP.md), and [contribution guide](CONTRIBUTING.md).
CI configuration is included; its presence alone is not proof of a passing run.
