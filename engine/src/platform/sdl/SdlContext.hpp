#ifndef CITY_INTERNAL_SDL_CONTEXT_HPP
#define CITY_INTERNAL_SDL_CONTEXT_HPP

namespace engine::platform {
    // One active context per application, created and destroyed on the main thread.
    // The context must outlive every window and other resource that uses SDL.
    class SdlContext {
    public:
        SdlContext();
        ~SdlContext();

        SdlContext(const SdlContext&) = delete;
        SdlContext& operator=(const SdlContext&) = delete;
        SdlContext(SdlContext&&) = delete;
        SdlContext& operator=(SdlContext&&) = delete;
    };
}

#endif
