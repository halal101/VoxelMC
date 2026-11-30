#include <voxelmc/serialization/chunk_archive.hpp>

#include <gtest/gtest.h>
#include <zstd.h>

#include <chrono>
#include <random>

using namespace voxelmc;
namespace {
BlockRegistry make_registry(bool reverse = false) {
    BlockRegistry registry;
    if (reverse) {
        (void)registry.add({"test:dirt", "Dirt"});
        (void)registry.add({"test:stone", "Stone"});
    } else {
        (void)registry.add({"test:stone", "Stone"});
        (void)registry.add({"test:dirt", "Dirt"});
    }
    registry.freeze();
    return registry;
}
void append(std::vector<std::byte> &bytes, std::uint64_t value, unsigned width) {
    for (unsigned i = 0; i < width; ++i)
        bytes.push_back(static_cast<std::byte>((value >> (8 * i)) & 255U));
}
void checksum(std::vector<std::byte> &bytes) {
    std::uint32_t crc = 0xffffffffU;
    for (auto byte : bytes) {
        crc ^= static_cast<std::uint8_t>(byte);
        for (int i = 0; i < 8; ++i)
            crc = (crc >> 1) ^ ((0U - (crc & 1U)) & 0xedb88320U);
    }
    const std::uint32_t digest = ~crc;
    append(bytes, digest, 4);
}
std::vector<std::byte> forged_payload(std::span<const std::byte> raw) {
    auto registry = make_registry();
    auto valid = *encode_chunk({42, {0, 0, 0}, Section{}}, registry);
    valid.resize(44);
    append(valid, raw.size(), 4);
    std::vector<std::byte> compressed(ZSTD_compressBound(raw.size()));
    const auto size =
        ZSTD_compress(compressed.data(), compressed.size(), raw.data(), raw.size(), 1);
    append(valid, size, 4);
    valid.insert(valid.end(), compressed.begin(),
                 compressed.begin() + static_cast<std::ptrdiff_t>(size));
    checksum(valid);
    return valid;
}
} // namespace
TEST(Archive, RoundTripSeedCoordinatesAndRegistryRemapping) {
    const auto registry = make_registry();
    Section section;
    for (std::size_t i = 0; i < section_volume; ++i)
        section.set(i, {static_cast<std::uint16_t>(i % 3)});
    auto encoded = encode_chunk({0xffffffffffffffffULL, {-42, 7, -3}, section}, registry);
    ASSERT_TRUE(encoded) << encoded.error();
    const auto reordered = make_registry(true);
    auto decoded = decode_chunk(*encoded, reordered);
    ASSERT_TRUE(decoded) << decoded.error();
    EXPECT_EQ(decoded->seed, 0xffffffffffffffffULL);
    EXPECT_EQ(decoded->position, (ChunkPos{-42, 7, -3}));
    for (std::size_t i = 0; i < section_volume; ++i)
        EXPECT_EQ(registry.get(section.get(i)).name, reordered.get(decoded->blocks.get(i)).name);
    BlockRegistry missing;
    EXPECT_FALSE(decode_chunk(*encoded, missing));
}
TEST(Archive, EveryTruncationAndBitCorruptionIsRejected) {
    const auto registry = make_registry();
    const auto bytes = *encode_chunk({42, {-1, 0, 1}, Section({1})}, registry);
    for (std::size_t length = 0; length < bytes.size(); ++length)
        EXPECT_FALSE(decode_chunk(std::span(bytes).first(length), registry)) << length;
    for (std::size_t index = 0; index < bytes.size(); ++index) {
        auto corrupt = bytes;
        corrupt[index] ^= std::byte{0x40};
        EXPECT_FALSE(decode_chunk(corrupt, registry)) << index;
    }
}
TEST(Archive, ValidChecksumCannotBypassSemanticValidation) {
    const auto registry = make_registry();
    auto bytes = *encode_chunk({42, {}, Section{}}, registry);
    bytes.resize(bytes.size() - 4);
    bytes[8] = std::byte{99};
    checksum(bytes);
    EXPECT_EQ(decode_chunk(bytes, registry).error(), "unsupported chunk format version");
    bytes = *encode_chunk({42, {}, Section{}}, registry);
    bytes.resize(bytes.size() - 4);
    for (std::size_t i = 44; i < 48; ++i)
        bytes[i] = std::byte{255};
    checksum(bytes);
    EXPECT_EQ(decode_chunk(bytes, registry).error(), "invalid decompression size");
    std::vector<std::byte> payload{std::byte{0}, std::byte{0}, std::byte{0}};
    EXPECT_EQ(decode_chunk(forged_payload(payload), registry).error(), "invalid palette size");
    payload.clear();
    append(payload, 1, 2);
    const std::string name = "test:stone";
    append(payload, name.size(), 2);
    for (auto c : name)
        payload.push_back(static_cast<std::byte>(c));
    append(payload, 12, 1); // Uniform palette must use zero bits, not 12.
    EXPECT_EQ(decode_chunk(forged_payload(payload), registry).error(), "invalid palette bit width");
    payload.back() = std::byte{0};
    payload.push_back(std::byte{0});
    EXPECT_EQ(decode_chunk(forged_payload(payload), registry).error(),
              "unexpected palette trailing data");
}
TEST(Archive, RandomInputsAndInvalidSourceIdsAreRejected) {
    const auto registry = make_registry();
    EXPECT_FALSE(encode_chunk({42, {}, Section({65535})}, registry));
    std::mt19937 random(777);
    for (std::size_t length = 0; length < 2048; length += 7) {
        std::vector<std::byte> bytes(length);
        for (auto &value : bytes)
            value = static_cast<std::byte>(random() % 256);
        EXPECT_FALSE(decode_chunk(bytes, registry));
    }
}
TEST(Archive, AtomicReplacementAndMissingFile) {
    const auto registry = make_registry();
    const auto directory =
        std::filesystem::temp_directory_path() /
        ("voxelmc-archive-test-" +
         std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    ASSERT_TRUE(std::filesystem::create_directory(directory));
    struct Cleanup {
        std::filesystem::path path;
        ~Cleanup() {
            std::filesystem::remove_all(path);
        }
    } cleanup{directory};
    const auto path = directory / "section.vxc";
    EXPECT_FALSE(load_chunk(path, registry));
    ASSERT_TRUE(save_chunk_atomic(path, {42, {-1, 0, 1}, Section({1})}, registry));
    ASSERT_TRUE(save_chunk_atomic(path, {43, {-1, 0, 1}, Section({2})}, registry));
    const auto decoded = load_chunk(path, registry);
    ASSERT_TRUE(decoded) << decoded.error();
    EXPECT_EQ(decoded->seed, 43);
    EXPECT_EQ(decoded->blocks.get(1023), (BlockId{2}));
    EXPECT_FALSE(save_chunk_atomic(path, {0, {}, Section({65535})}, registry));
    EXPECT_EQ(load_chunk(path, registry)->seed, 43);
    EXPECT_FALSE(
        save_chunk_atomic(directory / "missing" / "section.vxc", {42, {}, Section{}}, registry));
    EXPECT_EQ(std::distance(std::filesystem::directory_iterator(directory),
                            std::filesystem::directory_iterator{}),
              1);
}
