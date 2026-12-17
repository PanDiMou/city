#include <Engine/Window.hpp>

#include <SDL3/SDL.h>
#include <stdexcept>
#include <string>

namespace {
    struct WindowDeleter {
        void operator()(SDL_Window* window) const noexcept {
            SDL_DestroyWindow(window);
        }
    };
}

namespace engine {
    struct Window::Impl {
        const std::unique_ptr<SDL_Window, WindowDeleter> window;

        Impl(const char* title, const int width, const int height)
            : window{SDL_CreateWindow(title, width, height, 0)} {
            if (!window) {
                throw std::runtime_error{
                    std::string{"SDL_CreateWindow failed: "} + SDL_GetError()
                };
            }
        }
    };

    Window::Window(const char* title, WindowSize size) {
        if (title == nullptr) {
            throw std::invalid_argument{"Window title must not be null"};
        }

        if (size.width <= 0 || size.height <= 0) {
            throw std::invalid_argument{"Window dimensions must be positive"};
        }

        impl_ = std::make_unique<Impl>(title, size.width, size.height);
    }

    Window::~Window() = default;

    WindowEvent Window::waitEvent() const {
        SDL_Event event{};

        if (!SDL_WaitEvent(&event)) {
            throw std::runtime_error{
                std::string{"SDL_WaitEvent failed: "} + SDL_GetError()
            };
        }

        if (event.type == SDL_EVENT_QUIT ||
            (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED &&
             event.window.windowID == SDL_GetWindowID(impl_->window.get()))) {
            return WindowEvent::CloseRequested;
        }

        return WindowEvent::Other;
    }

}
