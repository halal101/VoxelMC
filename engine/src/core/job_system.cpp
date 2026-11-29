#include <voxelmc/core/job_system.hpp>

#include <algorithm>
#include <chrono>
#include <optional>
#include <stdexcept>

namespace voxelmc {
JobSystem::JobSystem(std::size_t workers, std::size_t capacity) : capacity_(capacity) {
    if (workers == 0 || workers > 256 || capacity == 0 || capacity > 1'000'000)
        throw std::invalid_argument("invalid job system capacity or worker count");
    try {
        for (std::size_t i = 0; i < workers; ++i)
            workers_.emplace_back([this] { run(); });
    } catch (...) {
        shutdown();
        throw;
    }
}
JobSystem::~JobSystem() {
    shutdown();
}
JobHandle JobSystem::submit(std::function<void(std::stop_token)> work, JobPriority priority,
                            std::span<const JobHandle> dependencies) {
    if (!work)
        throw std::invalid_argument("empty job");
    Job job{0, priority, std::move(work), {}, {}, {}};
    for (const auto &dependency : dependencies) {
        if (!dependency.completion.valid() || dependency.owner != this)
            throw std::invalid_argument("invalid job dependency");
        job.dependencies.push_back(dependency.completion);
    }
    JobHandle handle{this, job.promise.get_future().share(), job.cancellation};
    {
        std::lock_guard lock(mutex_);
        if (stopping_)
            throw std::runtime_error("job system is stopping");
        if (queue_.size() >= capacity_)
            throw std::runtime_error("job queue capacity exceeded");
        job.sequence = sequence_++;
        queue_.push_back(std::move(job));
    }
    ready_.notify_all();
    return handle;
}
void JobSystem::run() {
    const auto runnable = [](const Job &job) {
        return std::ranges::all_of(job.dependencies, [](const auto &dependency) {
            return dependency.wait_for(std::chrono::seconds(0)) == std::future_status::ready;
        });
    };
    for (;;) {
        std::optional<Job> job;
        {
            std::unique_lock lock(mutex_);
            ready_.wait(lock, [&] {
                return (stopping_ && queue_.empty()) || std::ranges::any_of(queue_, runnable);
            });
            if (stopping_ && queue_.empty())
                return;
            auto selected = queue_.end();
            for (auto it = queue_.begin(); it != queue_.end(); ++it) {
                if (runnable(*it) &&
                    (selected == queue_.end() || it->priority > selected->priority ||
                     (it->priority == selected->priority && it->sequence < selected->sequence)))
                    selected = it;
            }
            job.emplace(std::move(*selected));
            queue_.erase(selected);
        }
        try {
            for (const auto &dependency : job->dependencies)
                dependency.get();
            if (job->cancellation.stop_requested())
                throw std::runtime_error("job cancelled");
            job->work(job->cancellation.get_token());
            job->promise.set_value();
        } catch (...) {
            job->promise.set_exception(std::current_exception());
        }
        ready_.notify_all();
    }
}
void JobSystem::shutdown() {
    std::lock_guard shutdown_lock(shutdown_mutex_);
    {
        std::lock_guard lock(mutex_);
        stopping_ = true;
    }
    ready_.notify_all();
    for (auto &worker : workers_)
        if (worker.joinable())
            worker.join();
}
std::size_t JobSystem::pending() const {
    std::lock_guard lock(mutex_);
    return queue_.size();
}
} // namespace voxelmc
