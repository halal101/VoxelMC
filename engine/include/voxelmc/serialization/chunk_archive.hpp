#pragma once

#include <voxelmc/world/section.hpp>

#include <cstddef>
#include <cstdint>
#include <expected>
#include <filesystem>
#include <span>
#include <string>
#include <vector>

namespace voxelmc {
struct ChunkArchive {
    std::uint64_t seed;
    ChunkPos position;
    Section blocks;
};
// Versioned single-section prototype. Not yet a multi-section region/world format.
std::expected<std::vector<std::byte>, std::string> encode_chunk(const ChunkArchive &archive,
                                                                const BlockRegistry &registry);
std::expected<ChunkArchive, std::string> decode_chunk(std::span<const std::byte> bytes,
                                                      const BlockRegistry &registry);
std::expected<void, std::string> save_chunk_atomic(const std::filesystem::path &path,
                                                   const ChunkArchive &archive,
                                                   const BlockRegistry &registry);
std::expected<ChunkArchive, std::string> load_chunk(const std::filesystem::path &path,
                                                    const BlockRegistry &registry);
} // namespace voxelmc
