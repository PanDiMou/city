#include "SdlContext.hpp"

#include <SDL3/SDL.h>
#include <stdexcept>
#include <string>

namespace engine::platform {
    SdlContext::SdlContext() {
        try {
            if (!SDL_Init(SDL_INIT_VIDEO)) {
                throw std::runtime_error{
                    std::string{"SDL initialization failed: "} + SDL_GetError()
                };
            }
        } catch (...) {
            SDL_Quit();
            throw;
        }
    }

    SdlContext::~SdlContext() {
        SDL_Quit();
    }
}
