#include <Engine/Engine.hpp>
#include <Engine/Window.hpp>

#include <SDL3/SDL.h>
#include <iostream>

namespace engine {
    bool Engine::run() {
        bool isShow = false;

        if (!SDL_Init(SDL_INIT_VIDEO)) {
            std::cerr << "SDL could not initialize! SDL_Error: " << SDL_GetError() << '\n';
            SDL_Quit();
            return isShow;
        }

        Window window;
        isShow = window.show();

        SDL_Quit();
        return isShow;
    }
}
