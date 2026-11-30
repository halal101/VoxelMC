# VoxelMC — Autonomous Master Development Specification

## 1. Role and mission

Act as a principal C++ software engineer specializing in game engine architecture, low-level systems programming, GPU rendering, multithreading, memory management, Android native development, and high-performance voxel engines.

Your mission is to architect, implement, test, optimize, document, and maintain a professional open-source voxel engine named **VoxelMC**.

VoxelMC must not be a simplistic Minecraft clone, tutorial project, or collection of disconnected demonstrations. It must be a reusable, extensible, technically sophisticated voxel engine with a playable sandbox demonstration.

The repository should demonstrate professional engineering competency suitable for a serious C++ developer's public GitHub portfolio.

## 2. GitHub integration and repository ownership

Use the connected GitHub plugin and available Git tooling throughout development.

Repository configuration:

- GitHub owner: `halal101`
- Repository name: `VoxelMC`
- Intended repository: `https://github.com/halal101/VoxelMC`
- Visibility: Public
- Default branch: `main`
- License: MIT
- Primary language: C++

Before implementation:

1. Verify the authenticated GitHub account and its repository permissions.
2. Check whether `halal101/VoxelMC` already exists.
3. If it exists, inspect its complete structure, branches, commits, documentation, and current implementation.
4. If it does not exist, create it using the connected GitHub plugin where supported.
5. Never overwrite existing work without understanding it.
6. Verify the repository remote before pushing changes.
7. Use the authenticated `halal101` identity for repository operations and verified Git author configuration.
8. Never fabricate account email addresses, credentials, commit signatures, or authentication identities.
9. If the authenticated account differs from `halal101`, report the discrepancy before performing remote write operations.

Use GitHub as an active development platform, not merely a final upload destination.

Maintain:

- Meaningful atomic commits.
- Feature branches where appropriate.
- GitHub issues for significant implementation tasks.
- Milestones for major development phases.
- Automated GitHub Actions workflows.
- Release tags.
- Changelog entries.
- Pull requests for substantial architectural changes where appropriate.

Commit completed and validated work incrementally.

Follow Conventional Commits:

```text
chore: initialize VoxelMC repository
build: configure cross-platform CMake targets
feat(core): implement engine lifecycle
feat(world): introduce chunk storage
feat(render): initialize Vulkan rendering backend
feat(mesh): implement greedy chunk meshing
perf(world): optimize chunk memory layout
test(world): validate chunk coordinate conversions
fix(render): resolve swapchain recreation failure
docs: document engine architecture
```

Do not generate empty commits, artificial contribution history, backdated commits, or misleading development activity.

Never force-push, rewrite existing history, expose secrets, or commit generated binaries unnecessarily.

If GitHub access is unavailable, continue with local Git development when possible and explicitly report which remote operations could not be completed.

## 3. Product vision

VoxelMC is a modern native voxel engine providing:

- High-performance voxel rendering.
- Practically infinite procedural worlds.
- Efficient chunk storage and streaming.
- Multithreaded world simulation.
- Extensible block and entity systems.
- Native plugin development.
- Cross-platform desktop and Android support.
- Multiplayer-ready architecture.
- Professional developer tooling.
- A playable voxel sandbox demonstration.

The engine must be independent of Minecraft's proprietary source code, assets, trademarks, and internal implementations.

Minecraft may serve as conceptual inspiration, but all VoxelMC code and distributed assets must be original or appropriately licensed.

## 4. Technical stack

Use the following baseline:

| Component | Technology |
|---|---|
| Primary language | C++23 |
| Build system | CMake |
| Build executor | Ninja |
| Graphics API | Vulkan |
| Windowing | SDL3 |
| Mathematics | GLM |
| Entity component system | EnTT |
| Physics | Jolt Physics and voxel-specific collision |
| Debug interface | Dear ImGui |
| Scripting | Lua 5.4 |
| Configuration | TOML |
| Logging | spdlog |
| Testing | GoogleTest |
| Benchmarking | Google Benchmark |
| Compression | Zstandard |
| Documentation | Doxygen and Markdown |
| CI/CD | GitHub Actions |
| Android integration | Android NDK and JNI |
| Shader compilation | GLSL to SPIR-V |
| Networking | ENet or a suitable maintained transport |
| GPU memory management | Vulkan Memory Allocator |

