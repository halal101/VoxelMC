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

## Recorded headless microbenchmarks

Source: `11fb85e658b315a2b1166593623c0bad66e5df9d`.
Raw output: [headless-gcc14.json](performance/headless-gcc14.json).

Hardware/conditions: three exposed virtual Intel Xeon Platinum 8573C CPUs,
reported 2300 MHz, Linux x86-64 kernel 6.18.57, GCC/libstdc++ 14.2,
CMake Release (`-O3 -DNDEBUG -std=c++23`), Google Benchmark 1.9.1. No concurrent
task builds or static analysis ran during measurement. Host scheduling and
virtualization still affect the result. Initial reported load averages were
0.60 / 1.33 / 1.19; scaling was reported disabled by the benchmark library.

Each dataset used five repetitions and a 0.05-second minimum measurement period
per repetition. Values below are median CPU time; raw JSON contains all samples,
means, variation and wall time. Memory is reserved quad-vector capacity only,
not total engine memory.

| Dataset | Median CPU time (µs) | Quads | Quad capacity bytes |
| --- | ---: | ---: | ---: |
| Solid/reference | 584.78 | 24576 | 327680 |
| Solid/culled | 213.62 | 1536 | 20480 |
| Solid/greedy | 199.30 | 6 | 80 |
| Terrain generation | 151.21 | — | — |
| Archive encode + decode | 59.07 | — | — |

This isolated uniform-section workload favors merging and does not represent
varied visible terrain. Greedy reduces geometry here; its benefit on real scenes
must be measured once rendering/streaming exists. The generated-terrain demo
(seed 42, edited central section) separately produced 1172 culled quads versus
123 greedy quads covering the same 1172 unit faces; that is a geometry check,
not an FPS measurement.

Exact executed command:

```sh
./build/linux-release/voxelmc_benchmarks \
  --benchmark_min_time=0.05s --benchmark_repetitions=5 \
  --benchmark_out=docs/performance/headless-gcc14.json \
  --benchmark_out_format=json \
  --benchmark_context=source_commit=11fb85e658b315a2b1166593623c0bad66e5df9d
```
