#include "clock.hpp"

namespace engine::core {
    std::chrono::steady_clock::duration clock::tick() noexcept {
        const auto current_time {std::chrono::steady_clock::now()};
        const auto delta_time {current_time - previous_time_};

        // La fin de cet intervalle marque aussi le début du suivant.
        previous_time_ = current_time;

        return delta_time;
    }
}
