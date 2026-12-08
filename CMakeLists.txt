cmake_minimum_required(VERSION 4.5)
project(tetris)

set(CMAKE_CXX_STANDARD 20)

add_executable(tetris
        main.cpp
        "shapes.hpp"
        figure.cpp
        figure.hpp
        field.cpp
        field.hpp
        game.cpp
        game.hpp
        renderer.cpp
        renderer.hpp
)

find_package(raylib REQUIRED)
target_link_libraries(tetris PRIVATE raylib)