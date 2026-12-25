#include <engine/engine.hpp>

#include "platform/window.hpp"
#include "platform/sdl/sdl_context.hpp"

#include <chrono>
#include <exception>
#include <iostream>

namespace engine {
    bool run(const engine_config& engine_config) {
        try {
            // Le contexte est créé en premier pour être détruit en dernier.
            // La fenêtre est ainsi libérée avant l’arrêt de SDL, même en cas d’exception.
            const platform::sdl_context sdl {};

            const platform::window window {
                engine_config.title,
                {.width = engine_config.width, .height = engine_config.height}
            };

            // Cette horloge monotone est indépendante des changements de l’heure système.
            using clock = std::chrono::steady_clock;

            // La première mesure commence après la création de la fenêtre.
            auto previous_time {clock::now()};

            bool running {true};

            while (running) {
                // Mesure la durée entre les débuts de deux itérations consécutives.
                const auto current_time {clock::now()};
                [[maybe_unused]] const auto delta_time {current_time - previous_time};

                // Réutilise le même instant pour ne perdre aucun temps entre deux mesures.
                previous_time = current_time;

                running = window.poll_event() != platform::window_event::close_requested;
            }

            return true;
        } catch (const std::exception& exception) {
            std::cerr << exception.what() << '\n';
            return false;
        }
    }
}
