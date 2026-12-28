#include <engine/engine.hpp>

#include "core/clock.hpp"
#include "core/frame_pacer.hpp"
#include "platform/window.hpp"
#include "platform/sdl/sdl_context.hpp"

#include <chrono>
#include <exception>
#include <iostream>

namespace engine {
    namespace {
        /// Durée entre deux itérations, exprimée en secondes avec une partie fractionnaire.
        using delta_time = std::chrono::duration<double>;

        /// Nombre de mises à jour de la simulation par seconde, en hertz.
        constexpr int simulation_frequency {60};

        /// Durée simulée à chaque mise à jour, soit 1/60 de seconde.
        constexpr delta_time fixed_time_step {
            std::chrono::seconds {1} / static_cast<double>(simulation_frequency)
        };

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

        /// Fait avancer la simulation d’un pas de temps fixe.
        void update([[maybe_unused]] const delta_time time_step) { }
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

            // Temps réel accumulé en attente de simulation.
            delta_time accumulator {};

            while (running) {
                // Le premier appel mesure le temps écoulé depuis la création de l’horloge.
                const delta_time elapsed_time {clock.tick()};

                running = process_events(window);

                // En cas de fermeture, ignore la simulation et l’attente.
                if (running) {
                    // Ajoute le temps écoulé depuis la précédente mesure.
                    accumulator += elapsed_time;

                    // Exécute une mise à jour par pas complet de temps accumulé.
                    while (accumulator >= fixed_time_step) {
                        update(fixed_time_step);

                        // Conserve la fraction de pas restante pour le prochain tour de boucle.
                        accumulator -= fixed_time_step;
                    }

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
