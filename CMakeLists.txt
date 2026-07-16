cmake_minimum_required(VERSION 3.10)

project(HappyGuppy)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

add_executable(HappyGuppy
    game/main.cpp
    game/board.cpp
)
