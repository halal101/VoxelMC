#pragma once

#include <voxelmc/core/config.hpp>
#include <voxelmc/core/events.hpp>
#include <voxelmc/core/job_system.hpp>

#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>

namespace voxelmc {
enum class EngineState : std::uint8_t { stopped, running };
struct LifecycleEvent {
    EngineState state;
};
struct FrameResult {
    std::size_t ticks;
    double interpolation;
    double dropped_seconds;
};
// Explicit frame input keeps simulation testable and independent of SDL/Android lifecycle.
class Engine {
  public:
    explicit Engine(EngineConfig config = {});
    ~Engine();
    Engine(const Engine &) = delete;
    Engine &operator=(const Engine &) = delete;
    void start();
    void stop();
    FrameResult advance(double elapsed_seconds, const std::function<void(double)> &simulate,
                        const std::function<void(double)> &render);
    [[nodiscard]] EngineState state() const noexcept {
        return state_;
    }
    JobSystem &jobs();
    EventBus<LifecycleEvent> &events() noexcept {
        return events_;
    }

  private:
    EngineConfig config_;
    EngineState state_{EngineState::stopped};
    double accumulator_{};
    EventBus<LifecycleEvent> events_;
    std::unique_ptr<JobSystem> jobs_;
};
} // namespace voxelmc
