#pragma once

#include <voxelmc/core/job_system.hpp>
#include <voxelmc/world/chunk.hpp>
#include <voxelmc/world/generator.hpp>

#include <map>
#include <memory>
#include <optional>
#include <vector>

namespace voxelmc {
struct WorldLimits {
    std::int64_t minimum_section_y{-4};
    std::int64_t maximum_section_y{19};
    std::size_t max_loaded_sections{4096};
    std::size_t max_pending_jobs{128};
};
// One World instance per dimension; owner-thread requests/edits, value-owned worker output.
// JobSystem must outlive World. Generator must be immutable and thread safe.
class World {
  public:
    World(JobSystem &jobs, std::shared_ptr<const WorldGenerator> generator,
          WorldLimits limits = {});
    bool request(ChunkPos position, JobPriority priority = JobPriority::normal);
    bool unload(ChunkPos position);
    // Polls completed futures without waiting; propagates job exceptions after removing failed
    // work.
    std::size_t poll();
    [[nodiscard]] Chunk *find(ChunkPos position);
    [[nodiscard]] const Chunk *find(ChunkPos position) const;
    [[nodiscard]] std::size_t loaded() const noexcept {
        return chunks_.size();
    }
    [[nodiscard]] std::size_t pending() const noexcept {
        return pending_.size();
    }
    ~World();

  private:
    struct Pending {
        std::weak_ptr<Chunk> chunk;
        std::uint64_t revision;
        std::shared_ptr<std::optional<Section>> output;
        JobHandle job;
    };
    JobSystem &jobs_;
    std::shared_ptr<const WorldGenerator> generator_;
    WorldLimits limits_;
    std::map<ChunkPos, std::shared_ptr<Chunk>> chunks_;
    std::vector<Pending> pending_;
};
} // namespace voxelmc
