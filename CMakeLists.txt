cmake_minimum_required(VERSION 3.16)
project(Project04 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find packages
find_package(SDL2 CONFIG REQUIRED)
find_package(sdl2-gfx CONFIG REQUIRED)
find_package(SDL2_ttf CONFIG REQUIRED)
find_package(SDL2_mixer CONFIG REQUIRED)

# Create executable
add_executable(
    project04
    main.cpp
    src/Connect4.cpp
    src/Engine.cpp
)

target_include_directories(project04 PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Link libraries
target_link_libraries(project04 PRIVATE
    SDL2::SDL2
    SDL2::SDL2_gfx
    SDL2_ttf::SDL2_ttf
    SDL2_mixer::SDL2_mixer
)

# Define SDL_MAIN_HANDLED for MinGW
target_compile_definitions(project04 PRIVATE SDL_MAIN_HANDLED)

# Copy DLLs
add_custom_command(TARGET project04 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different $<TARGET_RUNTIME_DLLS:project04> $<TARGET_FILE_DIR:project04>
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_CURRENT_SOURCE_DIR}/Ubuntu-Bold.ttf
        $<TARGET_FILE_DIR:project04>/Ubuntu-Bold.ttf
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_CURRENT_SOURCE_DIR}/move.wav
        $<TARGET_FILE_DIR:project04>/move.wav
    COMMAND_EXPAND_LISTS
)