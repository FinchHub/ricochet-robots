cmake_minimum_required(VERSION 3.16)

project(Project02_RicochetRobots VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL2 REQUIRED)
find_package(SDL2_ttf REQUIRED)
include_directories(include)


add_executable(RicochetRobots
    main.cpp
    game.cpp
    board.cpp
)

target_link_libraries(RicochetRobots 
    SDL2::SDL2
    SDL2_ttf::SDL2_ttf
)

add_custom_command(
    TARGET RicochetRobots POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:RicochetRobots>/assets
)
