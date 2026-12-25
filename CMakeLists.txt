cmake_minimum_required(VERSION 4.2)
# Le moteur et le jeu utilisent C++.
# La compilation de SDL3 nécessite aussi le C.
project(city LANGUAGES C CXX)

# Pour désactiver la détection des erreurs mémoire, passez -DCITY_ENABLE_ASAN=OFF à CMake.
option(CITY_ENABLE_ASAN "Activer AddressSanitizer en Debug avec GCC ou Clang" ON)

include(FetchContent)

# La balise fixe la version de SDL3.
# Le clonage superficiel limite le téléchargement.
FetchContent_Declare(
        SDL3
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG release-3.4.22
        GIT_SHALLOW TRUE
)

# Intègre SDL3 à la compilation et rend la cible SDL3::SDL3 disponible.
FetchContent_MakeAvailable(SDL3)

# Désactive les extensions C++ pour les cibles créées après SDL3.
set(CMAKE_CXX_EXTENSIONS OFF)
# Cette cible INTERFACE partage les options de compilation et de liaison sans produire de binaire.
add_library(city_options INTERFACE)

# Les avertissements dépendent de la syntaxe du compilateur.
# clang-cl utilise celle de MSVC.
if(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
    target_compile_options(city_options INTERFACE /W4)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "^(GNU|Clang|AppleClang)$")
    target_compile_options(city_options INTERFACE -Wall -Wextra -Wpedantic)

    # En Debug, AddressSanitizer intervient à la compilation et à l’édition des liens.
    # Conserver le pointeur de cadre facilite la lecture des traces d’appels.
    if(CITY_ENABLE_ASAN)
        target_compile_options(city_options INTERFACE
                $<$<CONFIG:Debug>:-fsanitize=address>
                $<$<CONFIG:Debug>:-fno-omit-frame-pointer>
        )
        target_link_options(city_options INTERFACE $<$<CONFIG:Debug>:-fsanitize=address>)
    endif()
endif()

# Le moteur est une bibliothèque statique.
# Son interface publique se trouve dans engine/include.
add_library(engine STATIC
        engine/src/engine.cpp
        engine/src/core/clock.hpp
        engine/src/core/clock.cpp
        engine/include/engine/engine.hpp
        engine/src/platform/window.hpp
        engine/src/platform/window.cpp
        engine/src/platform/sdl/sdl_context.hpp
        engine/src/platform/sdl/sdl_context.cpp
)
# PUBLIC transmet aux utilisateurs du moteur le minimum requis (C++20) et le chemin des en-têtes.
target_compile_features(engine PUBLIC cxx_std_20)
target_include_directories(engine PUBLIC engine/include)
# PRIVATE garde les options du moteur et les en-têtes de SDL3 hors de son interface publique.
target_link_libraries(engine PRIVATE city_options SDL3::SDL3)

# Le jeu utilise le moteur et choisit explicitement les mêmes options de compilation.
add_executable(city game/main.cpp)
target_link_libraries(city PRIVATE engine city_options)
