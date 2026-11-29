#include <voxelmc/meshing/mesher.hpp>

#include <gtest/gtest.h>

#include <array>
#include <random>
#include <set>
#include <tuple>

using namespace voxelmc;
namespace {
using Face = std::tuple<int, int, int, int, int, int>;
std::set<Face> expand(const ChunkMesh &mesh) {
    std::set<Face> faces;
    for (const auto *layer : {&mesh.opaque, &mesh.cutout, &mesh.transparent}) {
        for (const auto &quad : *layer) {
            const auto u = static_cast<std::size_t>((quad.axis + 1) % 3),
                       v = static_cast<std::size_t>((quad.axis + 2) % 3);
            for (int y = 0; y < quad.height; ++y)
                for (int x = 0; x < quad.width; ++x) {
                    std::array<int, 3> position{quad.origin[0], quad.origin[1], quad.origin[2]};
                    position[u] += x;
                    position[v] += y;
                    EXPECT_TRUE(faces
                                    .emplace(position[0], position[1], position[2], quad.axis,
                                             quad.sign, quad.block.value)
                                    .second);
                }
        }
    }
    return faces;
}
} // namespace
TEST(Meshing, UniformReferenceCullingAndGreedy) {
    BlockRegistry registry;
    const auto stone = *registry.add({"test:stone", "Stone"});
    Section section(stone);
    EXPECT_EQ(mesh_section(Section{}, registry).quad_count(), 0);
    EXPECT_EQ(mesh_section(section, registry, MeshingStrategy::reference).quad_count(), 24576);
    const auto culled = mesh_section(section, registry, MeshingStrategy::culled);
    const auto greedy = mesh_section(section, registry, MeshingStrategy::greedy);
    EXPECT_EQ(culled.quad_count(), 1536);
    EXPECT_EQ(greedy.quad_count(), 6);
    EXPECT_EQ(greedy.unit_faces(), 1536);
    EXPECT_EQ(expand(culled), expand(greedy));
}
TEST(Meshing, NeighborBoundariesOccludeOnlyCoveredFaces) {
    BlockRegistry registry;
    const auto stone = *registry.add({"test:stone", "Stone"});
    const auto neighbor = [&](int x, int, int) { return x == 16 ? stone : air; };
    const auto mesh = mesh_section(Section(stone), registry, MeshingStrategy::greedy, neighbor);
    EXPECT_EQ(mesh.quad_count(), 5);
    for (const auto &quad : mesh.opaque)
        EXPECT_FALSE(quad.axis == 0 && quad.sign == 1);
}
TEST(Meshing, RandomizedFaceCoverageAndSeparateLayers) {
    BlockRegistry registry;
    const auto stone = *registry.add({"test:stone", "Stone"});
    const auto glass = *registry.add({"test:glass", "Glass", RenderLayer::transparent, false});
    const auto leaf = *registry.add({"test:leaf", "Leaf", RenderLayer::cutout, false});
    std::mt19937 random(891);
    for (int repetition = 0; repetition < 8; ++repetition) {
        Section section;
        for (std::size_t index = 0; index < section_volume; ++index) {
            const std::array choices{air, stone, glass, leaf};
            section.set(index, choices[random() % choices.size()]);
        }
        const auto greedy = mesh_section(section, registry);
        const auto culled = mesh_section(section, registry, MeshingStrategy::culled);
        EXPECT_EQ(expand(greedy), expand(culled));
        EXPECT_FALSE(greedy.opaque.empty());
        EXPECT_FALSE(greedy.transparent.empty());
        EXPECT_FALSE(greedy.cutout.empty());
        EXPECT_LE(greedy.quad_count(), culled.quad_count());
    }
}
