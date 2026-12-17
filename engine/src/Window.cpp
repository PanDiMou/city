#include <Engine/Window.hpp>

#include <SDL3/SDL.h>
#include <iostream>

namespace engine {
    Window::Window() = default;

    bool Window::show() {
        SDL_Window* window = SDL_CreateWindow("City", 1280, 720, 0);

        if (window == nullptr) {
            std::cerr << "SDL_CreateWindow error: " << SDL_GetError() << '\n';
            return false;
        }

        bool running = true;

        while (running) {
            SDL_Event event;

            if (!SDL_WaitEvent(&event)) {
                std::cerr << "SDL_WaitEvent error: " << SDL_GetError() << '\n';
                SDL_DestroyWindow(window);
                return false;
            }

            if (event.type == SDL_EVENT_QUIT || event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
                running = false;
            }
        }

        SDL_DestroyWindow(window);
        return true;
    }
}
