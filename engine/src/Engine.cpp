#include <Engine/Engine.hpp>
#include <Engine/Window.hpp>

#include <SDL3/SDL.h>
#include <iostream>

namespace engine {
    void Engine::run() {
        if (!SDL_Init(SDL_INIT_VIDEO)) {
            std::cerr << "SDL could not initialize! SDL_Error: " << SDL_GetError() << '\n';
            SDL_Quit();
            return;
        }

        Window window;
        window.show();

        SDL_Quit();
    }
}