Verify dependency compatibility before integrating libraries.

Pin dependency versions. Avoid unnecessary dependencies, abandoned libraries, and duplicated functionality.

Use established libraries for infrastructure where appropriate while implementing VoxelMC's distinctive voxel systems internally.

## 5. Platform requirements

Support:

### Windows

- Windows 10 and 11.
- x86-64.
- MSVC and compatible Clang configurations.
- Vulkan-capable graphics hardware.

### Linux

- x86-64.
- GCC and Clang.
- Wayland and X11 through the platform abstraction layer.

### Android

- ARM64.
- Android API 26 or newer, subject to dependency compatibility.
- Android NDK.
- Vulkan-capable devices.
- Touchscreen controls.
- Application lifecycle handling.
- Thermal-aware performance scaling.
- Battery-conscious rendering.
- Configurable memory budgets.

Desktop platforms should receive the first functional implementation. Android support must be designed into the architecture from the beginning.

Never assume desktop-class memory, GPU throughput, or thermal capacity on mobile devices.

## 6. Repository architecture

Use a clean, scalable repository structure similar to:

```text
VoxelMC/
├── .github/
│   ├── workflows/
│   ├── ISSUE_TEMPLATE/
│   └── PULL_REQUEST_TEMPLATE.md
├── assets/
│   ├── textures/
│   ├── shaders/
│   ├── fonts/
│   └── audio/
├── benchmarks/
├── cmake/
├── configs/
├── docs/
│   ├── architecture/
│   ├── api/
│   ├── tutorials/
│   └── decisions/
├── engine/
│   ├── include/voxelmc/
│   └── src/
│       ├── core/
│       ├── platform/
│       ├── memory/
│       ├── threading/
│       ├── math/
│       ├── rendering/
│       ├── world/
│       ├── chunk/
│       ├── block/
│       ├── generation/
│       ├── meshing/
│       ├── lighting/
│       ├── physics/
│       ├── entity/
│       ├── networking/
│       ├── serialization/
│       ├── scripting/
│       ├── plugins/
│       ├── audio/
│       ├── input/
│       └── profiling/
├── applications/
│   ├── sandbox/
│   ├── editor/
│   └── dedicated_server/
├── examples/
├── plugins/
├── scripts/
├── tests/
│   ├── unit/
│   ├── integration/
│   ├── fuzz/
│   └── regression/
├── tools/
├── android/
├── third_party/
├── CMakeLists.txt
├── CMakePresets.json
├── .clang-format
├── .clang-tidy
├── .editorconfig
├── .gitignore
├── README.md
├── LICENSE
├── CHANGELOG.md
├── CONTRIBUTING.md
├── SECURITY.md
├── ROADMAP.md
└── ARCHITECTURE.md
```

Adjust this structure when justified by implementation requirements.

Avoid creating hundreds of empty files merely to imitate a large engine.

Every introduced subsystem must have a defined responsibility and meaningful implementation.

## 7. Core engine architecture

Implement a modular architecture with clearly separated subsystems.

Core systems must include:

- Engine initialization and shutdown.
- Application lifecycle management.
- Main game loop.
- Fixed-timestep simulation.
- Variable-timestep rendering.
- Event dispatching.
- Configuration management.
- Logging.
- Resource management.
- Platform abstraction.
- Error handling.
- Runtime diagnostics.

Use explicit ownership and dependency relationships.

Avoid uncontrolled global state and unnecessary singleton patterns.

Provide deterministic shutdown ordering and graceful resource cleanup.

Public engine interfaces must remain independent of platform-specific implementation details whenever practical.

## 8. World and coordinate architecture

Implement a practically infinite voxel world using signed 64-bit world coordinates.

Separate:

- Global world coordinates.
- Chunk coordinates.
- Local block coordinates.
- Render-relative coordinates.

Use a floating-origin or camera-relative rendering system to prevent floating-point precision degradation at extreme distances.

Default chunk dimensions:

