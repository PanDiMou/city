cmake_minimum_required(VERSION 4.2)
project(City)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
        SDL3
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG release-3.4.22
        GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(SDL3)

add_library(Engine STATIC
        engine/src/Engine.cpp
        engine/include/Engine/Engine.hpp
        engine/include/Engine/Window.hpp
        engine/src/Window.cpp
)
target_include_directories(Engine PUBLIC engine/include)

target_link_libraries(Engine PRIVATE SDL3::SDL3)

add_executable(City game/main.cpp)
target_link_libraries(City PRIVATE Engine)
