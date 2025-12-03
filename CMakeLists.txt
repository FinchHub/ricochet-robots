cmake_minimum_required(VERSION 3.16)

project(Project02_RicochetRobots VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL2 REQUIRED)
include_directories(${SDL2_INCLUDE_DIRS})
include_directories(include)

add_executable(RicochetRobots
    main.cpp
    game.cpp
    board.cpp
)

target_link_libraries(RicochetRobots ${SDL2_LIBRARIES})

