add_library(GhostLib STATIC Ghost.cpp)
target_include_directories(GhostLib PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}
)
target_link_libraries(GhostLib PositionLib MapLib)
