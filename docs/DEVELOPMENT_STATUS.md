# Development status

Branch: `feat/headless-foundation`, based on remote main `5908b11`.
Latest verified source: `0e5228c32c89fbcc5bfbd01c44db6413db4f0586`.
Headless benchmark baseline: `11fb85e658b315a2b1166593623c0bad66e5df9d`.
Earlier coherent commits: `952f944` (core), `4ab4890` (world/mesh/archive).
Current work package: headless phases 0–2 plus CPU meshing/persistence prototypes.
The complete master request is preserved in MASTER_SPECIFICATION.md.

## Implemented

- CMake/Ninja C++23 targets, exact dependency pins, desktop/sanitizer presets,
  coding conventions, MIT license, contribution/security docs and desktop CI.
- Engine lifecycle, typed bounded TOML input, logging, fixed ticks/interpolation,
  events, bounded worker pool, priorities/dependencies/cancellation and shutdown.
- Full signed 64-bit coordinates, relative arithmetic, namespaced/frozen registry,
  uniform/palette/bit-packed sections, bounded palette history and batch edits.
- Guarded chunk lifecycle and revision-based generation/mesh/upload acceptance.
- Configurable world limits and explicit deduplicated async section generation;
  immutable custom generator API and unload/reload-safe completion publication.
- Seeded gradient/fractal height terrain, climate and five biome classifications,
  strata, surface blocks and sea level. No caves/trees/structures yet.
- CPU reference, culled and greedy quad meshing with neighbor sampling and layers.
- Versioned bounded Zstandard section archive with named palette, CRC32 and
  atomic replacement, plus an end-to-end headless world application.
- GoogleTest and optional Google Benchmark targets; format/static-check scripts.

## Observed validation

Linux x86-64, GCC 14.2, CMake 3.31.6, Ninja 1.11.1.4. Debug has passed all
29 CTest checks including the world demo. Release, ASan and halt-on-error UBSan
also passed all 29 checks after the final source cleanups. All four
verified incremental builds produced no compiler warnings. Twelve public headers
compiled standalone with warnings as errors. Formatting and diff checks passed.
All 13 runtime/benchmark translation units passed clang-tidy 19.1.0 with
project warnings treated as errors (12 passed in the full run; World was fixed
and rechecked independently). CPU benchmarks completed (five repetitions each); raw JSON and measured
median results are retained in PERFORMANCE.md and docs/performance.
Windows Server 2022/MSVC CI subsequently passed all 30 checks, as did all four
Linux configurations. Android/Vulkan runtime verification has not been performed.

## Remote operations

Authenticated account: halal101, matching requested owner. Repository is public,
with default main; metadata reports admin and push permissions. Initial history
contained only README and MIT license; it is preserved. Git author uses the
halal101 noreply identity already recorded in the initial remote commit.

Initial issue/milestone creation and HTTPS push returned HTTP 403. Push access
was subsequently repaired and all four foundation commits were published to
`feat/headless-foundation`. Issue and milestone creation have not been retried.

First CI run: https://github.com/halal101/VoxelMC/actions/runs/46440994820 .
Six jobs passed (four Linux builds/tests, formatting and static analysis).
Windows failed compiling a const call to non-const `stop_source::request_stop`.
The portability correction copies the source before requesting stop, preserving
shared cancellation and the const handle API. All 30 current Linux Debug checks
pass, including a new const-handle/running-job regression.
Verified correction: https://github.com/halal101/VoxelMC/actions/runs/46442539595 .
All seven jobs succeeded: Windows Debug, four Linux builds, formatting and
static analysis. Windows also ran the finite lifecycle smoke test. A remaining
MSVC checksum-promotion warning in a test helper was addressed by explicitly
storing the 32-bit digest before appending it; its five archive tests pass locally.

## Phase acceptance and next actions

- Phase 0: build/test foundation published; all seven CI jobs passed after the
  Windows portability correction, including Windows/Linux test execution.
- Phase 1: functional core foundation delivered. Platform/window abstraction,
  general resource manager and comprehensive runtime diagnostics remain pending.
- Phase 2: generated sections can be queried, edited, serialized and tested
  headlessly. Column organization, auto streaming and full world persistence
  remain pending; do not label the complete master phase finished.
- CPU meshing prototypes precede graphics; they do not satisfy phase 4 rendering.
- Next coherent task: SDL3 + Vulkan + VMA, shaders, textured cube/camera and actual
  validation output, following phase 3. Then integrate section mesh uploads and
  camera-driven streaming. Keep graphics dependencies out of core/world.

Use IMPLEMENTATION_PLAN.md, KNOWN_ISSUES.md, TESTING.md and the architecture
subdocuments to resume. Do not repeat repository initialization or replace history.
