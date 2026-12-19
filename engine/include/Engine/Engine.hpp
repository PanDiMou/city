#ifndef CITY_ENGINE_HPP
#define CITY_ENGINE_HPP

namespace engine {
    class Engine {
    public:
        // Run on the main thread. Owns the platform context and window for the entire call.
        [[nodiscard]] bool run();
    };
}

#endif
