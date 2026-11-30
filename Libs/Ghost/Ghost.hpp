#ifndef GHOST_HPP
#define GHOST_HPP

/**
 * @file Ghost.hpp
 * @brief Pacman project: declares the ghost entity and AI variants.
 * @author Pacman project contributors
 * @date 2026
 */

#include "Position.hpp"
#include "Direction.hpp"
#include "Map.hpp"
#include <string>
#include <iostream>
#include <memory>

/**
 * @brief Abstract base class for a maze ghost.
 *
 * Stores common ghost state and requires derived types to select their next
 * position using the current player state and maze.
 */
class Ghost {
protected:
    Position position;
    Direction currentDirection;
    std::string name;

public:
    /** @brief Creates an unknown ghost at the origin with no direction. */
    Ghost();

    /**
     * @brief Creates a named ghost at a specified position.
     * @param startPos Initial position.
     * @param ghostName Display name.
     */
    Ghost(Position startPos, std::string ghostName);

    /**
     * @brief Copies the state of another ghost.
     * @param other Ghost to copy.
     */
    Ghost(const Ghost& other);

    /**
     * @brief Moves the state of another ghost.
     * @param other Ghost to move from.
     */
    Ghost(Ghost&& other) noexcept;

    /** @brief Destroys the ghost polymorphically. */
    virtual ~Ghost() = default;

    /**
     * @brief Copies another ghost's state.
     * @param other Ghost to assign.
     * @return A reference to this ghost.
     */
    Ghost& operator=(const Ghost& other);

    /**
     * @brief Moves another ghost's state.
     * @param other Ghost to move from.
     * @return A reference to this ghost.
     */
    Ghost& operator=(Ghost&& other) noexcept;

    /**
     * @brief Compares position, direction, and name.
     * @param other Ghost to compare with.
     * @return True when all stored fields match.
     */
    bool operator==(const Ghost& other) const;

    /**
     * @brief Checks whether stored ghost fields differ.
     * @param other Ghost to compare with.
     * @return True when at least one stored field differs.
     */
    bool operator!=(const Ghost& other) const;

    /**
     * @brief Calculates the next move for a derived ghost strategy.
     * @param pacmanPos Current player position.
     * @param pacmanDir Current player direction.
     * @param map Maze used to reject wall moves.
     */
    virtual void updateNextMove(const Position& pacmanPos, Direction pacmanDir, const Map& map) = 0;

    /** @brief Returns the current maze position. */
    Position getPosition() const { return position; }

    /** @brief Sets the current maze position. */
    void setPosition(const Position& pos) { position = pos; }

    /** @brief Returns the ghost's display name. */
    std::string getName() const { return name; }

    /** @brief Returns the ghost's current direction. */
    Direction getDirection() const { return currentDirection; }

    /** @brief Sets the ghost's current direction. */
    void setDirection(Direction dir) { currentDirection = dir; }

    /**
     * @brief Reads a ghost's state from a stream.
     * @param in Input stream.
     * @param ghost Ghost to update.
     * @return The input stream.
     */
    friend std::istream& operator>>(std::istream& in, Ghost& ghost);

    /**
     * @brief Writes a human-readable ghost state.
     * @param out Output stream.
     * @param ghost Ghost to write.
     * @return The output stream.
     */
    friend std::ostream& operator<<(std::ostream& out, const Ghost& ghost);
};

/**
 * @brief Ghost that pursues Pacman's current position.
 */
class BlinkyGhost : public Ghost {
public:
    /** @brief Creates Blinky at the origin. */
    BlinkyGhost();

    /** @brief Creates Blinky at the specified position. */
    BlinkyGhost(Position startPos);

    /** @brief Copies another Blinky ghost. */
    BlinkyGhost(const BlinkyGhost& other);

    /** @brief Assigns another Blinky ghost's state. */
    BlinkyGhost& operator=(const BlinkyGhost& other);

    /** @brief Chooses a legal adjacent cell closest to Pacman. */
    void updateNextMove(const Position& pacmanPos, Direction pacmanDir, const Map& map) override;
};

/**
 * @brief Ghost that targets a position ahead of Pacman's current direction.
 */
class PinkyGhost : public Ghost {
public:
    /** @brief Creates Pinky at the origin. */
    PinkyGhost();

    /** @brief Creates Pinky at the specified position. */
    PinkyGhost(Position startPos);

    /** @brief Copies another Pinky ghost. */
    PinkyGhost(const PinkyGhost& other);

    /** @brief Assigns another Pinky ghost's state. */
    PinkyGhost& operator=(const PinkyGhost& other);

    /** @brief Chooses a legal adjacent cell closest to its projected target. */
    void updateNextMove(const Position& pacmanPos, Direction pacmanDir, const Map& map) override;
};

/**
 * @brief Ghost that selects a random legal adjacent cell.
 */
class ClydeGhost : public Ghost {
public:
    /** @brief Creates Clyde at the origin. */
    ClydeGhost();

    /** @brief Creates Clyde at the specified position. */
    ClydeGhost(Position startPos);

    /** @brief Copies another Clyde ghost. */
    ClydeGhost(const ClydeGhost& other);

    /** @brief Assigns another Clyde ghost's state. */
    ClydeGhost& operator=(const ClydeGhost& other);

    /** @brief Moves to a randomly selected legal adjacent cell. */
    void updateNextMove(const Position& pacmanPos, Direction pacmanDir, const Map& map) override;
};

#endif