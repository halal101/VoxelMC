#pragma once

#include <array>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <limits>
#include <stdexcept>
#include <string>

namespace voxelmc {
inline constexpr int section_edge = 16;
inline constexpr std::size_t section_volume = 4096;
struct BlockPos {
    std::int64_t x{}, y{}, z{};
    auto operator<=>(const BlockPos &) const = default;
};
struct ChunkPos {
    std::int64_t x{}, y{}, z{};
    auto operator<=>(const ChunkPos &) const = default;
};
struct LocalPos {
    std::uint8_t x{}, y{}, z{};
    auto operator<=>(const LocalPos &) const = default;
};
struct SplitPosition {
    ChunkPos chunk;
    LocalPos local;
};
constexpr std::int64_t floor_section(std::int64_t coordinate) noexcept {
    return coordinate / section_edge - (coordinate % section_edge < 0 ? 1 : 0);
}
constexpr std::uint8_t local_coordinate(std::int64_t coordinate) noexcept {
    const auto remainder = coordinate % section_edge;
    return static_cast<std::uint8_t>(remainder < 0 ? remainder + section_edge : remainder);
}
constexpr SplitPosition split(BlockPos position) noexcept {
    return {
        {floor_section(position.x), floor_section(position.y), floor_section(position.z)},
        {local_coordinate(position.x), local_coordinate(position.y), local_coordinate(position.z)}};
}
constexpr bool valid_chunk(ChunkPos position) noexcept {
    constexpr auto minimum = std::numeric_limits<std::int64_t>::min() / section_edge;
    constexpr auto maximum = std::numeric_limits<std::int64_t>::max() / section_edge;
    return position.x >= minimum && position.x <= maximum && position.y >= minimum &&
           position.y <= maximum && position.z >= minimum && position.z <= maximum;
}
constexpr std::size_t block_index(LocalPos local) {
    if (local.x >= section_edge || local.y >= section_edge || local.z >= section_edge)
        throw std::out_of_range("local block coordinate outside section");
    return static_cast<std::size_t>(local.x) + 16U * static_cast<std::size_t>(local.z) +
           256U * static_cast<std::size_t>(local.y);
}
constexpr LocalPos local_from_index(std::size_t index) {
    if (index >= section_volume)
        throw std::out_of_range("block index outside section");
    return {static_cast<std::uint8_t>(index % 16), static_cast<std::uint8_t>(index / 256),
            static_cast<std::uint8_t>((index / 16) % 16)};
}
inline std::expected<BlockPos, std::string> join(ChunkPos chunk, LocalPos local) {
    if (!valid_chunk(chunk) || local.x >= 16 || local.y >= 16 || local.z >= 16)
        return std::unexpected("coordinate outside signed 64-bit world");
    return BlockPos{chunk.x * 16 + local.x, chunk.y * 16 + local.y, chunk.z * 16 + local.z};
}
// Unsigned subtraction preserves small deltas even at INT64_MIN/MAX, without signed overflow.
inline double relative_axis(std::int64_t position, std::int64_t origin) noexcept {
    if (position >= origin)
        return static_cast<double>(static_cast<std::uint64_t>(position) -
                                   static_cast<std::uint64_t>(origin));
    return -static_cast<double>(static_cast<std::uint64_t>(origin) -
                                static_cast<std::uint64_t>(position));
}
inline std::array<double, 3> render_relative(BlockPos position, BlockPos origin) noexcept {
    return {relative_axis(position.x, origin.x), relative_axis(position.y, origin.y),
            relative_axis(position.z, origin.z)};
}
} // namespace voxelmc
