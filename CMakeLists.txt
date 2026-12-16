cmake_minimum_required(VERSION 4.2)
project(City)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(Engine STATIC
        engine/src/Engine.cpp
        engine/include/Engine/Engine.hpp
)
target_include_directories(Engine PUBLIC engine/include)

add_executable(City game/main.cpp)
target_link_libraries(City PRIVATE Engine)
