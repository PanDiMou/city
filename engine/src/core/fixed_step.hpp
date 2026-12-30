#ifndef city_fixed_step_hpp
#define city_fixed_step_hpp

#include <chrono>

namespace engine::core {
    /// Détermine le nombre de mises à jour à pas fixe à effectuer à chaque
    /// itération du moteur, indépendamment de la fréquence de sa boucle.
    class fixed_step {
    public:
        /// Durée exprimée en secondes avec une partie fractionnaire.
        using duration = std::chrono::duration<double>;

        /// Fixe la fréquence de simulation en hertz et la limite de rattrapage.
        /// Les deux paramètres doivent être strictement positifs.
        fixed_step(int frequency, int max_steps_per_iteration);

        /// Accumule le temps écoulé et renvoie le nombre de mises à jour à effectuer.
        /// Abandonne les pas complets qui dépassent la limite de rattrapage
        /// et conserve la fraction de pas restante pour la prochaine itération.
        [[nodiscard]] int advance(duration elapsed_time) noexcept;

        /// Renvoie la durée simulée par une mise à jour.
        [[nodiscard]] duration time_step() const noexcept;

    private:
        /// Durée constante d’un pas de simulation.
        const duration time_step_;

        /// Temps accumulé en attente de simulation.
        duration accumulator_ {};

        /// Nombre maximal de mises à jour par itération du moteur.
        const int max_steps_per_iteration_;
    };
}

#endif
