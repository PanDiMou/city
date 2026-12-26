#include <engine/engine.hpp>

#include "core/clock.hpp"
#include "core/frame_pacer.hpp"
#include "platform/window.hpp"
#include "platform/sdl/sdl_context.hpp"

#include <exception>
#include <iostream>

namespace engine {
    namespace {
        /// Traite les événements disponibles sans bloquer la boucle moteur.
        /// Renvoie true quand la file est vide, ou false dès qu’une fermeture est demandée.
        [[nodiscard]] bool process_events(const platform::window& window) {
            while (true) {
                switch (window.poll_event()) {
                    case platform::window_event::none:
                        return true;
                    case platform::window_event::close_requested:
                        return false;
                    case platform::window_event::ignored:
                        continue;
                }
            }
        }
    }

    bool run(const engine_config& engine_config) {
        try {
            // Valide la fréquence avant d’initialiser SDL.
            core::frame_pacer pacer {engine_config.target_frequency};

            // Le contexte SDL est créé avant la fenêtre.
            // La fenêtre est ainsi libérée avant l’arrêt de SDL, même en cas d’exception.
            const platform::sdl_context sdl {};

            const platform::window window {
                engine_config.title,
                {.width = engine_config.width, .height = engine_config.height}
            };

            // Le temps de création de la fenêtre ne compte pas dans la première itération.
            pacer.reset();
            core::clock clock {};
            bool running {true};

            while (running) {
                [[maybe_unused]] const auto delta_time {clock.tick()};

                running = process_events(window);

                // En cas de fermeture, quitte la boucle sans attendre la prochaine échéance.
                if (running) {
                    pacer.wait();
                }
            }

            return true;
        } catch (const std::exception& exception) {
            std::cerr << exception.what() << '\n';
            return false;
        }
    }
}
