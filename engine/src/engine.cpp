#include <engine/engine.hpp>

#include "platform/window.hpp"
#include "platform/sdl/sdl_context.hpp"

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

            bool running {true};

            while (running) {
                running = window.poll_event() != platform::window_event::close_requested;
            }

            return true;
        } catch (const std::exception& exception) {
            std::cerr << exception.what() << '\n';
            return false;
        }
    }
}
