#ifndef MAP_HPP
#define MAP_HPP

#include <string>
#include <vector>
#include "Position.hpp"
#include <iostream>
#include <algorithm>

const int MAX_MAP_WIDTH = 32;
const int MAX_MAP_HEIGHT = 32;

// Folosim vector în loc de array
using MapGrid = std::vector<std::string>;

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

class Map {
private:
    int width;
    int height;
    MapGrid grid;  // std::vector<std::string> în loc de array

public:
    Map();
    Map(const Map& other);
    Map& operator=(const Map& other);
    bool operator==(const Map& other) const;
    bool operator!=(const Map& other) const;
    ~Map() = default;

    void loadDefaultMap();
    bool isWall(const Position& pos) const;
    bool isPellet(const Position& pos) const;
    void consumePellet(const Position& pos);

    int getWidth() const { return width; }
    int getHeight() const { return height; }
    char GetSymbol(const Position& pos) const;
    bool IsLegalPosition(const Position& pos) const;

    // Folosim STL algorithms
    int countPellets() const;
    void clearPellets();

    friend std::istream& operator>>(std::istream& in, Map& map);
    friend std::ostream& operator<<(std::ostream& out, const Map& map);
};

#endif