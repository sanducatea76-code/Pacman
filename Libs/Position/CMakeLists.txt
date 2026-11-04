add_library(PositionLib STATIC Position.cpp)
target_include_directories(PositionLib PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}
)