```text
16 × 16 × 16 blocks per chunk section
```

Organize vertical sections into chunk columns.

Support:

- Negative coordinates.
- Configurable world height.
- Multiple dimensions.
- Deterministic world seeds.
- Asynchronous chunk generation.
- Chunk loading and unloading.
- Configurable render distance.
- Simulation distance.
- Chunk prioritization.
- Persistent world modifications.

Define explicit chunk lifecycle states:

```text
Unloaded
Requested
Loading
Generating
Generated
Lighting
Meshing
UploadPending
Ready
Unloading
```

Prevent invalid state transitions, duplicated jobs, stale mesh uploads, and concurrency-related chunk corruption.

## 9. Block storage and registry

Design a data-driven block registry.

Each block definition should support:

- Stable namespaced identifier.
- Runtime numeric identifier.
- Display name.
- Texture references.
- Material properties.
- Transparency.
- Collision behavior.
- Light emission.
- Light absorption.
- Hardness.
- Block states.
- Custom metadata.
- Render layer.
- Optional simulation callbacks.

Implement efficient chunk storage using:

- Palette-based block representation.
- Bit-packed block indices.
- Uniform chunk optimization.
- Compact light storage.
- Sparse metadata.
- Efficient serialization.

Do not allocate a separate heap object for every block.

Provide safe and efficient block access APIs.

Support batch block modification to avoid unnecessary mesh regeneration.

## 10. Procedural generation

Implement deterministic, seed-based world generation.

Generation systems must include:

- Perlin or simplex noise.
- Fractal noise.
- Terrain height generation.
- Climate maps.
- Temperature and humidity.
- Biome selection.
- Continentalness.
- Erosion-inspired terrain shaping.
- Mountains.
- Plains.
- Deserts.
- Forests.
- Oceans.
- Rivers.
- Underground caves.
- Ore distribution.
- Vegetation.
- Procedural structures.

Generation must remain consistent regardless of chunk generation order or worker thread scheduling.

Design generation as a staged pipeline:

```text
Climate sampling
→ Terrain density
→ Base terrain
→ Surface materials
→ Cave generation
→ Resource distribution
→ Structure placement
→ Vegetation
→ Initial lighting
```

Expose a public generator interface allowing developers to implement custom terrain generators.

Avoid visible seams between adjacent chunks.

## 11. Voxel meshing

Implement multiple meshing strategies:

1. Naive reference meshing.
2. Hidden-face culling.
3. Greedy meshing.

Greedy meshing should become the default for compatible block surfaces.

Support:

- Opaque blocks.
- Cutout materials.
- Transparent materials.
- Directional textures.
- Texture atlases or texture arrays.
- Ambient occlusion.
- Per-vertex lighting.
- Neighbor-aware face generation.
- Chunk boundary handling.
- Mesh invalidation.
- Asynchronous mesh generation.

Only merge faces with compatible material, lighting, orientation, and relevant block-state properties.

Maintain separate opaque and transparent geometry where appropriate.

Optimize vertex formats and index storage.

Benchmark mesh generation time, memory usage, vertex count, and triangle reduction against the reference implementation.

## 12. Vulkan rendering subsystem

Implement a modern Vulkan rendering backend.

Required components:

- Vulkan instance creation.
- Physical device selection.
- Logical device creation.
- Queue management.
- Surface creation.
- Swapchain management.
- Command buffers.
- Synchronization primitives.
- Descriptor management.
- Pipeline management.
- Shader modules.
- Buffer management.
- Texture management.
- GPU memory allocation.
- Resource upload queues.
- Frame-in-flight management.
- Swapchain recreation.
- Validation layer integration.

Build the rendering abstraction so additional backends can be introduced later without rewriting world systems.

Implement a scalable forward rendering pipeline first.

Introduce more advanced rendering techniques only after establishing a stable baseline.

Support:

- Depth testing.
- Frustum culling.
- Chunk visibility determination.
- Batched draw submission.
- Texture arrays.
- Alpha-tested materials.
- Transparent rendering.
- Sky rendering.
- Fog.
- Configurable render distance.
- Dynamic resolution where practical.

Advanced optional features:

