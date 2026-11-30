# Known issues and limitations

## GitHub access

The initial integration returned HTTP 403 for pushes, issues and milestones.
Push access was repaired and the headless foundation was successfully published
to `feat/headless-foundation`. The authenticated owner remains halal101. Issue
and milestone creation have not been retried; their earlier failures do not imply
that branch pushes remain blocked.

The first remote CI run passed four Linux configurations, formatting and static
analysis. Windows compilation exposed a nonportable const call to
`std::stop_source::request_stop()`. Cancellation now requests stop through a local
copy sharing the same stop state. A regression covers a const handle copy
cancelling running work. [Run 46442539595](https://github.com/halal101/VoxelMC/actions/runs/46442539595)
passed all seven jobs; Windows built successfully, passed all 30 tests and ran
the lifecycle smoke test. The MSVC checksum-promotion warning in a test helper
is also addressed with an explicit 32-bit digest.

## Engine scope

- No Vulkan/SDL3 backend, GPU validation or playable graphical sandbox yet.
- No physics/player interaction, ECS, lighting, AO, texture assets, LOD, Lua,
  plugin loader, network transport or editor. Android is not built or verified.
- No dedicated platform abstraction yet; lifecycle accepts application callbacks.
- World requests are explicit. Automatic camera streaming, section columns,
  eviction, neighbor invalidation, async meshing and simulation-distance policy
  are pending. Budgeting currently counts sections/jobs, not measured total bytes.
- Terrain has height/climate/biome classification and strata; caves, rivers,
  structures, vegetation and ores are not implemented.
- Registry supports basic material/light/collision properties; block states,
  per-face textures, callbacks, sparse metadata and compact light arrays are pending.
- Persistence is one section per prototype archive. Region indexing, manifest,
  entities, asynchronous disk jobs, migrations, backups and crash durability need work.
- Meshes preserve material IDs and orientation. Light/AO/state merge attributes,
  GPU vertex/index packing, transparent sorting and frustum culling are pending.
- Event and World APIs are owner-thread only. Jobs require cooperative work;
  shutdown from a worker or synchronous same-pool waits inside tasks are unsupported.
  Sustained urgent jobs can starve background work; no fairness guarantee is made.
- Windows is checked by the Windows Server 2022/MSVC CI job; this workspace is Linux.
  Cross-platform noise bit identity and power-loss recovery have not been verified.

## Resolved during implementation

A stress test timed out after repeated edits accumulated unused palette entries
and made palette search increasingly expensive. Section mutation now compacts
stale entries at the section-volume threshold. The same 65535-edit regression
completed successfully within the configured timeout. Revision checks were also
extended to upload completion, and batch edits now publish only after preparing
a complete section copy.
