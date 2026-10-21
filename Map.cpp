#include "Map.hpp"

Map::Map() : width(19), height(21) {
    loadDefaultMap();
}

void Map::loadDefaultMap() {
    // # = Perete, . = Punct (pellet), ' ' = Cale liberă
    grid = {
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
    height = grid.size();
    width = grid[0].size();
}

bool Map::isWall(const Position& pos) const {
    if (pos.y < 0 || pos.y >= height || pos.x < 0 || pos.x >= width) {
        return true;
    }
    return grid[pos.y][pos.x] == '#';
}

bool Map::isPellet(const Position& pos) const {
    if (pos.y < 0 || pos.y >= height || pos.x < 0 || pos.x >= width) {
        return false;
    }
    return grid[pos.y][pos.x] == '.';
}

void Map::consumePellet(const Position& pos) {
    if (isPellet(pos)) {
        grid[pos.y][pos.x] = ' ';
    }
}