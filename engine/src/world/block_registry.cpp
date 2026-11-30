#include <voxelmc/world/block_registry.hpp>

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace voxelmc {
BlockRegistry::BlockRegistry() {
    definitions_.push_back({"voxelmc:air", "Air", RenderLayer::transparent, false, 0, 0, 0, 0});
    names_.emplace("voxelmc:air", air);
}
std::expected<BlockId, std::string> BlockRegistry::add(BlockDefinition definition) {
    if (frozen_)
        return std::unexpected("block registry is frozen");
    const auto separator = definition.name.find(':');
    const auto valid_character = [](unsigned char value) {
        return (value >= 'a' && value <= 'z') || (value >= '0' && value <= '9') || value == '_' ||
               value == '-' || value == '.' || value == ':' || value == '/';
    };
    if (definition.name.size() > 255 || separator == std::string::npos || separator == 0 ||
        separator + 1 == definition.name.size() ||
        definition.name.find(':', separator + 1) != std::string::npos ||
        !std::ranges::all_of(definition.name, valid_character))
        return std::unexpected("block name must be a lowercase namespaced identifier");
    if (names_.contains(definition.name))
        return std::unexpected("duplicate block identifier");
    if (definitions_.size() >= 65536 || definition.emission > 15 || definition.absorption > 15 ||
        !std::isfinite(definition.hardness) || definition.hardness < 0)
        return std::unexpected("invalid block properties or registry capacity exceeded");
    const BlockId id{static_cast<std::uint16_t>(definitions_.size())};
    definitions_.push_back(std::move(definition));
    try {
        names_.emplace(definitions_.back().name, id);
    } catch (...) {
        definitions_.pop_back();
        throw;
    }
    return id;
}
std::expected<BlockId, std::string> BlockRegistry::find(std::string_view name) const {
    const auto found = names_.find(name);
    if (found == names_.end())
        return std::unexpected("unknown block identifier: " + std::string(name));
    return found->second;
}
const BlockDefinition &BlockRegistry::get(BlockId id) const {
    return definitions_.at(id.value);
}
bool BlockRegistry::contains(BlockId id) const noexcept {
    return id.value < definitions_.size();
}
} // namespace voxelmc
