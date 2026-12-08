cmake_minimum_required(VERSION 4.5)
project(tetris)

set(CMAKE_CXX_STANDARD 20)

add_executable(tetris
        main.cpp
        figure.cpp
        figure.hpp
        "shapes.hpp"
        field.cpp
        field.hpp
        game.cpp
        game.hpp
)
