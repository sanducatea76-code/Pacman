#pragma once

/**
 * @file Listener.hpp
 * @brief Pacman project: declares keyboard input translation.
 * @author Pacman project contributors
 * @date 2026
 */

#include "Direction.hpp"

/**
 * @brief Converts keyboard key codes into game movement directions.
 */
class Listener {
public:
    /**
     * @brief Translates a key code into a movement direction.
     * @param key A character key or a Windows arrow-key virtual code.
     * @return The matching direction, or Direction::NONE for other keys.
     */
    Direction handleKey(int key) const;
};