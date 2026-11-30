#include <voxelmc/world/section.hpp>

#include <algorithm>
#include <array>
#include <bit>
#include <stdexcept>

namespace voxelmc {
Section::Section(BlockId fill) : palette_{fill} {}
std::uint16_t Section::palette_index(std::size_t index) const {
    if (index >= section_volume)
        throw std::out_of_range("section index");
    if (bits_ == 0)
        return 0;
    const auto offset = index * bits_;
    const auto word = offset / 64;
    const auto shift = static_cast<unsigned>(offset % 64);
    auto value = words_[word] >> shift;
    if (shift + bits_ > 64)
        value |= words_[word + 1] << (64 - shift);
    return static_cast<std::uint16_t>(value & ((1ULL << bits_) - 1));
}
void Section::write_index(std::size_t index, std::uint16_t value) {
    if (bits_ == 0)
        return;
    const auto offset = index * bits_;
    const auto word = offset / 64;
    const auto shift = static_cast<unsigned>(offset % 64);
    const auto mask = (1ULL << bits_) - 1;
    words_[word] = (words_[word] & ~(mask << shift)) | (static_cast<std::uint64_t>(value) << shift);
    if (shift + bits_ > 64) {
        const auto remaining = shift + bits_ - 64;
        const auto upper_mask = (1ULL << remaining) - 1;
        words_[word + 1] =
            (words_[word + 1] & ~upper_mask) | (static_cast<std::uint64_t>(value) >> (64 - shift));
    }
}
void Section::repack(unsigned bits) {
    std::array<std::uint16_t, section_volume> previous{};
    for (std::size_t index = 0; index < section_volume; ++index)
        previous[index] = palette_index(index);
    std::vector<std::uint64_t> new_words((section_volume * bits + 63) / 64, 0);
    words_ = std::move(new_words);
    bits_ = bits;
    for (std::size_t index = 0; index < section_volume; ++index)
        write_index(index, previous[index]);
}
BlockId Section::get(std::size_t index) const {
    return palette_[palette_index(index)];
}
bool Section::set(std::size_t index, BlockId block) {
    if (get(index) == block)
        return false;
    auto found = std::ranges::find(palette_, block);
    if (found == palette_.end() && palette_.size() >= section_volume) {
        compact();
        found = std::ranges::find(palette_, block);
    }
    if (found == palette_.end()) {
        const auto required =
            static_cast<unsigned>(std::bit_width(static_cast<unsigned>(palette_.size())));
        if (required > bits_)
            repack(required);
        palette_.push_back(block);
        found = palette_.end() - 1;
    }
    write_index(index, static_cast<std::uint16_t>(found - palette_.begin()));
    if (palette_.size() > section_volume)
        compact();
    return true;
}
void Section::fill(BlockId block) {
    palette_ = {block};
    bits_ = 0;
    words_.clear();
    words_.shrink_to_fit();
}
void Section::compact() {
    Section packed(get(0));
    for (std::size_t index = 1; index < section_volume; ++index)
        packed.set(index, get(index));
    *this = std::move(packed);
}
std::size_t Section::storage_bytes() const noexcept {
    return palette_.capacity() * sizeof(BlockId) + words_.capacity() * sizeof(std::uint64_t);
}
} // namespace voxelmc
