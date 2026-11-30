#pragma once

/**
 * @file GameState.hpp
 * @brief Pacman project: defines the lifecycle states of a game.
 * @author Pacman project contributors
 * @date 2026
 */

/**
 * @brief The current lifecycle state of the game.
 */
enum class GameState {
    MENU,      ///< The game has not started yet.
    PLAYING,   ///< The game is in progress.
    GAME_OVER, ///< Pacman has collided with a ghost.
    VICTORY    ///< All pellets have been collected.
};