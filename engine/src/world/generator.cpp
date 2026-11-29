#include <voxelmc/world/generator.hpp>

#include <algorithm>
#include <array>
#include <cmath>
#include <stdexcept>

namespace voxelmc {
namespace {
std::uint64_t mix(std::uint64_t value) noexcept {
    value = (value ^ (value >> 30)) * 0xbf58476d1ce4e5b9ULL;
    value = (value ^ (value >> 27)) * 0x94d049bb133111ebULL;
    return value ^ (value >> 31);
}
struct Lattice {
    std::int64_t base;
    double fraction;
};
Lattice lattice(std::int64_t value, std::uint32_t scale) {
    const auto divisor = static_cast<std::int64_t>(scale);
    auto base = value / divisor;
    auto remainder = value % divisor;
    if (remainder < 0) {
        --base;
        remainder += divisor;
    }
    return {base, static_cast<double>(remainder) / static_cast<double>(scale)};
}
double fade(double value) {
    return value * value * value * (value * (value * 6 - 15) + 10);
}
} // namespace
double GradientNoise::sample(std::int64_t x, std::int64_t z, std::uint32_t scale) const {
    // Scale >=2 ensures lattice.base + 1 cannot overflow even at INT64_MAX.
    if (scale < 2)
        throw std::invalid_argument("noise scale must be >=2");
    const auto u = lattice(x, scale), v = lattice(z, scale);
    const auto gradient = [&](std::int64_t a, std::int64_t b, double dx, double dz) {
        const auto hash = mix(seed_ ^ mix(static_cast<std::uint64_t>(a)) ^
                              mix(static_cast<std::uint64_t>(b) + 0x9e3779b97f4a7c15ULL));
        constexpr std::array<std::array<double, 2>, 8> gradients{
            {{1, 0},
             {-1, 0},
             {0, 1},
             {0, -1},
             {0.7071067811865475, 0.7071067811865475},
             {-0.7071067811865475, 0.7071067811865475},
             {0.7071067811865475, -0.7071067811865475},
             {-0.7071067811865475, -0.7071067811865475}}};
        const auto &direction = gradients[hash & 7];
        return direction[0] * dx + direction[1] * dz;
    };
    const double a = gradient(u.base, v.base, u.fraction, v.fraction);
    const double b = gradient(u.base + 1, v.base, u.fraction - 1, v.fraction);
    const double c = gradient(u.base, v.base + 1, u.fraction, v.fraction - 1);
    const double d = gradient(u.base + 1, v.base + 1, u.fraction - 1, v.fraction - 1);
    return std::lerp(std::lerp(a, b, fade(u.fraction)), std::lerp(c, d, fade(u.fraction)),
                     fade(v.fraction));
}
TerrainGenerator::TerrainGenerator(std::uint64_t seed, TerrainMaterials materials)
    : continental_(seed), detail_(seed ^ 0x243f6a8885a308d3ULL),
      temperature_(seed ^ 0x13198a2e03707344ULL), humidity_(seed ^ 0xa4093822299f31d0ULL),
      materials_(materials) {}
ClimateSample TerrainGenerator::climate(std::int64_t x, std::int64_t z) const {
    const double temperature = std::clamp(0.5 + temperature_.sample(x, z, 512), 0.0, 1.0);
    const double humidity = std::clamp(0.5 + humidity_.sample(x, z, 512), 0.0, 1.0);
    const double continentalness = continental_.sample(x, z, 256);
    Biome biome = Biome::plains;
    if (continentalness < -0.2)
        biome = Biome::ocean;
    else if (continentalness > 0.3)
        biome = Biome::mountains;
    else if (temperature > 0.6 && humidity < 0.4)
        biome = Biome::desert;
    else if (humidity > 0.55)
        biome = Biome::forest;
    return {temperature, humidity, continentalness, biome};
}
std::int64_t TerrainGenerator::height(std::int64_t x, std::int64_t z) const {
    const auto sample = climate(x, z);
    const double fractal = detail_.sample(x, z, 64) * 8 + detail_.sample(x, z, 16) * 2;
    const double mountain = std::max(0.0, sample.continentalness - 0.2) * 90;
    return static_cast<std::int64_t>(
        std::floor(24 + sample.continentalness * 48 + fractal + mountain));
}
Section TerrainGenerator::generate(ChunkPos position, std::stop_token stop) const {
    if (!valid_chunk(position))
        throw std::out_of_range("invalid generation chunk");
    Section result;
    for (std::uint8_t z = 0; z < 16; ++z) {
        if (stop.stop_requested())
            throw std::runtime_error("generation cancelled");
        for (std::uint8_t x = 0; x < 16; ++x) {
            const auto global = *join(position, {x, 0, z});
            const auto elevation = height(global.x, global.z);
            const auto biome = climate(global.x, global.z).biome;
            for (std::uint8_t y = 0; y < 16; ++y) {
                const auto global_y = position.y * 16 + y;
                BlockId block = air;
                if (global_y <= elevation) {
                    if (global_y < elevation - 3)
                        block = materials_.stone;
                    else if (biome == Biome::desert || elevation < 22)
                        block = materials_.sand;
                    else
                        block = global_y == elevation ? materials_.grass : materials_.dirt;
                } else if (global_y <= 20)
                    block = materials_.water;
                result.set({x, y, z}, block);
            }
        }
    }
    result.compact();
    return result;
}
} // namespace voxelmc
