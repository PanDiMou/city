#include <engine/engine.hpp>

#include <cstdlib>

int main() {
    constexpr engine::engine_config engine_config {
        .title = "City",
        .width = 1280,
        .height = 720,
        // City vise 30 itérations de la boucle moteur par seconde.
        .target_frequency = 30
    };

    // Le moteur signale le succès par true, le système par un code de sortie nul.
    return engine::run(engine_config) ? EXIT_SUCCESS : EXIT_FAILURE;
}
