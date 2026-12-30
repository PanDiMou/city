cmake_minimum_required(VERSION 4.2)
# Le jeu et le moteur utilisent C++.
# SDL3 nécessite aussi un compilateur C.
project(city LANGUAGES C CXX)

# Pour désactiver AddressSanitizer en Debug, passez -DCITY_ENABLE_ASAN=OFF à CMake.
option(CITY_ENABLE_ASAN "Activer AddressSanitizer en Debug avec GCC ou Clang" ON)

include(FetchContent)

# La balise fixe la version de SDL3.
# Le clonage superficiel réduit le volume téléchargé.
FetchContent_Declare(
        SDL3
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG release-3.4.22
        GIT_SHALLOW TRUE
)

# Ajoute SDL3 au projet et rend la cible SDL3::SDL3 disponible.
FetchContent_MakeAvailable(SDL3)

# Désactive les extensions du compilateur pour les cibles C++ définies après SDL3.
set(CMAKE_CXX_EXTENSIONS OFF)
# city_options partage les options de compilation et de liaison sans produire de binaire.
add_library(city_options INTERFACE)

# Le choix des avertissements dépend de la syntaxe du compilateur. clang-cl utilise celle de MSVC.
if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
    target_compile_options(city_options INTERFACE /W4)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "^(GNU|Clang|AppleClang)$")
    target_compile_options(city_options INTERFACE -Wall -Wextra -Wpedantic)

    # En Debug, active AddressSanitizer à la compilation et à la liaison.
    # Conserve le pointeur de trame pour faciliter la lecture des traces d’appels.
    if(CITY_ENABLE_ASAN)
        target_compile_options(city_options INTERFACE
                $<$<CONFIG:Debug>:-fsanitize=address>
                $<$<CONFIG:Debug>:-fno-omit-frame-pointer>
        )
        target_link_options(city_options INTERFACE $<$<CONFIG:Debug>:-fsanitize=address>)
    endif()
endif()

# Le moteur est lié au jeu sous forme de bibliothèque statique.
add_library(engine STATIC
        # La boucle principale coordonne le traitement des événements et la gestion du temps.
        engine/src/engine.cpp
        # clock mesure le temps écoulé entre deux itérations.
        engine/src/core/clock.hpp
        engine/src/core/clock.cpp
        # fixed_step calcule le nombre de mises à jour de la simulation.
        engine/src/core/fixed_step.hpp
        engine/src/core/fixed_step.cpp
        # frame_pacer régule la boucle à la fréquence demandée par le jeu.
        engine/src/core/frame_pacer.hpp
        engine/src/core/frame_pacer.cpp
        # Interface publique du moteur, indépendante de SDL3.
        engine/include/engine/engine.hpp
        # Gestion interne de la fenêtre, des événements et du cycle de vie de SDL3.
        engine/src/platform/window.hpp
        engine/src/platform/window.cpp
        engine/src/platform/sdl/sdl_context.hpp
        engine/src/platform/sdl/sdl_context.cpp
)
# Les cibles qui utilisent le moteur héritent de C++20 et du chemin des en-têtes publics.
target_compile_features(engine PUBLIC cxx_std_20)
target_include_directories(engine PUBLIC engine/include)
# Les options du moteur et les en-têtes de SDL3 restent privés.
target_link_libraries(engine PRIVATE city_options SDL3::SDL3)

# Le jeu utilise le moteur et applique les options communes via city_options.
add_executable(city game/main.cpp)
target_link_libraries(city PRIVATE engine city_options)
