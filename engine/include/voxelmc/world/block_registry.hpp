#pragma once

#include <compare>
#include <cstdint>
#include <expected>
#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace voxelmc {
struct BlockId {
    std::uint16_t value{};
    auto operator<=>(const BlockId &) const = default;
};
inline constexpr BlockId air{0};
enum class RenderLayer : std::uint8_t { opaque, cutout, transparent };
struct BlockDefinition {
    std::string name;
    std::string display_name;
    RenderLayer layer{RenderLayer::opaque};
    bool solid{true};
    std::uint8_t emission{0};
    std::uint8_t absorption{15};
    float hardness{1};
    std::uint16_t material{0};
};
// Build on the owner thread then freeze before sharing with workers.
// Names are persistent identity; numeric IDs are registry-local, not disk identity.
class BlockRegistry {
  public:
    BlockRegistry();
    std::expected<BlockId, std::string> add(BlockDefinition definition);
    [[nodiscard]] std::expected<BlockId, std::string> find(std::string_view name) const;
    [[nodiscard]] const BlockDefinition &get(BlockId id) const;
    [[nodiscard]] bool contains(BlockId id) const noexcept;
    [[nodiscard]] std::size_t size() const noexcept {
        return definitions_.size();
    }
    void freeze() noexcept {
        frozen_ = true;
    }
    [[nodiscard]] bool frozen() const noexcept {
        return frozen_;
    }

  private:
    bool frozen_{};
    std::vector<BlockDefinition> definitions_;
    std::map<std::string, BlockId, std::less<>> names_;
};
} // namespace voxelmc
