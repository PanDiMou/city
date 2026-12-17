#ifndef CITY_INTERNAL_SDL_CONTEXT_HPP
#define CITY_INTERNAL_SDL_CONTEXT_HPP

namespace engine::platform {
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
