# Architecture

Two implemented libraries expose platform-independent C++23 APIs under
`voxelmc`. There are no global engine instances or GPU/window dependencies.

```mermaid
flowchart TD
    WorldDemo --> Core[voxelmc_core]
    WorldDemo --> World[voxelmc_world]
    Diagnostic --> Core
    World --> Core
    Core --> Configuration[TOML configuration]
    Core --> Lifecycle[Lifecycle and fixed ticks]
    Core --> Events[Owner-thread events]
    Core --> Jobs[Bounded priority jobs]
    World --> Coordinates[64-bit coordinate types]
    World --> Sections[Registry and palette sections]
    World --> Generation[Immutable generators]
    World --> Meshing[CPU quad meshing]
    World --> Persistence[Bounded Zstandard archives]
```

Applications own Engine and World. Engine owns workers; explicit stop drains and
joins them before publishing the stopped event. Destructor cleanup intentionally
does not invoke user callbacks. World must be destroyed before its borrowed pool.
Lifecycle, event dispatch, chunk mutation and world request APIs are owner-thread
operations; job submission is thread safe. Workers capture generator/result
snapshots, never mutable World pointers. Future completion synchronizes result
publication; weak chunk identity and revision tokens reject outdated results.

The application supplies elapsed monotonic time. Advance executes bounded fixed
ticks, reports dropped time and invokes rendering with an interpolation fraction.
This is a callback boundary, not an implemented graphics backend or platform loop.

Sections store palette IDs and bit-packed local indices in contiguous words.
Uniform storage has no index words. Unused palette growth is bounded by automatic
compaction; explicit compaction removes obsolete entries after edits. Batch edits
prepare a value snapshot and advance the revision once on commit. Registry names
are persistent identity; numeric IDs remain runtime-local.

One World models one dimension, with configurable vertical and residency limits.
It deduplicates explicit generation requests but does not yet choose requests
from camera position, maintain columns or automatically invalidate neighbor
meshes. Generation currently supports climate, gradient/fractal terrain, strata,
surfaces and water levels. Staged caves, resources, structures and vegetation
remain planned.

CPU meshing and section persistence are independent of runtime rendering.
The current mesher has no light/AO/state attributes; future merge keys must
include them. The archive is a documented versioned section prototype, not a
complete region or world save. GPU upload states are revision guards only.

See [ownership ADR](docs/decisions/0001-headless-first.md) and the focused
[architecture documents](docs/architecture/chunk-lifecycle.md).
