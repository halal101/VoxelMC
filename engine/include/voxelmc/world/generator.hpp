#pragma once

#include <voxelmc/world/section.hpp>

#include <cstdint>
#include <stop_token>

namespace voxelmc {
struct TerrainMaterials {
    BlockId stone, dirt, grass, sand, water;
};
enum class Biome : std::uint8_t { plains, desert, forest, ocean, mountains };
struct ClimateSample {
    double temperature, humidity, continentalness;
    Biome biome;
};
// Integer lattice coordinates prevent precision loss from converting global positions to float.
class GradientNoise {
  public:
    explicit GradientNoise(std::uint64_t seed) : seed_(seed) {}
    [[nodiscard]] double sample(std::int64_t x, std::int64_t z, std::uint32_t scale) const;

  private:
    std::uint64_t seed_;
};
class WorldGenerator {
  public:
    virtual ~WorldGenerator() = default;
    [[nodiscard]] virtual Section generate(ChunkPos position, std::stop_token stop = {}) const = 0;
};
class TerrainGenerator final : public WorldGenerator {
  public:
    TerrainGenerator(std::uint64_t seed, TerrainMaterials materials);
    [[nodiscard]] Section generate(ChunkPos position, std::stop_token stop = {}) const override;
    [[nodiscard]] std::int64_t height(std::int64_t x, std::int64_t z) const;
    [[nodiscard]] ClimateSample climate(std::int64_t x, std::int64_t z) const;

  private:
    GradientNoise continental_, detail_, temperature_, humidity_;
    TerrainMaterials materials_;
};
} // namespace voxelmc
