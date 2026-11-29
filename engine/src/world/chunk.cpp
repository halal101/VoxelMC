#include <voxelmc/world/chunk.hpp>

namespace voxelmc {
bool Chunk::transition(ChunkState next) noexcept {
    bool valid = false;
    switch (state_) {
    case ChunkState::unloaded:
        valid = next == ChunkState::requested;
        break;
    case ChunkState::requested:
        valid = next == ChunkState::loading || next == ChunkState::generating;
        break;
    case ChunkState::loading:
        valid = next == ChunkState::generating;
        break;
    case ChunkState::generating:
    case ChunkState::meshing:
    case ChunkState::upload_pending:
        break; // Completion requires the matching accept_* revision check.
    case ChunkState::generated:
        valid = next == ChunkState::lighting || next == ChunkState::meshing;
        break;
    case ChunkState::lighting:
        valid = next == ChunkState::meshing;
        break;
    case ChunkState::ready:
        valid = next == ChunkState::meshing || next == ChunkState::lighting;
        break;
    case ChunkState::unloading:
        valid = next == ChunkState::unloaded;
        break;
    }
    if (state_ != ChunkState::unloaded && state_ != ChunkState::unloading &&
        next == ChunkState::unloading)
        valid = true;
    if (!valid)
        return false;
    state_ = next;
    if (next == ChunkState::requested || next == ChunkState::unloading)
        ++revision_;
    return true;
}
bool Chunk::accept_generated(std::uint64_t token, Section blocks) {
    if (token != revision_ || (state_ != ChunkState::generating && state_ != ChunkState::loading))
        return false;
    blocks_ = std::move(blocks);
    state_ = ChunkState::generated;
    return true;
}
bool Chunk::edit(std::span<const std::pair<LocalPos, BlockId>> changes) {
    if (state_ == ChunkState::unloaded || state_ == ChunkState::requested ||
        state_ == ChunkState::loading || state_ == ChunkState::generating ||
        state_ == ChunkState::unloading)
        return false;
    // Validate the whole batch before modifying anything.
    for (const auto &[position, block] : changes) {
        (void)block;
        (void)block_index(position);
    }
    Section updated = blocks_;
    bool changed = false;
    for (const auto &[position, block] : changes)
        changed |= updated.set(position, block);
    if (changed) {
        blocks_ = std::move(updated);
        ++revision_;
        state_ = ChunkState::generated;
    }
    return changed;
}
bool Chunk::accept_mesh(std::uint64_t token) noexcept {
    if (token != revision_ || state_ != ChunkState::meshing)
        return false;
    state_ = ChunkState::upload_pending;
    return true;
}
bool Chunk::accept_upload(std::uint64_t token) noexcept {
    if (token != revision_ || state_ != ChunkState::upload_pending)
        return false;
    state_ = ChunkState::ready;
    return true;
}
} // namespace voxelmc
