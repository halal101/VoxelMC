#include <voxelmc/core/engine.hpp>
#include <voxelmc/meshing/mesher.hpp>
#include <voxelmc/serialization/chunk_archive.hpp>
#include <voxelmc/world/world.hpp>

#include <array>
#include <charconv>
#include <chrono>
#include <exception>
#include <iostream>
#include <string_view>
#include <thread>

int main(int argc, char **argv) {
    try {
        if (argc < 2 || argc > 3) {
            std::cerr << "Usage: voxelmc_world_demo OUTPUT.vxc [UNSIGNED_SEED]\n";
            return 1;
        }
        std::uint64_t seed = 42;
        if (argc == 3) {
            const std::string_view input(argv[2]);
            const auto parsed = std::from_chars(input.data(), input.data() + input.size(), seed);
            if (parsed.ec != std::errc{} || parsed.ptr != input.data() + input.size())
                throw std::invalid_argument("seed must be an unsigned 64-bit integer");
        }
        voxelmc::BlockRegistry registry;
        const auto add = [&](voxelmc::BlockDefinition definition) {
            const auto result = registry.add(std::move(definition));
            if (!result)
                throw std::runtime_error(result.error());
            return *result;
        };
        const voxelmc::TerrainMaterials materials{
            add({"voxelmc:stone", "Stone"}), add({"voxelmc:dirt", "Dirt"}),
            add({"voxelmc:grass", "Grass"}), add({"voxelmc:sand", "Sand"}),
            add({"voxelmc:water", "Water", voxelmc::RenderLayer::transparent, false, 0, 2, 0, 1})};
        registry.freeze();
        voxelmc::Engine engine;
        engine.start();
        {
            auto generator = std::make_shared<voxelmc::TerrainGenerator>(seed, materials);
            voxelmc::World world(engine.jobs(), generator);
            for (std::int64_t z = -1; z <= 1; ++z)
                for (std::int64_t x = -1; x <= 1; ++x)
                    if (!world.request({x, 1, z}))
                        throw std::runtime_error("chunk request failed");
            const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(10);
            while (world.pending() != 0) {
                world.poll();
                if (std::chrono::steady_clock::now() > deadline)
                    throw std::runtime_error("generation timed out");
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }
            auto *chunk = world.find({0, 1, 0});
            if (!chunk)
                throw std::runtime_error("generated chunk missing");
            const std::array changes{std::pair{voxelmc::LocalPos{8, 8, 8}, materials.stone},
                                     std::pair{voxelmc::LocalPos{8, 9, 8}, voxelmc::air}};
            chunk->edit(changes);
            auto reference =
                voxelmc::mesh_section(chunk->blocks(), registry, voxelmc::MeshingStrategy::culled);
            auto greedy = voxelmc::mesh_section(chunk->blocks(), registry);
            if (reference.unit_faces() != greedy.unit_faces())
                throw std::runtime_error("mesh coverage mismatch");
            const auto saved = voxelmc::save_chunk_atomic(
                argv[1], {seed, chunk->position(), chunk->blocks()}, registry);
            if (!saved)
                throw std::runtime_error(saved.error());
            auto loaded = voxelmc::load_chunk(argv[1], registry);
            if (!loaded)
                throw std::runtime_error(loaded.error());
            if (loaded->seed != seed || loaded->position != chunk->position())
                throw std::runtime_error("archive metadata mismatch");
            for (std::size_t index = 0; index < voxelmc::section_volume; ++index)
                if (loaded->blocks.get(index) != chunk->blocks().get(index))
                    throw std::runtime_error("archive block mismatch");
            std::cout << "Generated " << world.loaded() << " sections; seed=" << seed << "\n"
                      << "Culled quads=" << reference.quad_count()
                      << "; greedy quads=" << greedy.quad_count()
                      << "; covered faces=" << greedy.unit_faces() << "\n"
                      << "Edited section atomically saved and verified: " << argv[1] << "\n";
        }
        engine.stop();
        return 0;
    } catch (const std::exception &error) {
        std::cerr << "VoxelMC: " << error.what() << '\n';
        return 1;
    }
}