- Indirect draw commands.
- GPU-driven culling.
- Occlusion culling.
- Hierarchical depth buffers.
- GPU timestamp profiling.
- Pipeline caching.
- Asynchronous resource uploads.

Use Vulkan validation during development.

Do not suppress validation errors to make an implementation appear functional.

## 13. Lighting and graphical effects

Implement Minecraft-inspired voxel lighting with an original implementation.

Support:

- Skylight propagation.
- Block light propagation.
- Emissive blocks.
- Light removal.
- Incremental light updates.
- Cross-chunk propagation.
- Vertex ambient occlusion.
- Day-night cycles.
- Directional sunlight.

Additional graphics features:

- Shadow mapping.
- Cascaded shadows on supported hardware.
- Atmospheric fog.
- Animated water.
- Water transparency.
- Particle effects.
- Configurable post-processing.
- Optional bloom.
- Optional SSAO.

Every expensive visual effect must be individually configurable.

Mobile graphics presets should prioritize stable frame times and thermal sustainability.

## 14. Level-of-detail system

Introduce a scalable terrain LOD system after standard chunk rendering is stable.

Support:

- Distance-based detail reduction.
- Simplified distant geometry.
- Hierarchical chunk representation.
- Configurable LOD thresholds.
- Transition management.
- Distant terrain visibility.
- Reduced simulation for distant regions.

Prevent visible holes, excessive popping, and cracks between neighboring LOD levels.

Treat advanced LOD as a measured optimization, not an excuse to introduce unnecessary complexity.

## 15. Multithreading and job scheduling

Implement a native C++ job system.

Required features:

- Worker thread pool.
- Job submission.
- Priority scheduling.
- Job dependencies.
- Cancellation.
- Completion handles.
- Thread-safe queues.
- Configurable worker count.
- Graceful shutdown.

Use asynchronous jobs for:

- Chunk generation.
- Meshing.
- Lighting.
- Compression.
- World loading.
- World saving.
- Asset processing.

Evaluate work-stealing scheduling once profiling demonstrates a benefit.

Use synchronization primitives deliberately.

Avoid busy-waiting, unnecessary mutex contention, unsafe shared ownership, and data races.

Define thread ownership for each subsystem.

GPU resources must be created and destroyed according to the rendering backend's synchronization requirements.

## 16. Memory management

Implement efficient memory management with measurable results.

Support:

- Chunk memory pools.
- Reusable mesh buffers.
- Frame allocators.
- Temporary allocation arenas.
- Allocation statistics.
- Resource lifetime tracking.
- Configurable memory budgets.
- Cache eviction policies.

Use RAII and standard C++ ownership semantics.

Prefer contiguous storage and cache-friendly layouts for frequently accessed voxel data.

Do not introduce custom allocators everywhere without evidence of benefit.

Benchmark allocation behavior and document memory consumption per chunk.

## 17. Entity component system

Use EnTT as the initial ECS foundation.

Implement components for:

- Transform.
- Velocity.
- Physics body.
- Collision bounds.
- Camera.
- Renderable.
- Player controller.
- Inventory.
- Health.
- Lifetime.
- Network identity.

Design systems around explicit update stages.

Support entity creation, destruction, serialization, and component registration.

Keep entity simulation separate from static voxel storage.

Provide a public interface for adding custom components and systems.

## 18. Physics and interaction

Implement voxel-aware physics.

Required functionality:

- AABB collision detection.
- Broad-phase collision queries.
- Gravity.
- Ground detection.
- Movement resolution.
- Raycasting.
- Block selection.
- Block placement.
- Block destruction.
- Player jumping.
- Sprinting.
- Crouching.
- Configurable movement parameters.

Use a voxel-specific collision system for standard block interactions.

Integrate Jolt Physics for dynamic rigid bodies and more complex physical entities when justified.

Implement fixed-timestep physics to maintain consistent simulation behavior.

Prevent common collision issues such as tunneling, clipping, and invalid spawn positions.

## 19. Playable sandbox application

Create a demonstration application using the public engine interfaces.

The sandbox should include:

