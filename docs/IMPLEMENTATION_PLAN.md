# Implementation plan

1. Establish reproducible C++23/Ninja builds, pinned infrastructure libraries,
   GoogleTest, coding conventions, presets, and desktop CI.
2. Deliver headless lifecycle, TOML configuration, event dispatch, fixed steps,
   and a bounded priority worker pool with dependencies and cancellation.
3. Add signed 64-bit coordinates, a stable block registry, bit-packed palette
   sections, chunk lifecycle/revisions, deterministic generation, compressed
   persistence, and neighbor-aware CPU reference and greedy meshing.
4. Validate normal, Release, ASan, and UBSan builds; format and analyze sources.
   Record actual evidence, review and commit coherent increments, then push a PR.
5. Next milestone: SDL3/Vulkan textured cube with camera and validation output,
   followed by async streaming and a playable desktop sandbox.

The master specification governs the longer roadmap. This first work package
must remain independently buildable and honest about unimplemented features.
