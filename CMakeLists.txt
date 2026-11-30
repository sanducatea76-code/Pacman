cmake_minimum_required(VERSION 3.10)
project(Pacman)

set(CMAKE_CXX_COMPILER g++)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(CTest)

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
add_executable(pacman WIN32 ${SOURCES} ${HEADERS})
set_target_properties(pacman PROPERTIES
    OUTPUT_NAME "Pacman"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_SOURCE_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_SOURCE_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${CMAKE_SOURCE_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL "${CMAKE_SOURCE_DIR}"
)

# Link-uim bibliotecile statice
target_link_libraries(pacman 
    PositionLib
    PacmanLib
    GhostLib
    MapLib
    user32
    gdi32
)

# Include directories - IMPORTANT: adăugăm și directorul root pentru Direction.hpp și GameState.hpp
target_include_directories(pacman PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    Libs/Position
    Libs/Pacman
    Libs/Ghost
    Libs/Map
)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()