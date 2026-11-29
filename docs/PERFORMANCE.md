# Performance methodology

Performance goals in the master specification are targets, not measured claims.
The implemented benchmark suite measures headless CPU operations only. It does
not measure rendering, FPS, GPU upload, Android, thermal behavior or networking.

```sh
cmake --preset linux-release -DVOXELMC_BUILD_BENCHMARKS=ON
cmake --build --preset linux-release --parallel 2
./build/linux-release/voxelmc_benchmarks \
  --benchmark_min_time=0.05s --benchmark_repetitions=5 \
  --benchmark_out=results.json --benchmark_out_format=json
```

Datasets:

- Reference, culled and greedy meshing: one isolated uniformly solid 16³ section,
  one opaque block definition. Mesh counters report quad count and reserved
  vector capacity bytes. These timings include allocation/deallocation.
- Generation: seed 42, section (-1,1,-1), five runtime material IDs, current
  immutable gradient/fractal height/climate generator.
- Archive round trip: seed 42, section (-1,1,-1), uniform opaque section,
  namespaced registry, compression level 3 and bounded decode/checksum.

Run without concurrent builds. Retain raw JSON (including repetitions and
variance), commit, CPU, OS, compiler, flags, execution command and conditions.
A virtual CPU's dynamic scaling and host contention limit generalization.
Resolution and camera/render/simulation distances are not applicable to these
single-section headless microbenchmarks. Do not infer game frame rate from them.

Palette storage uses zero index words when uniform. Live packed indices are
0–12 bits/block; history is compacted at the section-volume threshold. Actual
resident bytes include vector capacity, registry objects, chunks, job futures,
result snapshots and mesh vectors; no global memory budget or allocator profiler
is implemented yet. Batch edits use a snapshot copy for exception safety.
