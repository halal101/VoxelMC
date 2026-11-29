#include <voxelmc/core/engine.hpp>

#include <algorithm>
#include <cmath>
#include <spdlog/spdlog.h>
#include <stdexcept>

namespace voxelmc {
Engine::Engine(EngineConfig config) : config_(config) {
    if (const auto result = validate_config(config); !result)
        throw std::invalid_argument(result.error());
}
Engine::~Engine() {
    // Destructors must not invoke user callbacks that can throw.
    jobs_.reset();
}
void Engine::start() {
    if (state_ != EngineState::stopped)
        throw std::logic_error("engine already running");
    jobs_ = std::make_unique<JobSystem>(config_.workers, config_.queue_capacity);
    accumulator_ = 0;
    state_ = EngineState::running;
    spdlog::info("VoxelMC started with {} workers", config_.workers);
    events_.dispatch({state_});
}
void Engine::stop() {
    if (state_ == EngineState::stopped)
        return;
    jobs_.reset();
    state_ = EngineState::stopped;
    events_.dispatch({state_});
    spdlog::info("VoxelMC stopped");
}
FrameResult Engine::advance(double elapsed, const std::function<void(double)> &simulate,
                            const std::function<void(double)> &render) {
    if (state_ != EngineState::running)
        throw std::logic_error("engine is not running");
    if (!std::isfinite(elapsed) || elapsed < 0)
        throw std::invalid_argument("frame duration must be finite and nonnegative");
    const double budget = config_.tick_seconds * static_cast<double>(config_.max_catchup_ticks);
    const double accepted = std::min(elapsed, budget);
    const double dropped = elapsed - accepted;
    accumulator_ += accepted;
    std::size_t ticks = 0;
    while (accumulator_ >= config_.tick_seconds && ticks < config_.max_catchup_ticks) {
        simulate(config_.tick_seconds);
        accumulator_ -= config_.tick_seconds;
        ++ticks;
    }
    const double interpolation = accumulator_ / config_.tick_seconds;
    render(interpolation);
    return {ticks, interpolation, dropped};
}
JobSystem &Engine::jobs() {
    if (!jobs_)
        throw std::logic_error("engine is not running");
    return *jobs_;
}
} // namespace voxelmc
