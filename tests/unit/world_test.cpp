#include <voxelmc/world/block_registry.hpp>
#include <voxelmc/world/chunk.hpp>
#include <voxelmc/world/generator.hpp>

#include <gtest/gtest.h>

#include <array>
#include <limits>
#include <random>

using namespace voxelmc;
TEST(Coordinates, NegativeBoundariesAndFullSignedRange) {
    constexpr auto minimum = std::numeric_limits<std::int64_t>::min();
    constexpr auto maximum = std::numeric_limits<std::int64_t>::max();
    for (const auto value : std::array<std::int64_t, 13>{minimum, minimum + 1, -33, -17, -16, -1, 0,
                                                         1, 15, 16, 17, maximum - 1, maximum}) {
        const BlockPos position{value, value, value};
        const auto parts = split(position);
        auto joined = join(parts.chunk, parts.local);
        ASSERT_TRUE(joined);
        EXPECT_EQ(*joined, position);
        EXPECT_LT(parts.local.x, 16);
    }
    EXPECT_EQ(split({-1, -16, -17}).chunk, (ChunkPos{-1, -1, -2}));
    EXPECT_EQ(split({-1, -16, -17}).local, (LocalPos{15, 0, 15}));
    EXPECT_FALSE(join({maximum, 0, 0}, {}));
    EXPECT_FALSE(join({}, {16, 0, 0}));
    EXPECT_EQ(render_relative({maximum, minimum, 1}, {maximum - 1, minimum + 1, 0}),
              (std::array<double, 3>{1, -1, 1}));
    EXPECT_GT(relative_axis(maximum, minimum), 1e19);
}
TEST(Coordinates, IndexingIsBijectiveAndChecked) {
    for (std::size_t index = 0; index < section_volume; ++index)
        EXPECT_EQ(block_index(local_from_index(index)), index);
    EXPECT_THROW(block_index({0, 16, 0}), std::out_of_range);
    EXPECT_THROW(local_from_index(section_volume), std::out_of_range);
}
TEST(Registry, NamesPropertiesAndFreeze) {
    BlockRegistry registry;
    EXPECT_EQ(registry.get(air).name, "voxelmc:air");
    const auto stone = registry.add({"voxelmc:stone", "Stone"});
    ASSERT_TRUE(stone);
    EXPECT_EQ(registry.find("voxelmc:stone"), stone);
    EXPECT_FALSE(registry.add({"voxelmc:stone", "Duplicate"}));
    EXPECT_FALSE(registry.add({"bad name", "Invalid"}));
    EXPECT_FALSE(registry.add({"bad::name", "Invalid"}));
    EXPECT_FALSE(registry.find("voxelmc:missing"));
    EXPECT_THROW((void)registry.get({65535}), std::out_of_range);
    registry.freeze();
    EXPECT_FALSE(registry.add({"voxelmc:dirt", "Dirt"}));
}
TEST(Section, UniformAndCrossWordPacking) {
    Section section;
    EXPECT_EQ(section.bits_per_block(), 0);
    EXPECT_EQ(section.storage_bytes(), sizeof(BlockId));
    std::array<BlockId, section_volume> expected{};
    std::mt19937 random(42);
    // Cross every bit width through 12, including indices spanning word boundaries.
    for (unsigned limit = 2; limit <= 4096; limit *= 2) {
        for (std::size_t index = 0; index < section_volume; ++index) {
            const auto block = BlockId{static_cast<std::uint16_t>(random() % limit)};
            section.set(index, block);
            expected[index] = block;
        }
        for (std::size_t index = 0; index < section_volume; ++index)
            ASSERT_EQ(section.get(index), expected[index]) << index << " limit=" << limit;
    }
    section.compact();
    for (std::size_t index = 0; index < section_volume; ++index)
        EXPECT_EQ(section.get(index), expected[index]);
    section.fill({9});
    EXPECT_EQ(section.bits_per_block(), 0);
    EXPECT_EQ(section.get(4095), (BlockId{9}));
    EXPECT_FALSE(section.set(0, {9}));
    EXPECT_THROW(section.set(4096, {}), std::out_of_range);
}
TEST(Section, PaletteHistoryAndCompaction) {
    Section section;
    // Repeated edits may reference all 16-bit runtime IDs, even though only 4096 cells exist.
    for (unsigned block = 1; block < 65536; ++block)
        section.set(1, {static_cast<std::uint16_t>(block)});
    EXPECT_LE(section.bits_per_block(), 12);
    EXPECT_LE(section.palette().size(), section_volume);
    EXPECT_EQ(section.get(1), (BlockId{65535}));
    section.compact();
    EXPECT_EQ(section.bits_per_block(), 1);
    EXPECT_EQ(section.palette().size(), 2);
    EXPECT_EQ(section.get(1), (BlockId{65535}));
    section.set(1, air);
    section.compact();
    EXPECT_EQ(section.bits_per_block(), 0);
}
TEST(Chunk, LifecycleRejectsStaleGenerationMeshAndInvalidTransitions) {
    Chunk chunk({-1, 0, 1});
    EXPECT_FALSE(chunk.transition(ChunkState::ready));
    EXPECT_TRUE(chunk.transition(ChunkState::requested));
    const auto generation = chunk.revision();
    EXPECT_TRUE(chunk.transition(ChunkState::generating));
    EXPECT_FALSE(chunk.transition(ChunkState::generated));
    EXPECT_FALSE(chunk.accept_generated(generation - 1, Section{}));
    EXPECT_TRUE(chunk.accept_generated(generation, Section{}));
    EXPECT_TRUE(chunk.transition(ChunkState::meshing));
    const auto old_mesh = chunk.revision();
    const std::array changes{std::pair{LocalPos{0, 0, 0}, BlockId{1}},
                             std::pair{LocalPos{1, 0, 0}, BlockId{2}}};
    EXPECT_TRUE(chunk.edit(changes));
    EXPECT_EQ(chunk.revision(), old_mesh + 1);
    EXPECT_FALSE(chunk.accept_mesh(old_mesh));
    EXPECT_TRUE(chunk.transition(ChunkState::meshing));
    EXPECT_TRUE(chunk.accept_mesh(chunk.revision()));
    EXPECT_FALSE(chunk.transition(ChunkState::ready));
    EXPECT_FALSE(chunk.accept_upload(old_mesh));
    EXPECT_TRUE(chunk.accept_upload(chunk.revision()));
    EXPECT_TRUE(chunk.transition(ChunkState::unloading));
    EXPECT_TRUE(chunk.transition(ChunkState::unloaded));
    EXPECT_TRUE(chunk.transition(ChunkState::requested));
    EXPECT_FALSE(chunk.accept_generated(generation, Section{}));
}
TEST(Noise, DeterministicSeedsAndExtremeCoordinates) {
    GradientNoise first(42), same(42), other(43);
    const auto x = std::numeric_limits<std::int64_t>::max();
    const auto z = std::numeric_limits<std::int64_t>::min();
    EXPECT_DOUBLE_EQ(first.sample(x, z, 256), same.sample(x, z, 256));
    EXPECT_NE(first.sample(37, -89, 64), other.sample(37, -89, 64));
    EXPECT_NEAR(first.sample(0, 0, 64), 0, 1e-12);
    EXPECT_THROW((void)first.sample(1, 1, 0), std::invalid_argument);
    EXPECT_THROW((void)first.sample(1, 1, 1), std::invalid_argument);
}

TEST(Chunk, InvalidEditBatchPreservesDataAndRevision) {
    Chunk chunk({});
    ASSERT_TRUE(chunk.transition(ChunkState::requested));
    ASSERT_TRUE(chunk.transition(ChunkState::generating));
    ASSERT_TRUE(chunk.accept_generated(chunk.revision(), Section{}));
    const auto revision = chunk.revision();
    const std::array changes{std::pair{LocalPos{0, 0, 0}, BlockId{1}},
                             std::pair{LocalPos{16, 0, 0}, BlockId{2}}};
    EXPECT_THROW(chunk.edit(changes), std::out_of_range);
    EXPECT_EQ(chunk.revision(), revision);
    EXPECT_EQ(chunk.blocks().get(0), air);
}
