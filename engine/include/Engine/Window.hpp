#ifndef CITY_WINDOW_HPP
#define CITY_WINDOW_HPP

#include <memory>

namespace engine {
    struct WindowSize {
        int width{};
        int height{};
    };

    enum class WindowEvent {
        Other,
        CloseRequested
    };

    // Create, use and destroy on the main thread, while the platform context is alive.
    class Window {
    public:
        // title must be a non-null, null-terminated string; dimensions must be positive.
        Window(const char* title, WindowSize size);
        ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;
        Window(Window&&) = delete;
        Window& operator=(Window&&) = delete;

        [[nodiscard]] WindowEvent waitEvent() const;

    private:
        struct Impl;
        std::unique_ptr<Impl> impl_;
    };
}

#endif
