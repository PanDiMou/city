#include <cstdlib>
#include <Engine/Engine.hpp>

int main() {
    engine::Engine engine;

    if (engine.run()) {
        return EXIT_SUCCESS;
    }
    return EXIT_FAILURE;
}
