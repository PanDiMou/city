#include <Engine/Engine.hpp>
#include <Engine/Window.hpp>

#include "platform/sdl/SdlContext.hpp"
#include <exception>
#include <iostream>

namespace engine {
    bool Engine::run() {
        try {
            const platform::SdlContext sdl{};

            constexpr char title[]{"City"};

            constexpr WindowSize size{
                .width = 1280,
                .height = 720,
            };

            const Window window{title, size};
            bool running{true};

            while (running) {
                const WindowEvent event{window.waitEvent()};
                running = event != WindowEvent::CloseRequested;
            }

            return true;
        } catch (const std::exception& error) {
            std::cerr << error.what() << '\n';
            return false;
        }
    }
}
