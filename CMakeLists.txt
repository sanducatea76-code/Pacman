cmake_minimum_required(VERSION 3.10)
project(Pacman)

set(CMAKE_CXX_COMPILER g++)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Adăugăm subdirectoarele pentru biblioteci
add_subdirectory(Libs/Position)
add_subdirectory(Libs/Pacman)
add_subdirectory(Libs/Ghost)
add_subdirectory(Libs/Map)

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

# Include directories - IMPORTANT: adăugăm și directorul root pentru Direction.hpp și GameState.hpp
target_include_directories(pacman PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    Libs/Position
    Libs/Pacman
    Libs/Ghost
    Libs/Map
)