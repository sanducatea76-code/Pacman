#ifndef MAP_HPP
#define MAP_HPP

/**
 * @file Map.hpp
 * @brief Pacman project: declares the maze grid and its operations.
 * @author Pacman project contributors
 * @date 2026
 */

#include <string>
#include <vector>
#include "Position.hpp"
#include <iostream>
#include <algorithm>

/** @brief Maximum supported maze width. */
constexpr int MAX_MAP_WIDTH = 32;
/** @brief Maximum supported maze height. */
constexpr int MAX_MAP_HEIGHT = 32;

/** @brief The row-based string representation used for a maze. */
using MapGrid = std::vector<std::string>;

/** @brief The built-in maze layout, including walls, pellets, and starting marker. */
const std::vector<std::string> harta = {
        "###################",
        "#........#........#",
        "#.##.###.#.###.##.#",
        "#.................#",
        "#.##.#.#####.#.##.#",
        "#....#...#...#....#",
        "####.### # ###.####",
        "   #.#       #.#   ",
        "####.# ##-## #.####",
        "    .  #   #  .    ",
        "####.# ##### #.####",
        "   #.#       #.#   ",
        "####.# ##### #.####",
        "#........#........#",
        "#.##.###.#.###.##.#",
        "#..#.....P.....#..#",
        "##.#.#.#####.#.#.##",
        "#....#...#...#....#",
        "#.######.#.######.#",
        "#.................#",
        "###################"
};

/**
 * @brief Stores the maze and provides operations on its cells.
 */
class Map {
private:
    int width;
    int height;
    MapGrid grid;

public:
    /** @brief Creates and loads the default maze. */
    Map();

    /**
     * @brief Creates a copy of another maze.
     * @param other Maze to copy.
     */
    Map(const Map& other);

    /**
     * @brief Replaces this maze with a copy of another maze.
     * @param other Maze to assign.
     * @return A reference to this maze.
     */
    Map& operator=(const Map& other);

    /**
     * @brief Compares maze dimensions and cell contents.
     * @param other Maze to compare with.
     * @return True when dimensions and grid contents match.
     */
    bool operator==(const Map& other) const;

    /**
     * @brief Checks whether dimensions or cell contents differ.
     * @param other Maze to compare with.
     * @return True when the mazes differ.
     */
    bool operator!=(const Map& other) const;

    /** @brief Destroys the maze and its grid storage. */
    ~Map() = default;

    /** @brief Replaces the current maze with the built-in layout. */
    void loadDefaultMap();

    /**
     * @brief Checks whether a position contains a wall or is outside the maze.
     * @param pos Position to inspect.
     * @return True for walls and out-of-bounds positions.
     */
    bool isWall(const Position& pos) const;

    /**
     * @brief Checks whether a position contains a collectible pellet.
     * @param pos Position to inspect.
     * @return True when the position contains a pellet.
     */
    bool isPellet(const Position& pos) const;

    /**
     * @brief Removes a pellet at the given position, if present.
     * @param pos Position of the pellet to consume.
     */
    void consumePellet(const Position& pos);

    /** @brief Returns the maze width in cells. */
    int getWidth() const { return width; }

    /** @brief Returns the maze height in cells. */
    int getHeight() const { return height; }

    /**
     * @brief Returns the symbol at a position.
     * @param pos Position to inspect.
     * @return The cell symbol, or a space when outside the maze.
     */
    char GetSymbol(const Position& pos) const;

    /**
     * @brief Checks whether a position lies within the grid dimensions.
     * @param pos Position to inspect.
     * @return True when the position is inside the maze.
     */
    bool IsLegalPosition(const Position& pos) const;

    /** @brief Counts the pellets remaining in the maze. */
    int countPellets() const;

    /** @brief Replaces every remaining pellet with an empty cell. */
    void clearPellets();

    /**
     * @brief Reads newline-separated maze rows from a stream.
     * @param in Input stream.
     * @param map Maze to replace.
     * @return The input stream.
     */
    friend std::istream& operator>>(std::istream& in, Map& map);

    /**
     * @brief Writes dimensions and rows of the maze to a stream.
     * @param out Output stream.
     * @param map Maze to write.
     * @return The output stream.
     */
    friend std::ostream& operator<<(std::ostream& out, const Map& map);
};

#endif