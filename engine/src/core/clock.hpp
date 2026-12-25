#ifndef city_clock_hpp
#define city_clock_hpp

#include <chrono>

namespace engine::core {
    /// Mesure les durées avec une horloge monotone, indépendante de l’heure système.
    class clock {
    public:
        /// Renvoie la durée écoulée depuis le dernier appel à tick().
        /// Le premier appel mesure le temps écoulé depuis la création de l’objet.
        [[nodiscard]] std::chrono::steady_clock::duration tick() noexcept;

    private:
        std::chrono::steady_clock::time_point previous_time_ {
            std::chrono::steady_clock::now()
        };
    };
}

#endif
