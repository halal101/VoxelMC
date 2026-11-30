#include <voxelmc/world/world.hpp>

#include <chrono>
#include <stdexcept>

namespace voxelmc {
World::World(JobSystem &jobs, std::shared_ptr<const WorldGenerator> generator, WorldLimits limits)
    : jobs_(jobs), generator_(std::move(generator)), limits_(limits) {
    if (!generator_ || limits.minimum_section_y > limits.maximum_section_y ||
        limits.max_loaded_sections == 0 || limits.max_pending_jobs == 0 ||
        !valid_chunk({0, limits.minimum_section_y, 0}) ||
        !valid_chunk({0, limits.maximum_section_y, 0}))
        throw std::invalid_argument("invalid world configuration");
}
World::~World() {
    for (const auto &work : pending_)
        work.job.cancel();
    // Tasks own only generator/output snapshots, so World destruction never needs to wait.
}
bool World::request(ChunkPos position, JobPriority priority) {
    if (!valid_chunk(position) || position.y < limits_.minimum_section_y ||
        position.y > limits_.maximum_section_y || chunks_.contains(position) ||
        chunks_.size() >= limits_.max_loaded_sections ||
        pending_.size() >= limits_.max_pending_jobs)
        return false;
    auto chunk = std::make_shared<Chunk>(position);
    chunk->transition(ChunkState::requested);
    chunk->transition(ChunkState::generating);
    auto output = std::make_shared<std::optional<Section>>();
    // Reserve bookkeeping before work submission, so allocation failures cannot strand jobs.
    pending_.reserve(pending_.size() + 1);
    chunks_.emplace(position, chunk);
    try {
        auto job = jobs_.submit(
            [generator = generator_, output, position](std::stop_token stop) {
                output->emplace(generator->generate(position, std::move(stop)));
            },
            priority);
        pending_.push_back({chunk, chunk->revision(), std::move(output), std::move(job)});
    } catch (...) {
        chunks_.erase(position);
        throw;
    }
    return true;
}
bool World::unload(ChunkPos position) {
    const auto found = chunks_.find(position);
    if (found == chunks_.end())
        return false;
    for (const auto &work : pending_)
        if (work.chunk.lock() == found->second)
            work.job.cancel();
    found->second->transition(ChunkState::unloading);
    chunks_.erase(found);
    return true;
}
std::size_t World::poll() {
    std::size_t accepted = 0;
    for (std::size_t index = 0; index < pending_.size();) {
        if (pending_[index].job.completion.wait_for(std::chrono::seconds(0)) !=
            std::future_status::ready) {
            ++index;
            continue;
        }
        auto work = std::move(pending_[index]);
        pending_.erase(pending_.begin() + static_cast<std::ptrdiff_t>(index));
        auto chunk = work.chunk.lock();
        if (!chunk)
            continue; // Unloaded requests, including cancellations, are intentionally discarded.
        try {
            work.job.get();
            auto generated = std::move(*work.output);
            if (!generated.has_value())
                throw std::runtime_error("generator produced no section");
            if (chunk->accept_generated(work.revision, std::move(*generated)))
                ++accepted;
        } catch (...) {
            chunks_.erase(chunk->position());
            throw;
        }
    }
    return accepted;
}
Chunk *World::find(ChunkPos position) {
    const auto found = chunks_.find(position);
    return found == chunks_.end() ? nullptr : found->second.get();
}
const Chunk *World::find(ChunkPos position) const {
    const auto found = chunks_.find(position);
    return found == chunks_.end() ? nullptr : found->second.get();
}
} // namespace voxelmc
