#include <voxelmc/meshing/mesher.hpp>

#include <array>
#include <optional>

namespace voxelmc {
std::size_t ChunkMesh::quad_count() const noexcept {
    return opaque.size() + cutout.size() + transparent.size();
}
std::size_t ChunkMesh::unit_faces() const noexcept {
    std::size_t count = 0;
    for (const auto *layer : {&opaque, &cutout, &transparent})
        for (const auto &quad : *layer)
            count += static_cast<std::size_t>(quad.width) * quad.height;
    return count;
}
std::size_t ChunkMesh::storage_bytes() const noexcept {
    return (opaque.capacity() + cutout.capacity() + transparent.capacity()) * sizeof(Quad);
}
ChunkMesh mesh_section(const Section &section, const BlockRegistry &registry,
                       MeshingStrategy strategy, const NeighborSampler &neighbors) {
    ChunkMesh mesh;
    const auto mask_index = [](int row, int column) {
        return static_cast<std::size_t>(row) * 16 + static_cast<std::size_t>(column);
    };
    const auto sample = [&](const std::array<int, 3> &position) {
        if (position[0] < 0 || position[0] >= 16 || position[1] < 0 || position[1] >= 16 ||
            position[2] < 0 || position[2] >= 16)
            return neighbors ? neighbors(position[0], position[1], position[2]) : air;
        return section.get(LocalPos{static_cast<std::uint8_t>(position[0]),
                                    static_cast<std::uint8_t>(position[1]),
                                    static_cast<std::uint8_t>(position[2])});
    };
    for (std::uint8_t axis = 0; axis < 3; ++axis) {
        const auto u = static_cast<std::size_t>((axis + 1) % 3),
                   v = static_cast<std::size_t>((axis + 2) % 3);
        for (const std::int8_t sign : std::array<std::int8_t, 2>{-1, 1}) {
            for (int slice = 0; slice < 16; ++slice) {
                std::array<std::optional<BlockId>, 256> mask{};
                for (int row = 0; row < 16; ++row) {
                    for (int column = 0; column < 16; ++column) {
                        std::array<int, 3> position{};
                        position[axis] = slice;
                        position[u] = column;
                        position[v] = row;
                        const auto block = sample(position);
                        if (block == air)
                            continue;
                        position[axis] += sign;
                        const auto adjacent = sample(position);
                        const bool hidden = adjacent != air &&
                                            (registry.get(adjacent).layer == RenderLayer::opaque ||
                                             adjacent == block);
                        if (strategy == MeshingStrategy::reference || !hidden)
                            mask[mask_index(row, column)] = block;
                    }
                }
                for (int row = 0; row < 16; ++row) {
                    for (int column = 0; column < 16;) {
                        const auto block = mask[mask_index(row, column)];
                        if (!block) {
                            ++column;
                            continue;
                        }
                        int width = 1, height = 1;
                        if (strategy == MeshingStrategy::greedy) {
                            while (column + width < 16 &&
                                   mask[mask_index(row, column + width)] == block)
                                ++width;
                            bool extend = true;
                            while (row + height < 16 && extend) {
                                for (int x = 0; x < width; ++x)
                                    if (mask[mask_index(row + height, column + x)] != block) {
                                        extend = false;
                                        break;
                                    }
                                if (extend)
                                    ++height;
                            }
                        }
                        Quad quad{{},
                                  static_cast<std::uint8_t>(width),
                                  static_cast<std::uint8_t>(height),
                                  axis,
                                  sign,
                                  *block};
                        quad.origin[axis] = static_cast<std::uint8_t>(slice + (sign > 0 ? 1 : 0));
                        quad.origin[u] = static_cast<std::uint8_t>(column);
                        quad.origin[v] = static_cast<std::uint8_t>(row);
                        switch (registry.get(*block).layer) {
                        case RenderLayer::opaque:
                            mesh.opaque.push_back(quad);
                            break;
                        case RenderLayer::cutout:
                            mesh.cutout.push_back(quad);
                            break;
                        case RenderLayer::transparent:
                            mesh.transparent.push_back(quad);
                            break;
                        }
                        for (int y = 0; y < height; ++y)
                            for (int x = 0; x < width; ++x)
                                mask[mask_index(row + y, column + x)].reset();
                        column += width;
                    }
                }
            }
        }
    }
    return mesh;
}
} // namespace voxelmc
