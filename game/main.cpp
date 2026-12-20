#include <engine/engine.hpp>

#include <cstdlib>

int main() {
    constexpr engine::engine_config engine_config {
        .title = "City",
        .width = 1280,
        .height = 720
    };

    // Le moteur signale le succès par true, le système par un code de sortie nul.
    return engine::run(engine_config) ? EXIT_SUCCESS : EXIT_FAILURE;
}
