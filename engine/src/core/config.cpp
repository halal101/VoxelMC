#include <voxelmc/core/config.hpp>

#include <array>
#include <cmath>
#include <fstream>
#include <system_error>
#include <toml++/toml.hpp>

namespace voxelmc {
std::expected<void, std::string> validate_config(const EngineConfig &config) {
    if (config.workers == 0 || config.workers > 256)
        return std::unexpected("workers must be between 1 and 256");
    if (config.queue_capacity == 0 || config.queue_capacity > 1'000'000)
        return std::unexpected("queue_capacity must be between 1 and 1000000");
    if (!std::isfinite(config.tick_seconds) || config.tick_seconds < 0.001 ||
        config.tick_seconds > 1.0)
        return std::unexpected("tick_seconds must be finite and between 0.001 and 1");
    if (config.max_catchup_ticks == 0 || config.max_catchup_ticks > 1024)
        return std::unexpected("max_catchup_ticks must be between 1 and 1024");
    return {};
}
std::expected<EngineConfig, std::string> load_config(const std::filesystem::path &path) {
    std::ifstream input(path, std::ios::binary);
    if (!input)
        return std::unexpected("configuration is unreadable");
    std::array<char, 65537> bytes{};
    input.read(bytes.data(), static_cast<std::streamsize>(bytes.size()));
    const auto count = input.gcount();
    if (input.bad() || count > 65536)
        return std::unexpected("configuration is unreadable or exceeds 64 KiB");
    try {
        const auto table =
            toml::parse(std::string_view(bytes.data(), static_cast<std::size_t>(count)));
        EngineConfig result;
        const auto read_size = [&](const char *key, std::size_t &value) {
            if (!table.contains(key))
                return true;
            const auto integer = table[key].value<std::int64_t>();
            if (!integer || *integer < 0 || *integer > 1'000'000)
                return false;
            value = static_cast<std::size_t>(*integer);
            return true;
        };
        if (!read_size("workers", result.workers) ||
            !read_size("queue_capacity", result.queue_capacity) ||
            !read_size("max_catchup_ticks", result.max_catchup_ticks))
            return std::unexpected("configuration integer has an invalid type or range");
        if (table.contains("tick_seconds")) {
            const auto tick = table["tick_seconds"].value<double>();
            if (!tick)
                return std::unexpected("tick_seconds must be numeric");
            result.tick_seconds = *tick;
        }
        if (const auto valid = validate_config(result); !valid)
            return std::unexpected(valid.error());
        return result;
    } catch (const toml::parse_error &parse_error) {
        return std::unexpected(std::string(parse_error.description()));
    }
}
} // namespace voxelmc
