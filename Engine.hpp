#ifndef ENGINE_HPP
#define ENGINE_HPP

/**
 * @file Engine.hpp
 * @brief Pacman project: declares the game engine and state interface.
 * @author Pacman project contributors
 * @date 2026
 */

#include "Map.hpp"
#include "Pacman.hpp"
#include "GameState.hpp"
#include "Ghost.hpp"
#include <memory>
#include <vector>

/**
 * @brief Owns and updates the state of a Pacman game.
 *
 * The engine coordinates the maze, player, ghosts, collisions, and win state.
 * It is non-copyable because it owns polymorphic ghost instances.
 */
class Engine {
private:
    Map map;
    Pacman pacman;
    std::vector<std::unique_ptr<Ghost>> ghosts;
    GameState currentState;

public:
    /** @brief Creates an engine in the menu state. */
    Engine();

    /** @brief Copying an engine is disabled because it owns ghost instances. */
    Engine(const Engine& other) = delete;

    /** @brief Copy assignment is disabled because the engine owns ghost instances. */
    Engine& operator=(const Engine& other) = delete;

    /** @brief Releases the engine's owned resources. */
    ~Engine() = default;

    /** @brief Resets the maze, player, ghosts, score, and game state. */
    void init();

    /** @brief Advances the player and ghosts by one game tick. */
    void update();

    /**
     * @brief Sets Pacman's movement direction.
     * @param dir The direction to use on subsequent game ticks.
     */
    void setDirection(Direction dir);

    /** @brief Returns the current game lifecycle state. */
    GameState getState() const;

    /** @brief Returns the current maze without allowing it to be modified. */
    const Map& getMap() const { return map; }

    /** @brief Returns Pacman's current state without allowing modification. */
    const Pacman& getPacman() const { return pacman; }

    /** @brief Returns the owned ghosts without allowing container modification. */
    const std::vector<std::unique_ptr<Ghost>>& getGhosts() const { return ghosts; }
};

#endif