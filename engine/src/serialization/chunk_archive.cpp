#include <voxelmc/serialization/chunk_archive.hpp>

#include <zstd.h>

#include <algorithm>
#include <bit>
#include <chrono>
#include <fstream>
#include <limits>
#include <random>
#include <set>
#include <stdexcept>
#include <system_error>
#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

namespace voxelmc {
namespace {
constexpr std::size_t max_raw_bytes = 1U << 20;
constexpr std::size_t max_file_bytes = 2U << 20;
constexpr std::array<std::byte, 8> magic{std::byte{'V'}, std::byte{'X'}, std::byte{'C'},
                                         std::byte{'H'}, std::byte{'U'}, std::byte{'N'},
                                         std::byte{'K'}, std::byte{0}};
void append(std::vector<std::byte> &output, std::uint64_t value, unsigned width) {
    for (unsigned i = 0; i < width; ++i)
        output.push_back(static_cast<std::byte>((value >> (i * 8)) & 255U));
}
class Reader {
  public:
    explicit Reader(std::span<const std::byte> input) : input_(input) {}
    std::span<const std::byte> take(std::size_t count) {
        if (count > input_.size() - offset_)
            throw std::runtime_error("truncated chunk archive");
        const auto result = input_.subspan(offset_, count);
        offset_ += count;
        return result;
    }
    std::uint64_t integer(unsigned width) {
        const auto bytes = take(width);
        std::uint64_t value = 0;
        for (unsigned i = 0; i < width; ++i)
            value |= static_cast<std::uint64_t>(bytes[i]) << (i * 8);
        return value;
    }
    [[nodiscard]] bool empty() const {
        return offset_ == input_.size();
    }

