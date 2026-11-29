# Headless world quick start

Build using the README instructions, then run from the repository root:

```sh
./build/linux-debug/voxelmc_world_demo /tmp/example.vxc 42
./build/linux-debug/voxelmc_world_demo /tmp/example.vxc 18446744073709551615
```

The optional seed is an unsigned 64-bit decimal. The output parent directory
must already exist. This finite demo registers original blocks, freezes the
registry, starts the engine, queues nine sections, polls completion, edits the
central section, compares mesh coverage, saves and verifies a section archive.
A second run replaces the file atomically. A nonzero exit code reports failure.
The demo has no display and does not provide player controls.

Use the public headers for another application. Keep World calls on its owning
thread. Freeze shared registries before starting jobs. Give custom generators
immutable, thread-safe state through the WorldGenerator interface. Work results
must return by value and be accepted with their captured chunk revision token.

TOML lifecycle diagnostic:

```sh
./build/linux-debug/voxelmc_server configs/headless.toml
```

This target currently validates startup/fixed ticks/shutdown only. It does not
listen for clients. A future authoritative server will replace this diagnostic.
