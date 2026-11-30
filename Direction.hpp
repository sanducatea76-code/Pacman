#pragma once

/**
 * @file Direction.hpp
 * @brief Pacman project: defines movement directions for Pacman and ghosts.
 * @author Pacman project contributors
 * @date 2026
 */

/**
 * @brief A movement direction in the maze.
 */
enum class Direction {
    NONE,  ///< No movement direction is selected.
    UP,    ///< Move one cell up.
    DOWN,  ///< Move one cell down.
    LEFT,  ///< Move one cell left.
    RIGHT  ///< Move one cell right.
};