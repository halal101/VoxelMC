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
