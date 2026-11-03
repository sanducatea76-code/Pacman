#ifndef MAP_HPP
#define MAP_HPP

#include <string>
#include "Position.hpp"
#include <iostream>

const int MAX_MAP_WIDTH = 32;
const int MAX_MAP_HEIGHT = 32;

const std::string harta[21] = {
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
    std::string grid[MAX_MAP_HEIGHT];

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

    // ✅ Friend declarations ÎN INTERIORUL clasei, înainte de };
    friend std::istream& operator>>(std::istream& in, Map& map);
    friend std::ostream& operator<<(std::ostream& out, const Map& map);
};

#endif