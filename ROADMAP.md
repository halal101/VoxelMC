# Roadmap

- Foundation: CMake, core lifecycle, jobs, tested headless voxel data systems.
- Desktop rendering: SDL3, Vulkan, VMA, shader toolchain, validation, camera.
- Landscape: async chunk streaming, mesh uploads, visibility and texture arrays.
- Sandbox: voxel collision, raycast interactions, hotbar, menus and world saves.
- Advanced world: biomes, caves, lighting, structures, water and ambient occlusion.
- Profiling: reproducible CPU/GPU measurements before memory/LOD optimization.
- Extensibility: versioned native SDK, example plugin, optional bounded Lua.
- Multiplayer: authoritative localhost server and two-client synchronization.
- Android: actual NDK builds, lifecycle, touch input, memory/thermal budgets.
- Editor and release: ImGui inspection, artifacts and documented runtime evidence.

See docs/DEVELOPMENT_STATUS.md for implemented features; roadmap entries alone
are not feature claims. First stable release scope follows the master spec.
