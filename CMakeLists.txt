cmake_minimum_required(VERSION 4.5)
project(tetris)

set(CMAKE_CXX_STANDARD 20)

add_executable(tetris
        main.cpp
        "src/shapes.hpp"
        src/figure.cpp
        src/figure.hpp
        src/field.cpp
        src/field.hpp
        src/game.cpp
        src/game.hpp
        src/renderer.cpp
        src/renderer.hpp
        src/bestScore.hpp
        src/bestScore.cpp
)

find_package(raylib REQUIRED)
target_link_libraries(tetris PRIVATE raylib)