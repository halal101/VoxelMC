#pragma once

#include <voxelmc/world/section.hpp>

#include <cstdint>
#include <span>
#include <utility>

namespace voxelmc {
enum class ChunkState : std::uint8_t {
    unloaded,
    requested,
    loading,
    generating,
    generated,
    lighting,
    meshing,
    upload_pending,
    ready,
    unloading
};
// Owner-thread state machine; worker results carry a revision token, never a mutable Chunk*.
class Chunk {
  public:
    explicit Chunk(ChunkPos position) : position_(position) {
        if (!valid_chunk(position))
            throw std::out_of_range("invalid chunk position");
    }
    [[nodiscard]] ChunkState state() const noexcept {
        return state_;
    }
    [[nodiscard]] ChunkPos position() const noexcept {
        return position_;
    }
    [[nodiscard]] std::uint64_t revision() const noexcept {
        return revision_;
    }
    [[nodiscard]] const Section &blocks() const noexcept {
        return blocks_;
    }
    bool transition(ChunkState next) noexcept;
    bool accept_generated(std::uint64_t token, Section blocks);
    // One revision increment per edit batch; mesh results from previous revisions are rejected.
    bool edit(std::span<const std::pair<LocalPos, BlockId>> changes);
    bool accept_mesh(std::uint64_t token) noexcept;
    bool accept_upload(std::uint64_t token) noexcept;

  private:
    ChunkPos position_;
    Section blocks_;
    ChunkState state_{ChunkState::unloaded};
    std::uint64_t revision_{};
};
} // namespace voxelmc
