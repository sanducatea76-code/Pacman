#pragma once

/**
 * @file Position.hpp
 * @brief Pacman project: declares a two-dimensional integer coordinate.
 * @author Pacman project contributors
 * @date 2026
 */

#include <iostream>

/**
 * @brief Stores a coordinate in the maze or a rendered image.
 */
struct Position {
    int x; ///< Horizontal coordinate.
    int y; ///< Vertical coordinate.

    /** @brief Creates a position at the origin (0, 0). */
    Position();

    /**
     * @brief Creates a position at the specified coordinates.
     * @param _x Horizontal coordinate.
     * @param _y Vertical coordinate.
     */
    Position(int _x, int _y);

    /**
     * @brief Creates a copy of another position.
     * @param other Position to copy.
     */
    Position(const Position& other);

    /**
     * @brief Copies coordinates from another position.
     * @param other Position to assign.
     * @return A reference to this position.
     */
    Position& operator=(const Position& other);

    /**
     * @brief Compares both coordinates.
     * @param other Position to compare with.
     * @return True when both coordinates are equal.
     */
    bool operator==(const Position& other) const;

    /**
     * @brief Checks whether either coordinate differs.
     * @param other Position to compare with.
     * @return True when the positions are different.
     */
    bool operator!=(const Position& other) const;
};

/**
 * @brief Reads horizontal and vertical coordinates from a stream.
 * @param in Input stream.
 * @param position Position to update.
 * @return The input stream.
 */
std::istream& operator>>(std::istream& in, Position& position);

/**
 * @brief Writes a position as `(x, y)`.
 * @param out Output stream.
 * @param position Position to write.
 * @return The output stream.
 */
std::ostream& operator<<(std::ostream& out, const Position& position);