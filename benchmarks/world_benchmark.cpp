#include <voxelmc/meshing/mesher.hpp>
#include <voxelmc/serialization/chunk_archive.hpp>
#include <voxelmc/world/generator.hpp>

#include <benchmark/benchmark.h>

namespace {
struct Dataset {
    voxelmc::BlockRegistry registry;
    voxelmc::BlockId stone;
    Dataset() {
        stone = *registry.add({"benchmark:stone", "Stone"});
        registry.freeze();
    }
};
void solid_mesh(benchmark::State &state, voxelmc::MeshingStrategy strategy) {
    const Dataset data;
    const voxelmc::Section section(data.stone);
    std::size_t quads = 0, bytes = 0;
    for (auto iteration : state) {
        (void)iteration;
        auto mesh = voxelmc::mesh_section(section, data.registry, strategy);
        quads = mesh.quad_count();
        bytes = mesh.storage_bytes();
        benchmark::DoNotOptimize(mesh);
    }
    state.counters["quads"] = static_cast<double>(quads);
    state.counters["mesh_capacity_bytes"] = static_cast<double>(bytes);
}
void BM_Reference(benchmark::State &state) {
    solid_mesh(state, voxelmc::MeshingStrategy::reference);
}
void BM_Culled(benchmark::State &state) {
    solid_mesh(state, voxelmc::MeshingStrategy::culled);
}
void BM_Greedy(benchmark::State &state) {
    solid_mesh(state, voxelmc::MeshingStrategy::greedy);
}
void BM_Generation(benchmark::State &state) {
    const voxelmc::TerrainGenerator generator(42, {{1}, {2}, {3}, {4}, {5}});
    for (auto iteration : state) {
        (void)iteration;
        auto section = generator.generate({-1, 1, -1});
        benchmark::DoNotOptimize(section);
    }
}
void BM_ArchiveRoundTrip(benchmark::State &state) {
    const Dataset data;
    const voxelmc::ChunkArchive archive{42, {-1, 1, -1}, voxelmc::Section(data.stone)};
    for (auto iteration : state) {
        (void)iteration;
        const auto encoded = voxelmc::encode_chunk(archive, data.registry);
        if (!encoded) {
            state.SkipWithError(encoded.error());
            break;
        }
        auto decoded = voxelmc::decode_chunk(*encoded, data.registry);
        if (!decoded) {
            state.SkipWithError(decoded.error());
            break;
        }
        benchmark::DoNotOptimize(decoded);
    }
}
BENCHMARK(BM_Reference);
BENCHMARK(BM_Culled);
BENCHMARK(BM_Greedy);
BENCHMARK(BM_Generation);
BENCHMARK(BM_ArchiveRoundTrip);
} // namespace
BENCHMARK_MAIN();
