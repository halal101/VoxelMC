# Dependency policy

CMake pins complete Git commit IDs; upstream license files remain in fetched
sources. Dependencies are built from source and are not vendored as binaries.

| Dependency | Version | License | Purpose |
| --- | --- | --- | --- |
| spdlog | 1.15.1 | MIT | Logging (bundled fmt) |
| toml++ | 3.4.0 | MIT | Typed TOML configuration |
| GoogleTest | 1.16.0 | BSD-3-Clause | Optional tests |

The first configure requires network/Git access. CMake FetchContent source
overrides and an existing build source cache support offline rebuilds. Do not
fetch unused graphics/physics libraries simply to match the planned stack.
Compatibility evidence is recorded in DEVELOPMENT_STATUS.md. Other dependencies
from the master spec enter with their owning implemented subsystem.

| Additional dependency | Version | License | Purpose |
| --- | --- | --- | --- |
| Zstandard | 1.5.7 | BSD-3-Clause OR GPL-2.0 | Section archive compression (BSD choice) |
| Google Benchmark | 1.9.1 | Apache-2.0 | Optional CPU microbenchmarks |

The default headless targets do not fetch Benchmark. No binary dependencies are
committed. Reuse populated source trees in separate build directories with
`FETCHCONTENT_SOURCE_DIR_SPDLOG`, `FETCHCONTENT_SOURCE_DIR_TOMLPLUSPLUS`,
`FETCHCONTENT_SOURCE_DIR_GOOGLETEST` and `FETCHCONTENT_SOURCE_DIR_ZSTD` if desired.
