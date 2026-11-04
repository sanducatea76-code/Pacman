add_library(PacmanLib STATIC Pacman.cpp)
target_include_directories(PacmanLib PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}
)
target_link_libraries(PacmanLib PositionLib)
