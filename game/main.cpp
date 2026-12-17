#include <cstdlib>
#include <Engine/Engine.hpp>

int main() {
    if (engine::Engine engine{}; engine.run()) {
        return EXIT_SUCCESS;
    }
    return EXIT_FAILURE;
}