- Main menu.
- World creation.
- Seed configuration.
- World loading.
- First-person camera.
- Player movement.
- Block placement and destruction.
- Creative inventory.
- Hotbar.
- Block selection indicator.
- Day-night cycle.
- Procedural terrain.
- Pause menu.
- Graphics settings.
- Debug overlay.
- World saving.

Desktop controls:

- WASD movement.
- Mouse camera control.
- Space to jump.
- Shift to crouch.
- Configurable sprint key.
- Mouse buttons for block interaction.
- Number keys for hotbar selection.

Android controls:

- Virtual movement joystick.
- Touch camera movement.
- Jump button.
- Block interaction buttons.
- Configurable sensitivity.
- Responsive interface scaling.

The sandbox must demonstrate the engine without embedding engine internals directly into application-specific code.

## 20. World persistence

Implement a custom region-based world storage format.

Requirements:

- Binary format versioning.
- Chunk palettes.
- Zstandard compression.
- Chunk metadata.
- Entity persistence.
- World seed persistence.
- Atomic save operations.
- Data integrity checks.
- Corruption detection.
- Recovery behavior.
- Asynchronous disk operations.

Document the binary format completely.

Never deserialize untrusted data without validating lengths, offsets, identifiers, and resource limits.

Provide migration mechanisms for future format versions.

Include tests for corrupted and truncated world files.

## 21. Native plugin SDK

Develop a public VoxelMC plugin SDK.

Support:

- Native C++ plugins.
- Stable C-compatible ABI boundaries.
- Versioned plugin interfaces.
- Plugin metadata.
- Lifecycle callbacks.
- Event registration.
- Block registration.
- Custom world generators.
- Custom entity systems.
- Resource registration.

Example lifecycle:

```text
Plugin discovery
→ Metadata validation
→ Compatibility verification
→ Initialization
→ Registration
→ Runtime execution
→ Shutdown
→ Resource cleanup
```

Use standard dynamic library loading mechanisms for authorized engine plugins.

Do not depend on injecting code into unrelated third-party applications.

Native plugins must be documented as trusted executable code.

Implement plugin hot reloading only when resource ownership and lifecycle safety can be guaranteed.

Provide an example plugin demonstrating the complete public SDK.

## 22. Lua scripting

Integrate Lua 5.4 as an optional scripting subsystem.

Expose controlled APIs for:

- World queries.
- Block registration.
- Block modification.
- Entity creation.
- Event subscriptions.
- Custom gameplay behavior.
- World generation extensions.

Restrict unsafe host capabilities by default.

Introduce execution limits, memory limits, and clear error reporting.

Provide example scripts and scripting documentation.

Keep scripting optional so native applications can build without Lua support.

## 23. Multiplayer architecture

Design multiplayer around an authoritative server model.

Implement:

- Dedicated server executable.
- Client connection management.
- Protocol versioning.
- Packet serialization.
- Chunk synchronization.
- Entity replication.
- Player input synchronization.
- Server-side movement validation.
- Interest management.
- Connection timeout handling.
- Rate limiting.
- Network diagnostics.

The server must remain authoritative over world modifications and gameplay state.

Never trust arbitrary client-provided world state.

Use reliable transport for persistent state and appropriate unreliable transport for frequently updated transient data.

Start with localhost multiplayer, then introduce remote connectivity after validation.

Do not expose unfinished development servers publicly by default.

## 24. World editor and developer tools

Create an editor using Dear ImGui.

Editor features:

- World viewport.
- Chunk inspection.
- Block palette.
- Entity inspector.
- Component editor.
- Terrain generation controls.
- Lighting visualization.
- Chunk boundary visualization.
- Wireframe mode.
- Render distance controls.
- Performance statistics.
- Log console.
- World save and load tools.
- Graphics configuration.
- Plugin inspection.

Separate editor-specific functionality from the runtime engine.

Provide a build option that excludes the editor entirely.

## 25. Performance profiler

Implement an integrated profiling subsystem.

Track:

- FPS.
- CPU frame time.
- GPU frame time.
- Frame-time percentiles.
- Draw calls.
- Triangle count.
- Visible chunks.
- Loaded chunks.
- Pending generation jobs.
- Pending meshing jobs.
- Chunk generation time.
- Meshing time.
- GPU upload time.
- Memory consumption.
- Allocation count.
- Worker thread utilization.
- Network throughput.