  private:
    std::span<const std::byte> input_;
    std::size_t offset_{};
};
std::uint32_t crc32(std::span<const std::byte> input) {
    std::uint32_t crc = 0xffffffffU;
    for (auto byte : input) {
        crc ^= static_cast<std::uint8_t>(byte);
        for (int bit = 0; bit < 8; ++bit)
            crc = (crc >> 1) ^ ((0U - (crc & 1U)) & 0xedb88320U);
    }
    return ~crc;
}
} // namespace
std::expected<std::vector<std::byte>, std::string> encode_chunk(const ChunkArchive &archive,
                                                                const BlockRegistry &registry) {
    if (!valid_chunk(archive.position))
        return std::unexpected("invalid archive position");
    Section section = archive.blocks;
    section.compact();
    std::vector<std::byte> raw;
    append(raw, section.palette().size(), 2);
    std::vector<std::uint16_t> indices(registry.size());
    for (std::size_t i = 0; i < section.palette().size(); ++i) {
        const auto id = section.palette()[i];
        if (!registry.contains(id))
            return std::unexpected("unknown block ID in section");
        const auto &name = registry.get(id).name;
        append(raw, name.size(), 2);
        for (auto value : name)
            raw.push_back(static_cast<std::byte>(value));
        indices[id.value] = static_cast<std::uint16_t>(i);
    }
    const auto bits = section.bits_per_block();
    append(raw, bits, 1);
    const auto offset = raw.size();
    raw.resize(offset + section_volume * bits / 8);
    for (std::size_t i = 0; i < section_volume; ++i) {
        const auto index = indices[section.get(i).value];
        for (unsigned bit = 0; bit < bits; ++bit)
            if (index & (1U << bit))
                raw[offset + (i * bits + bit) / 8] |=
                    static_cast<std::byte>(1U << ((i * bits + bit) % 8));
    }
    if (raw.size() > max_raw_bytes)
        return std::unexpected("palette payload exceeds 1 MiB");
    std::vector<std::byte> compressed(ZSTD_compressBound(raw.size()));
    const auto size =
        ZSTD_compress(compressed.data(), compressed.size(), raw.data(), raw.size(), 3);
    if (ZSTD_isError(size))
        return std::unexpected(ZSTD_getErrorName(size));
    compressed.resize(size);
    std::vector<std::byte> output(magic.begin(), magic.end());
    append(output, 1, 4);
    append(output, archive.seed, 8);
    for (auto coordinate : {archive.position.x, archive.position.y, archive.position.z})
        append(output, std::bit_cast<std::uint64_t>(coordinate), 8);
    append(output, raw.size(), 4);
    append(output, compressed.size(), 4);
    output.insert(output.end(), compressed.begin(), compressed.end());
    append(output, crc32(output), 4);
    return output;
}
std::expected<ChunkArchive, std::string> decode_chunk(std::span<const std::byte> bytes,
                                                      const BlockRegistry &registry) {
    if (bytes.size() < 56 || bytes.size() > max_file_bytes)
        return std::unexpected("invalid archive size");
    try {
        Reader trailer(bytes.last(4));
        if (crc32(bytes.first(bytes.size() - 4)) != trailer.integer(4))
            return std::unexpected("chunk checksum mismatch");
        Reader header(bytes.first(bytes.size() - 4));
        const auto signature = header.take(8);
        if (!std::ranges::equal(signature, magic))
            return std::unexpected("invalid chunk magic");
        if (header.integer(4) != 1)
            return std::unexpected("unsupported chunk format version");
        const auto seed = header.integer(8);
        const ChunkPos position{std::bit_cast<std::int64_t>(header.integer(8)),
                                std::bit_cast<std::int64_t>(header.integer(8)),
                                std::bit_cast<std::int64_t>(header.integer(8))};
        if (!valid_chunk(position))
            return std::unexpected("invalid chunk coordinates");
        const auto raw_size = static_cast<std::size_t>(header.integer(4));
        const auto compressed_size = static_cast<std::size_t>(header.integer(4));
        if (raw_size < 3 || raw_size > max_raw_bytes || compressed_size == 0)
            return std::unexpected("invalid decompression size");
        const auto compressed = header.take(compressed_size);
        if (!header.empty())
            return std::unexpected("unexpected trailing data");
        if (ZSTD_getFrameContentSize(compressed.data(), compressed.size()) != raw_size ||
            ZSTD_findFrameCompressedSize(compressed.data(), compressed.size()) != compressed_size)
            return std::unexpected("invalid Zstandard frame size");
        std::vector<std::byte> raw(raw_size);
        const auto size =
            ZSTD_decompress(raw.data(), raw.size(), compressed.data(), compressed.size());
        if (ZSTD_isError(size) || size != raw.size())
            return std::unexpected("Zstandard decompression failed");
        Reader payload(raw);
        const auto count = static_cast<std::size_t>(payload.integer(2));
        if (count == 0 || count > section_volume)
            return std::unexpected("invalid palette size");
        std::vector<BlockId> palette;
        std::set<BlockId> unique;
        for (std::size_t i = 0; i < count; ++i) {
            const auto length = static_cast<std::size_t>(payload.integer(2));
            if (length == 0 || length > 255)
                return std::unexpected("invalid block name length");
            const auto name_bytes = payload.take(length);
            const std::string name(reinterpret_cast<const char *>(name_bytes.data()),
                                   name_bytes.size());
            const auto id = registry.find(name);
            if (!id)
                return std::unexpected(id.error());
            if (!unique.insert(*id).second)
                return std::unexpected("duplicate palette entry");
            palette.push_back(*id);
        }
        const auto bits = static_cast<unsigned>(payload.integer(1));
        if (bits != static_cast<unsigned>(std::bit_width(count - 1)))
            return std::unexpected("invalid palette bit width");
        const auto packed = payload.take(section_volume * bits / 8);
        if (!payload.empty())
            return std::unexpected("unexpected palette trailing data");
        Section section(palette[0]);
        for (std::size_t i = 0; i < section_volume; ++i) {
            std::size_t index = 0;
            for (unsigned bit = 0; bit < bits; ++bit)
                index |=
                    static_cast<std::size_t>((static_cast<unsigned>(packed[(i * bits + bit) / 8]) >>
                                              ((i * bits + bit) % 8)) &
                                             1U)
                    << bit;
            if (index >= count)
                return std::unexpected("palette index outside palette");
            section.set(i, palette[index]);
        }
        return ChunkArchive{seed, position, std::move(section)};
    } catch (const std::runtime_error &error) {
        return std::unexpected(error.what());
    }
}
std::expected<void, std::string> save_chunk_atomic(const std::filesystem::path &path,
                                                   const ChunkArchive &archive,
                                                   const BlockRegistry &registry) {
    auto encoded = encode_chunk(archive, registry);
    if (!encoded)
        return std::unexpected(encoded.error());
    std::error_code error;
    auto parent = path.parent_path();
    if (parent.empty())
        parent = ".";
    std::random_device random;
    std::filesystem::path temporary_directory;
    bool created = false;
    for (int attempt = 0; attempt < 8 && !created; ++attempt) {
        temporary_directory =
            parent / (".voxelmc-save-" + std::to_string(random()) + "-" + std::to_string(random()));
        created = std::filesystem::create_directory(temporary_directory, error);
        if (error)
            return std::unexpected("cannot create temporary save directory: " + error.message());
    }
    if (!created)
        return std::unexpected("cannot reserve temporary save directory");
    struct Cleanup {
        std::filesystem::path directory;
        ~Cleanup() {
            std::error_code ignored;
            std::filesystem::remove_all(directory, ignored);
        }
    } cleanup{temporary_directory};
    const auto temporary = temporary_directory / "section.vxc";
    {
        std::ofstream output(temporary, std::ios::binary | std::ios::trunc);
        output.write(reinterpret_cast<const char *>(encoded->data()),
                     static_cast<std::streamsize>(encoded->size()));
        output.flush();
        if (!output)
            return std::unexpected("cannot write chunk save");
        output.close();
        if (!output)
            return std::unexpected("cannot close chunk save");
    }
#ifdef _WIN32
    if (!MoveFileExW(temporary.c_str(), path.c_str(),
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
        return std::unexpected("atomic replacement failed, Win32 error " +
                               std::to_string(GetLastError()));
#else
    std::filesystem::rename(temporary, path, error);
    if (error)
        return std::unexpected("atomic replacement failed: " + error.message());
#endif
    return {};
}
std::expected<ChunkArchive, std::string> load_chunk(const std::filesystem::path &path,
                                                    const BlockRegistry &registry) {
    // Measure and read the same open file; concurrent atomic replacement cannot change this
    // snapshot.
    std::ifstream input(path, std::ios::binary | std::ios::ate);
    if (!input)
        return std::unexpected("cannot open chunk save");
    const auto end = input.tellg();
    if (end < 0 || end > static_cast<std::streamoff>(max_file_bytes))
        return std::unexpected("invalid chunk file size");
    std::vector<std::byte> bytes(static_cast<std::size_t>(end));
    input.seekg(0);
    input.read(reinterpret_cast<char *>(bytes.data()), static_cast<std::streamsize>(bytes.size()));
    if (!input)
        return std::unexpected("cannot read chunk save");
    return decode_chunk(bytes, registry);
}
} // namespace voxelmc
