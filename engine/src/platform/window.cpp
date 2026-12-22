#include "window.hpp"

#include <SDL3/SDL.h>
#include <stdexcept>
#include <string>

namespace {
    /// Permet à std::unique_ptr de détruire la fenêtre avec SDL_DestroyWindow().
    struct window_deleter {
        /// Détruit la fenêtre lorsque le pointeur propriétaire la libère.
        void operator()(SDL_Window* const window) const noexcept {
            SDL_DestroyWindow(window);
        }
    };
}

namespace engine::platform {
    /// Possède la fenêtre SDL et conserve son identifiant jusqu’à sa destruction.
    class window::native_window {
    public:
        /// Crée la fenêtre SDL et vérifie que son identifiant est valide.
        native_window(const char* const title, const window_size size):
            handle_ {SDL_CreateWindow(title, size.width, size.height, 0)},
            id_ {handle_ ? SDL_GetWindowID(handle_.get()) : 0} {
            if (!handle_) {
                throw std::runtime_error {
                    std::string{"SDL_CreateWindow failed: "} + SDL_GetError()
                };
            }

            if (id_ == 0) {
                throw std::runtime_error {
                    std::string{"SDL_GetWindowID failed: "} + SDL_GetError()
                };
            }
        }

        /// Renvoie l’identifiant vérifié à la création de la fenêtre.
        [[nodiscard]] SDL_WindowID id() const noexcept {
            return id_;
        }

    private:
        // Ce pointeur libère la fenêtre même si le constructeur lève une exception après l’échec de SDL_GetWindowID().
        const std::unique_ptr<SDL_Window, window_deleter> handle_;
        const SDL_WindowID id_;
    };

    window::window(const char* const title, const window_size size) {
        if (title == nullptr) {
            throw std::invalid_argument{"Window title must not be null"};
        }

        if (size.width <= 0 || size.height <= 0) {
            throw std::invalid_argument{"Window dimensions must be positive"};
        }

        native_window_ = std::make_unique<const native_window>(title, size);
    }

    window::~window() = default;

    window_event window::wait_event() const {
        SDL_Event event {};

        if (!SDL_WaitEvent(&event)) {
            throw std::runtime_error {
                std::string{"SDL_WaitEvent failed: "} + SDL_GetError()
            };
        }

        // SDL_EVENT_QUIT concerne toute l’application.
        // L’identifiant sert à ignorer les demandes de fermeture destinées à une autre fenêtre.
        if (event.type == SDL_EVENT_QUIT
                || (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED && event.window.windowID == native_window_->id())) {
            return window_event::close_requested;
        }

        return window_event::ignored;
    }
}
