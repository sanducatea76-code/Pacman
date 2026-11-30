#pragma once

/**
 * @file Pacman.hpp
 * @brief Pacman project: declares player state and stream operators.
 * @author Pacman project contributors
 * @date 2026
 */

#include "Position.hpp"
#include "Direction.hpp"
#include <iostream>

/**
 * @brief Stores Pacman's position, movement direction, lives, and score.
 */
struct Pacman {
    Position position; ///< Current maze position.
    Direction direction; ///< Direction used on the next game tick.
    int lives; ///< Remaining lives.
    int score; ///< Current score.

    /** @brief Creates Pacman at (1, 1), with three lives and zero score. */
    Pacman();

    /**
     * @brief Creates Pacman with the supplied state.
     * @param _position Initial position.
     * @param _dir Initial movement direction.
     * @param _lives Initial number of lives.
     * @param _score Initial score.
     */
    Pacman(const Position& _position, Direction _dir, int _lives, int _score);

    /**
     * @brief Creates a copy of another Pacman state.
     * @param other State to copy.
     */
    Pacman(const Pacman& other);

    /**
     * @brief Copies another Pacman state.
     * @param other State to assign.
     * @return A reference to this player.
     */
    Pacman& operator=(const Pacman& other);

    /**
     * @brief Compares position, lives, and score.
     * @param other Player to compare with.
     * @return True when the compared state fields match.
     */
    bool operator==(const Pacman& other) const;

    /**
     * @brief Checks whether position, lives, or score differs.
     * @param other Player to compare with.
     * @return True when the compared state fields differ.
     */
    bool operator!=(const Pacman& other) const;
};

/**
 * @brief Reads player state from a stream.
 * @param in Input stream.
 * @param pacman Player to update.
 * @return The input stream.
 */
std::istream& operator>>(std::istream& in, Pacman& pacman);

/**
 * @brief Writes a human-readable player state.
 * @param out Output stream.
 * @param pacman Player to write.
 * @return The output stream.
 */
std::ostream& operator<<(std::ostream& out, const Pacman& pacman);