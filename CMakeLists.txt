cmake_minimum_required(VERSION 3.10)
project(Pacman)

set(CMAKE_CXX_COMPILER g++)
set(CMAKE_CXX_STANDARD 17)  # C++17 pentru smart pointers mai bune
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES
    Main.cpp
    Engine.cpp
    Map.cpp
    Ghost.cpp
    Listener.cpp
    Pacman.cpp
    Position.cpp
    Renderer.cpp
)

set(HEADERS
    Direction.hpp
    Engine.hpp
    Map.hpp
    GameState.hpp
    Ghost.hpp
    Listener.hpp
    Pacman.hpp
    Position.hpp
    Renderer.hpp
    abstract_painter.hpp
)

add_executable(pacman ${SOURCES} ${HEADERS})

# Link pentru Windows API
if(WIN32)
    target_link_libraries(pacman)
endif()