cmake_minimum_required(VERSION 3.10)
project(Pacman)

set(CMAKE_CXX_COMPILER g++)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Adăugăm subdirectoarele pentru biblioteci
add_subdirectory(libs/Position)
add_subdirectory(libs/Pacman)
add_subdirectory(libs/Ghost)
add_subdirectory(libs/Map)

# Directorul pentru biblioteci externe (header-only)
include_directories(third_party)

# Sursele aplicației principale
set(SOURCES
    Main.cpp
    Engine.cpp
    Renderer.cpp
    Listener.cpp
)

set(HEADERS
    Engine.hpp
    Renderer.hpp
    Listener.hpp
    abstract_painter.hpp
    GameState.hpp
    Direction.hpp
)

# Creăm executabilul
add_executable(pacman ${SOURCES} ${HEADERS})

# Link-uim bibliotecile statice
target_link_libraries(pacman 
    PositionLib
    PacmanLib
    GhostLib
    MapLib
)

# Include directories pentru biblioteci
target_include_directories(pacman PRIVATE
    libs/Position
    libs/Pacman
    libs/Ghost
    libs/Map
)