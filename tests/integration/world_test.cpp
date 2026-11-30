#include <voxelmc/world/world.hpp>

#include <gtest/gtest.h>

#include <array>
#include <chrono>
#include <thread>

using namespace voxelmc;
namespace {
TerrainMaterials materials() {
    return {{1}, {2}, {3}, {4}, {5}};
}
void expect_same(const Section &first, const Section &second) {
    for (std::size_t index = 0; index < section_volume; ++index)
        ASSERT_EQ(first.get(index), second.get(index)) << index;
}
} // namespace
TEST(Generation, IndependentOfOrderAndWorkerCount) {
    auto generator = std::make_shared<TerrainGenerator>(1234, materials());
    const std::array positions{ChunkPos{-1, 1, -1}, ChunkPos{0, 1, -1}, ChunkPos{0, 1, 0},
                               ChunkPos{-1, 1, 0}};
    std::array<Section, 4> serial;
    for (std::size_t i = 0; i < positions.size(); ++i)
        serial[i] = generator->generate(positions[i]);
    for (const std::size_t workers : {1U, 4U}) {
        JobSystem jobs(workers);
        World world(jobs, generator);
        for (auto it = positions.rbegin(); it != positions.rend(); ++it) {
            EXPECT_TRUE(world.request(*it));
            EXPECT_FALSE(world.request(*it));
        }
        jobs.shutdown();
        EXPECT_EQ(world.poll(), 4);
        for (std::size_t i = 0; i < positions.size(); ++i) {
            ASSERT_NE(world.find(positions[i]), nullptr);
            expect_same(world.find(positions[i])->blocks(), serial[i]);
        }
    }
}
TEST(Generation, SurfaceSamplesAgreeAcrossSectionBoundaries) {
    TerrainGenerator generator(42, materials());
    for (const std::int64_t x : {-17, -16, -1, 0, 15, 16}) {
        for (const std::int64_t z : {-17, -16, -1, 0, 15, 16}) {
            const auto height = generator.height(x, z);
            const auto position = split({x, height, z});
            const auto section = generator.generate(position.chunk);
            EXPECT_NE(section.get(position.local), air);
            if (height >= 20) {
                const auto above = split({x, height + 1, z});
                EXPECT_EQ(generator.generate(above.chunk).get(above.local), air);
            }
        }
    }
}
TEST(World, BudgetsUnloadingAndReloadedPosition) {
    JobSystem jobs(1);
    std::promise<void> entered, release;
    auto gate = jobs.submit([&](std::stop_token) {
        entered.set_value();
        release.get_future().wait();
    });
    entered.get_future().wait();
    auto generator = std::make_shared<TerrainGenerator>(42, materials());
    World world(jobs, generator, {-1, 1, 2, 4});
    EXPECT_FALSE(world.request({0, 2, 0}));
    EXPECT_TRUE(world.request({0, 1, 0}));
    EXPECT_TRUE(world.unload({0, 1, 0}));
    EXPECT_TRUE(world.request({0, 1, 0}));
    EXPECT_TRUE(world.request({1, 1, 0}));
    EXPECT_FALSE(world.request({2, 1, 0}));
    release.set_value();
    gate.get();
    jobs.shutdown();
    EXPECT_EQ(world.poll(), 2);
    EXPECT_EQ(world.pending(), 0);
    EXPECT_EQ(world.loaded(), 2);
    ASSERT_NE(world.find({0, 1, 0}), nullptr);
    EXPECT_EQ(world.find({0, 1, 0})->state(), ChunkState::generated);
}
TEST(World, DestructionDoesNotLeaveDanglingTaskReferences) {
    JobSystem jobs(2);
    {
        auto generator = std::make_shared<TerrainGenerator>(42, materials());
        World world(jobs, generator);
        EXPECT_TRUE(world.request({0, 1, 0}));
        EXPECT_TRUE(world.request({1, 1, 0}));
    }
    jobs.shutdown();
}
