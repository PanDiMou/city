#include "frame_pacer.hpp"

#include <stdexcept>
#include <thread>

namespace engine::core {
    namespace {
        using steady_clock = std::chrono::steady_clock;
        using duration = steady_clock::duration;

        /// Convertit la fréquence cible en durée entre deux itérations.
        [[nodiscard]] duration compute_frame_duration(const int target_frequency) {
            if (target_frequency <= 0) {
                throw std::invalid_argument {"Target frequency must be positive"};
            }

            // Convertit la seconde avant la division pour conserver les fractions de seconde.
            constexpr auto one_second {std::chrono::duration_cast<duration>(std::chrono::seconds {1})};
            const auto interval {one_second / target_frequency};

            if (interval == duration::zero()) {
                throw std::invalid_argument {"Target frequency exceeds clock resolution"};
            }

            return interval;
        }
    }

    frame_pacer::frame_pacer(const int target_frequency):
        frame_duration_ {compute_frame_duration(target_frequency)},
        next_deadline_ {steady_clock::now() + frame_duration_} {
    }

    void frame_pacer::reset() noexcept {
        next_deadline_ = steady_clock::now() + frame_duration_;
    }

    void frame_pacer::wait() {
        std::this_thread::sleep_until(next_deadline_);

        // Part de l’échéance prévue pour éviter de cumuler les retards de réveil.
        next_deadline_ += frame_duration_;

        // Après une longue pause, évite de rattraper les itérations manquées en rafale.
        const auto current_time {steady_clock::now()};
        if (next_deadline_ <= current_time) {
            next_deadline_ = current_time + frame_duration_;
        }
    }
}
