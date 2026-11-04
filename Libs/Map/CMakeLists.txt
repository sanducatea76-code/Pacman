add_library(MapLib STATIC Map.cpp)
target_include_directories(MapLib PUBLIC 
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}
)
target_link_libraries(MapLib PositionLib)
