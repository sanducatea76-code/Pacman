#include "Map.hpp"
#include <cstring>

// Constructor implicit
Map::Map() : width(MAX_MAP_WIDTH), height(MAX_MAP_HEIGHT) {
    loadDefaultMap();
}

// Constructor de copiere
Map::Map(const Map& other) : width(other.width), height(other.height) {
    for (int i = 0; i < MAX_MAP_HEIGHT; ++i) {
        grid[i] = other.grid[i];
    }
}

// Operator de atribuire
Map& Map::operator=(const Map& other) {
    if (this != &other) {
        width = other.width;
        height = other.height;
        for (int i = 0; i < MAX_MAP_HEIGHT; ++i) {
            grid[i] = other.grid[i];
        }
    }
    return *this;
}

// Operatori de comparare
bool Map::operator==(const Map& other) const {
    if (width != other.width || height != other.height) {
        return false;
    }
    for (int i = 0; i < height; ++i) {
        if (grid[i] != other.grid[i]) {
            return false;
        }
    }
    return true;
}

bool Map::operator!=(const Map& other) const {
    return !(*this == other);
}

// Operatori de intrare/ieșire
std::istream& operator>>(std::istream& in, Map& map) {
    in >> map.width >> map.height;
    for (int i = 0; i < map.height && i < MAX_MAP_HEIGHT; ++i) {
        in >> map.grid[i];
    }
    return in;
}

std::ostream& operator<<(std::ostream& out, const Map& map) {
    out << "Harta (" << map.width << "x" << map.height << "):\n";
    for (int i = 0; i < map.height; ++i) {
        out << map.grid[i] << "\n";
    }
    return out;
}

void Map::loadDefaultMap() {
    height = 21;
    width = grid[0].size();
    for (int i = 0; i != height; ++i) {
        grid[i] = harta[i];
    }
}

bool Map::isWall(const Position& pos) const {
    if (!IsLegalPosition(pos)) {
        return false;
    }
    return grid[pos.y][pos.x] == '#';
}

bool Map::isPellet(const Position& pos) const {
    if (!IsLegalPosition(pos)) {
        return false;
    }
    return grid[pos.y][pos.x] == '.';
}

void Map::consumePellet(const Position& pos) {
    if (isPellet(pos)) {
        grid[pos.y][pos.x] = ' ';
    }
}

bool Map::IsLegalPosition(const Position& pos) const {
    if (pos.y < 0 || pos.y >= height || pos.x < 0 || pos.x >= width) {
        return false;
    }
    return true;
}

char Map::GetSymbol(const Position& pos) const {
    return grid[pos.y][pos.x];
}