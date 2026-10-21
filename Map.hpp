#ifndef MAP_HPP
#define MAP_HPP

#include <vector>
#include <string>
#include "Position.hpp"

class Map {
private:
    int width;
    int height;
    std::vector<std::string> grid;

public:
    Map();
    ~Map() = default;

    void loadDefaultMap();
    bool isWall(const Position& pos) const;
    bool isPellet(const Position& pos) const;
    void consumePellet(const Position& pos);

    int getWidth() const { return width; }
    int getHeight() const { return height; }
    const std::vector<std::string>& getGrid() const { return grid; }
};

