#pragma once

#include <voxelmc/world/block_registry.hpp>
#include <voxelmc/world/coordinates.hpp>

#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace voxelmc {
// Value-owned section. Snapshot by copy for workers; only its owner may mutate it.
// Uniform sections allocate no index words. Call compact() after large edit batches.
class Section {
  public:
    explicit Section(BlockId fill = air);
    [[nodiscard]] BlockId get(std::size_t index) const;
    [[nodiscard]] BlockId get(LocalPos local) const {
        return get(block_index(local));
    }
    bool set(std::size_t index, BlockId block);
    bool set(LocalPos local, BlockId block) {
        return set(block_index(local), block);
    }
    void fill(BlockId block);
    void compact();
    [[nodiscard]] std::size_t storage_bytes() const noexcept;
    [[nodiscard]] unsigned bits_per_block() const noexcept {
        return bits_;
    }
    [[nodiscard]] std::span<const BlockId> palette() const noexcept {
        return palette_;
    }

  private:
    [[nodiscard]] std::uint16_t palette_index(std::size_t index) const;
    void write_index(std::size_t index, std::uint16_t value);
    void repack(unsigned bits);
    unsigned bits_{};
    std::vector<BlockId> palette_;
    std::vector<std::uint64_t> words_;
};
} // namespace voxelmc
