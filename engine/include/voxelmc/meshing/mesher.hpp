#pragma once

#include <voxelmc/world/section.hpp>

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <vector>

namespace voxelmc {
enum class MeshingStrategy : std::uint8_t { reference, culled, greedy };
struct Quad {
    std::array<std::uint8_t, 3> origin;
    std::uint8_t width, height, axis;
    std::int8_t sign;
    BlockId block;
    // U=(axis+1)%3, V=(axis+2)%3. Positive winding: O,O+U,O+U+V,O+V.
    // Reverse the order for negative normals. Positions are section-relative integers.
};
struct ChunkMesh {
    std::vector<Quad> opaque, cutout, transparent;
    [[nodiscard]] std::size_t quad_count() const noexcept;
    [[nodiscard]] std::size_t unit_faces() const noexcept;
    [[nodiscard]] std::size_t storage_bytes() const noexcept;
};
// Called only for the one-cell section boundary. Absent callback means neighboring air.
using NeighborSampler = std::function<BlockId(int x, int y, int z)>;
ChunkMesh mesh_section(const Section &section, const BlockRegistry &registry,
                       MeshingStrategy strategy = MeshingStrategy::greedy,
                       const NeighborSampler &neighbors = {});
} // namespace voxelmc
