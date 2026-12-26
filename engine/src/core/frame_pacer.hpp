#ifndef city_frame_pacer_hpp
#define city_frame_pacer_hpp

#include <chrono>

namespace engine::core {
    /// Régule la fréquence de la boucle moteur à l’aide d’une horloge monotone.
    class frame_pacer {
    public:
        /// Fixe la fréquence cible en hertz et programme la première échéance.
        /// Lève std::invalid_argument si la fréquence est inférieure à 1 Hz
        /// ou si l’intervalle demandé est trop court pour la résolution de l’horloge.
        explicit frame_pacer(int target_frequency);

        /// Repart de l’instant présent pour exclure le temps d’initialisation.
        void reset() noexcept;

        /// Attend la prochaine échéance, puis programme la suivante.
        /// Si l’échéance est déjà passée, poursuit l’exécution sans attendre.
        void wait();

    private:
        /// Durée cible entre les débuts de deux itérations consécutives.
        const std::chrono::steady_clock::duration frame_duration_;

        /// Instant prévu pour le début de la prochaine itération.
        std::chrono::steady_clock::time_point next_deadline_;
    };
}

#endif