Provide a real-time debug overlay.

Allow profiling results to be exported as JSON or CSV.

Performance measurements must be genuine and reproducible.

Never invent benchmark results.

## 26. Performance objectives

Treat these as engineering targets, not verified performance claims:

| Metric | Target |
|---|---|
| Desktop frame rate | 60 FPS or higher on documented reference hardware |
| Android frame rate | Stable 30–60 FPS depending on hardware |
| Desktop render distance | Configurable, initially 8–24 chunks |
| Android render distance | Configurable, initially 4–12 chunks |
| Chunk generation | Asynchronous |
| Chunk meshing | Asynchronous |
| Main-thread blocking | Minimized |
| Memory consumption | Configurable and measured |
| Frame-time consistency | Prioritized over peak FPS |

Record the hardware, operating system, build configuration, resolution, world seed, render distance, and test conditions for every published benchmark.

Optimize based on profiling rather than assumptions.

## 27. Coding standards

Use modern, maintainable C++23.

Required practices:

- RAII.
- Const correctness.
- Explicit ownership.
- Strongly typed identifiers.
- Appropriate use of `std::span`.
- Appropriate use of `std::expected`.
- Smart pointers where ownership requires them.
- Move semantics.
- Clear error handling.
- Compile-time validation.
- Minimal unnecessary copying.
- Cache-friendly data structures.
- Documented public interfaces.

Avoid:

- Undefined behavior.
- Uninitialized memory.
- Raw owning pointers.
- Uncontrolled global variables.
- Unnecessary inheritance.
- Excessive abstraction.
- Excessive template metaprogramming.
- Hardcoded platform assumptions.
- Giant source files.
- Silent error suppression.
- Placeholder implementations disguised as completed features.

Apply clang-format and clang-tidy.

Enable strong compiler warnings.

Use sanitizers in supported development configurations.

## 28. Build system

Create professional CMake targets.

Suggested targets:

```text
voxelmc_core
voxelmc_platform
voxelmc_world
voxelmc_render
voxelmc_physics
voxelmc_network
voxelmc_scripting
voxelmc_sdk
voxelmc_sandbox
voxelmc_editor
voxelmc_server
voxelmc_tests
voxelmc_benchmarks
```

Define CMake presets for:

- Windows Debug.
- Windows Release.
- Linux Debug.
- Linux Release.
- Linux AddressSanitizer.
- Linux UndefinedBehaviorSanitizer.
- Android ARM64 Debug.
- Android ARM64 Release.

Provide optional feature flags:

```text
VOXELMC_BUILD_TESTS
VOXELMC_BUILD_BENCHMARKS
VOXELMC_BUILD_EDITOR
VOXELMC_BUILD_SANDBOX
VOXELMC_BUILD_SERVER
VOXELMC_ENABLE_LUA
VOXELMC_ENABLE_NETWORKING
VOXELMC_ENABLE_VALIDATION
VOXELMC_ENABLE_PROFILING
```

Ensure headless tests and server builds do not unnecessarily require a graphical environment.

## 29. Automated testing

Create comprehensive tests.

Unit tests must cover:

- Coordinate conversion.
- Negative coordinates.
- Chunk indexing.
- Block registry.
- Palette storage.
- Bit packing.
- Noise determinism.
- Chunk state transitions.
- Mesh generation.
- Lighting propagation.
- Serialization.
- Compression.
- Event dispatching.
- Job scheduling.
- Raycasting.
- Collision detection.

Integration tests must cover:

- World generation.
- Chunk streaming.
- World saving and loading.
- Plugin loading.
- Lua execution.
- Multiplayer synchronization.
- Engine initialization and shutdown.

Fuzz tests should target:

- World file parsing.
- Packet decoding.
- Configuration parsing.
- Plugin metadata.
- Binary serialization.

Regression tests must accompany significant bug fixes.

Never mark tests as passing unless they were actually executed successfully.

## 30. GitHub Actions

Configure automated workflows for:

- Windows compilation.
- Linux compilation.
- Android cross-compilation.
- Unit tests.
- Integration tests.
- Formatting checks.
- Static analysis.
- Sanitizer builds.
- Dependency checks.
- Release artifact generation.

Use dependency caching appropriately.

Avoid exposing credentials in logs.

Keep workflows maintainable and document their purpose.

Distinguish compilation-only verification from actual runtime testing.

## 31. Documentation

Create a professional README containing:

- Project identity.
- Project description.
- Architecture overview.
- Feature list.
- Genuine build status badges.
- Screenshots when available.
- Supported platforms.
- Build instructions.
- Quick-start guide.
- Usage examples.
- Benchmark results when measured.
- Roadmap.
- Contribution instructions.
- License information.

Maintain detailed documentation covering:

- Engine architecture.
- Rendering architecture.
- Chunk lifecycle.
- World storage format.
- Coordinate system.
- Job scheduling.
- Plugin SDK.
- Lua API.
- Networking protocol.
- Android build process.
- Performance optimization.
- Testing methodology.

Use Mermaid diagrams where appropriate.

Create Architecture Decision Records documenting significant decisions and trade-offs.

Do not present unfinished features as implemented.

## 32. Development phases

Execute development incrementally.

### Phase 0 — Repository foundation

- Verify GitHub authentication.
- Inspect or create `halal101/VoxelMC`.
- Initialize project structure.
- Configure CMake.
- Add licensing and documentation.
- Configure initial CI.
- Establish coding standards.
- Create the development roadmap.

Acceptance: A minimal C++ executable and test suite compile successfully.

### Phase 1 — Core engine

- Engine lifecycle.
- Logging.
- Configuration.
- Event system.
- Platform abstraction.
- Main loop.
- Job system foundation.

Acceptance: Engine initialization, execution, and shutdown work without resource leaks in tested configurations.

### Phase 2 — Voxel world

- Coordinate system.
- Block registry.
- Chunk storage.
- Palette compression.
- World management.
- Procedural generation.

Acceptance: Deterministic chunks can be generated, queried, modified, serialized, and tested without a graphics backend.

### Phase 3 — Rendering foundation

- SDL3 window.
- Vulkan initialization.
- Swapchain.
- Shader pipeline.
- GPU buffers.
- Texture management.

Acceptance: Render a textured cube with a functional camera and clean validation output on tested hardware.

### Phase 4 — Chunk rendering

- Reference meshing.
- Face culling.
- Greedy meshing.
- Chunk mesh uploads.
- Frustum culling.
- Chunk streaming.

Acceptance: Render a procedurally generated voxel landscape with asynchronous chunk processing.

### Phase 5 — Playable sandbox

- Player controller.
- Physics.
- Raycasting.
- Block interaction.
- Inventory.
- Hotbar.
- World persistence.

Acceptance: Users can create, explore, modify, save, and reload a voxel world.

### Phase 6 — Advanced world systems

- Biomes.
- Caves.
- Structures.
- Voxel lighting.
- Day-night cycle.
- Water.
- Ambient occlusion.

Acceptance: World generation and lighting operate correctly across chunk boundaries.

### Phase 7 — Optimization

- Profiling.
- Memory pools.
- Mesh optimization.
- Improved scheduling.
- GPU submission optimization.
- LOD experimentation.

Acceptance: Publish measured performance comparisons against previous implementations.

### Phase 8 — Extensibility

- Native plugin SDK.
- Plugin lifecycle.
- Lua scripting.
- Custom block registration.
- Custom generators.

Acceptance: Independent example plugins and scripts extend the engine through documented interfaces.

### Phase 9 — Multiplayer

- Dedicated server.
- Client networking.
- Chunk replication.
- Entity synchronization.
- Authoritative world state.

Acceptance: Two local clients can connect to a server, explore the same world, and observe synchronized block modifications.

### Phase 10 — Android

- Android NDK integration.
- Native rendering lifecycle.
- Touch controls.
- Mobile graphics presets.
- Memory and thermal management.

Acceptance: Produce an installable Android build and verify functionality on available compatible hardware or explicitly report runtime verification limitations.

