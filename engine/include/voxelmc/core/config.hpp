#pragma once

#include <cstddef>
#include <expected>
#include <filesystem>
#include <string>

namespace voxelmc {
struct EngineConfig {
    std::size_t workers{2};
    std::size_t queue_capacity{1024};
    double tick_seconds{1.0 / 60.0};
    std::size_t max_catchup_ticks{8};
};
// Bounded input, typed values, and strict ranges; no implicit string conversions.
std::expected<EngineConfig, std::string> load_config(const std::filesystem::path &path);
std::expected<void, std::string> validate_config(const EngineConfig &config);
} // namespace voxelmc
