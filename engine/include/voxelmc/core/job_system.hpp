#pragma once

#include <condition_variable>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <future>
#include <mutex>
#include <queue>
#include <span>
#include <stop_token>
#include <thread>
#include <vector>

namespace voxelmc {
enum class JobPriority : std::uint8_t { background, normal, urgent };
class JobSystem;
struct JobHandle {
    const JobSystem *owner{};
    std::shared_future<void> completion;
    std::stop_source cancellation;
    void cancel() const noexcept {
        // Copies share the stop state; request_stop itself is non-const in the standard API.
        auto source = cancellation;
        source.request_stop();
    }
    void get() const {
        completion.get();
    }
};
// Workers never block waiting for dependencies; ready jobs are selected under the queue lock.
// Dependencies must be valid handles submitted to this same pool. Cycles cannot be constructed.
// Shutdown drains jobs, propagates failures, then joins workers. Work must cooperate with cancel.
class JobSystem {
  public:
    explicit JobSystem(std::size_t workers, std::size_t capacity = 1024);
    ~JobSystem();
    JobSystem(const JobSystem &) = delete;
    JobSystem &operator=(const JobSystem &) = delete;
    JobHandle submit(std::function<void(std::stop_token)> work,
                     JobPriority priority = JobPriority::normal,
                     std::span<const JobHandle> dependencies = {});
    void shutdown();
    [[nodiscard]] std::size_t pending() const;

  private:
    struct Job {
        std::uint64_t sequence;
        JobPriority priority;
        std::function<void(std::stop_token)> work;
        std::vector<std::shared_future<void>> dependencies;
        std::promise<void> promise;
        std::stop_source cancellation;
    };
    void run();
    mutable std::mutex mutex_;
    std::mutex shutdown_mutex_;
    std::condition_variable ready_;
    std::vector<Job> queue_;
    std::vector<std::thread> workers_;
    std::size_t capacity_;
    std::uint64_t sequence_{};
    bool stopping_{};
};
} // namespace voxelmc
