#pragma once

#include <algorithm>
#include <cstdint>
#include <functional>
#include <utility>
#include <vector>

namespace voxelmc {
// Owner-thread dispatcher. Dispatch snapshots tolerate subscribe/unsubscribe during a callback.
// New callbacks run on the next dispatch. IDs remain valid until explicitly removed.
template <typename Event> class EventBus {
  public:
    using Token = std::uint64_t;
    Token subscribe(std::function<void(const Event &)> callback) {
        const auto token = next_++;
        callbacks_.emplace_back(token, std::move(callback));
        return token;
    }
    void unsubscribe(Token token) {
        std::erase_if(callbacks_, [token](const auto &entry) { return entry.first == token; });
    }
    void dispatch(const Event &event) const {
        const auto snapshot = callbacks_;
        for (const auto &[token, callback] : snapshot) {
            (void)token;
            callback(event);
        }
    }

  private:
    Token next_{1};
    std::vector<std::pair<Token, std::function<void(const Event &)>>> callbacks_;
};
} // namespace voxelmc
