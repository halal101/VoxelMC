# Changelog

## Unreleased

- Establish C++23 CMake targets, pinned dependencies, desktop presets, and CI.
- Add headless lifecycle, configuration, events, fixed simulation, and priority jobs.
- Preserve the repository's initial MIT license and history.
- Add signed 64-bit coordinates, namespaced registry, bit-packed sections,
  bounded palette history and revision-checked chunk lifecycle.
- Add immutable seeded terrain and bounded asynchronous generation requests.
- Add neighbor-aware reference, culled and greedy CPU quad meshing.
- Add bounded Zstandard section archives, checksums and atomic file replacement.
- Add a generate/edit/mesh/save/reload headless application and CPU benchmarks.
- Close configuration read-size race by parsing one bounded open-file snapshot.
- Fix MSVC compilation of const job cancellation while preserving shared stop state.
- Make CRC32 digest width explicit in archive tests to avoid MSVC promotion warnings.
