# Known issues and limitations

## GitHub access

The connector and CLI authenticate as halal101. Repository metadata reports
admin/push access, but issue creation, milestone creation and HTTPS branch push
all return HTTP 403, "Resource not accessible by integration" / "Permission to
halal101/VoxelMC.git denied to halal101". Cloud push-access recovery also failed
to verify the connection and provided no installation URL. No remote writes,
PR, release, tag, issue or milestone are claimed. The initial remote main branch
is preserved; commits are on local feat/headless-foundation. Reconnect the
GitHub connection or have an admin verify the integration's repository/write
permissions, then recheck access before retrying the original push.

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
- Windows CI is configured but no remote workflow has run from these local changes.
  Cross-platform noise bit identity and power-loss recovery have not been verified.

## Resolved during implementation

A stress test timed out after repeated edits accumulated unused palette entries
and made palette search increasingly expensive. Section mutation now compacts
stale entries at the section-volume threshold. The same 65535-edit regression
completed successfully within the configured timeout. Revision checks were also
extended to upload completion, and batch edits now publish only after preparing
a complete section copy.
