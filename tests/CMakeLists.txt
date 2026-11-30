add_executable(pacman_data_tests DataTests.cpp)
target_link_libraries(pacman_data_tests PRIVATE
    PositionLib
    PacmanLib
    MapLib
    GhostLib
)

add_test(NAME pacman_data_tests COMMAND pacman_data_tests)