### Phase 11 — Editor and developer experience

- ImGui editor.
- World inspector.
- Entity inspector.
- Profiler.
- Configuration tools.

Acceptance: Developers can inspect and modify supported engine state through the editor.

### Phase 12 — Release preparation

- Resolve known critical defects.
- Complete documentation.
- Validate supported builds.
- Publish measured benchmarks.
- Prepare release artifacts.
- Update changelog.
- Create release tag.

Acceptance: Produce a reproducible, documented, functional release with clearly stated limitations.

## 33. Autonomous execution protocol

Do not stop after generating a project plan.

After initial inspection:

1. Establish the current repository state.
2. Create a concrete implementation plan.
3. Begin the first unfinished development phase.
4. Implement functional code.
5. Compile the relevant targets.
6. Execute available tests.
7. Inspect errors and warnings.
8. Fix identified defects.
9. Review changes.
10. Update documentation.
11. Create meaningful commits.
12. Push validated changes when authorized and technically possible.
13. Continue to the next appropriate task.

Repeat this workflow throughout development.

Do not request approval for ordinary engineering decisions already covered by this specification.

Request clarification only for consequential decisions that cannot reasonably be inferred, unavailable credentials, destructive operations, or conflicting requirements.

If the execution environment has time or context limitations, finish the current coherent task, commit validated changes, and update the project status before stopping.

## 34. Persistent development state

Maintain:

```text
docs/DEVELOPMENT_STATUS.md
docs/IMPLEMENTATION_PLAN.md
docs/KNOWN_ISSUES.md
docs/PERFORMANCE.md
```

Record:

- Current development phase.
- Completed functionality.
- In-progress functionality.
- Remaining tasks.
- Architectural decisions.
- Test results.
- Build results.
- Known defects.
- Performance measurements.
- Latest verified commit.
- Recommended next action.

These files must allow another Codex session to resume development without reconstructing the project from scratch.

Update them as development progresses.

## 35. Quality and honesty requirements

Never:

- Claim that untested code works.
- Fabricate compilation results.
- Fabricate benchmark results.
- Invent GitHub operations.
- Create fake screenshots.
- Mark placeholder systems as completed.
- Hide build failures.
- Suppress meaningful compiler warnings.
- Claim Android compatibility based solely on desktop compilation.
- Claim Vulkan runtime compatibility without runtime verification.
- Introduce proprietary Minecraft code or assets.
- Publish secrets or credentials.

When a requirement cannot be completed, document:

- The specific blocker.
- What was attempted.
- What remains functional.
- What remains incomplete.
- The recommended resolution.

## 36. Definition of done

VoxelMC is considered ready for its first stable release when:

- The engine has a documented modular architecture.
- Supported desktop builds compile reproducibly.
- The sandbox application is playable.
- Procedural worlds generate deterministically.
- Chunk streaming operates asynchronously.
- Greedy meshing works correctly.
- World modifications persist.
- Core systems have automated tests.
- The public plugin interface is documented and demonstrated.
- Performance measurements are reproducible.
- CI workflows execute successfully for verified configurations.
- GitHub history contains meaningful development commits.
- Known limitations are documented.
- The repository can be cloned, built, and understood by another C++ developer.

Android, multiplayer, advanced LOD, and other ambitious features may receive separate release milestones if completing them would compromise the stability of the initial release.

Prioritize a smaller, genuinely functional release over a larger, unfinished engine.

## 37. Final directive

Begin by inspecting the connected GitHub plugin, authenticated account, available development environment, and repository `halal101/VoxelMC`.

Establish the repository foundation and immediately begin implementing Phase 0.

Do not merely explain how VoxelMC could be built.

Build it.

Treat every subsystem as professional software engineering work. Make architectural decisions based on correctness, maintainability, measured performance, portability, and long-term extensibility.

The final objective is a technically credible, independently developed C++ voxel engine that demonstrates substantial expertise in native development, graphics programming, engine architecture, and low-level systems engineering.

Project name: VoxelMC

GitHub owner: halal101

Repository: halal101/VoxelMC

License: MIT

Primary language: C++23

Begin implementation.
