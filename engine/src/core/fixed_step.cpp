#include "fixed_step.hpp"

#include <chrono>
#include <cmath>
#include <stdexcept>

namespace engine::core {
    namespace {
        /// Convertit la fréquence de simulation en durée d’un pas fixe.
        [[nodiscard]] fixed_step::duration make_time_step(const int frequency) {
            // Valide la fréquence avant de diviser une seconde par sa valeur.
            if (frequency <= 0) {
                throw std::invalid_argument {"Simulation frequency must be positive"};
            }

            // La division en virgule flottante conserve les fractions de seconde.
            return std::chrono::seconds {1} / static_cast<double>(frequency);
        }
    }

    fixed_step::fixed_step(const int frequency, const int max_steps_per_iteration):
        time_step_ {make_time_step(frequency)},
        max_steps_per_iteration_ {max_steps_per_iteration} {
        // Une limite nulle ou négative empêcherait toute mise à jour.
        if (max_steps_per_iteration_ <= 0) {
            throw std::invalid_argument {"Maximum steps per iteration must be positive"};
        }
    }

    int fixed_step::advance(const duration elapsed_time) noexcept {
        accumulator_ += elapsed_time;

        // Consomme un pas complet par mise à jour, dans la limite de cette itération.
        int steps {0};
        while (accumulator_ >= time_step_ && steps < max_steps_per_iteration_) {
            accumulator_ -= time_step_;
            ++steps;
        }

        // Après une longue pause, abandonne le retard excédentaire et conserve
        // la fraction de pas pour la prochaine itération.
        if (accumulator_ >= time_step_) {
            accumulator_ = duration {std::fmod(accumulator_.count(), time_step_.count())};
        }

        return steps;
    }

    fixed_step::duration fixed_step::time_step() const noexcept {
        return time_step_;
    }
}
