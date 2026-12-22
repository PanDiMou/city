#include "sdl_context.hpp"

#include <SDL3/SDL.h>
#include <stdexcept>
#include <string>

namespace engine::platform {
    sdl_context::sdl_context() {
        try {
            if (!SDL_Init(SDL_INIT_VIDEO)) {
                throw std::runtime_error {
                    std::string{"SDL initialization failed: "} + SDL_GetError()
                };
            }
        } catch (...) {
            // Si le constructeur échoue, le destructeur ne sera pas appelé.
            // Il faut donc arrêter SDL ici avant de propager l’exception.
            SDL_Quit();
            throw;
        }
    }

    sdl_context::~sdl_context() {
        SDL_Quit();
    }
}
