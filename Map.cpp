#include "Map.hpp"
#include <algorithm>
#include <sstream>

Map::Map() : width(MAX_MAP_WIDTH), height(MAX_MAP_HEIGHT) {
    loadDefaultMap();
}

Map::Map(const Map& other)
    : width(other.width), height(other.height), grid(other.grid) {
}

Map& Map::operator=(const Map& other) {
    if (this != &other) {
        width = other.width;
        height = other.height;
        grid = other.grid;  // Copiere automată cu vector
    }
    return *this;
}

bool Map::operator==(const Map& other) const {
    return width == other.width &&
        height == other.height &&
        grid == other.grid;  // Comparare automată vector
}

bool Map::operator!=(const Map& other) const {
    return !(*this == other);
}

void Map::loadDefaultMap() {
    grid = harta;  // Copiere vector
    height = grid.size();
    width = grid.empty() ? 0 : grid[0].size();
}

bool Map::isWall(const Position& pos) const {
    if (!IsLegalPosition(pos)) {
        return true;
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
    return pos.y >= 0 && pos.y < height && pos.x >= 0 && pos.x < width;
}

char Map::GetSymbol(const Position& pos) const {
    if (!IsLegalPosition(pos)) {
        return ' ';
    }
    return grid[pos.y][pos.x];
}

// Funcție nouă: numără punctele folosind STL algorithms
int Map::countPellets() const {
    int count = 0;
    for (const auto& row : grid) {
        count += std::count(row.begin(), row.end(), '.');
    }
    return count;
}

// Funcție nouă: șterge toate punctele
void Map::clearPellets() {
    for (auto& row : grid) {
        std::replace(row.begin(), row.end(), '.', ' ');
    }
}

std::istream& operator>>(std::istream& in, Map& map) {
    map.grid.clear();
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) break;
        map.grid.push_back(line);
    }
    map.height = map.grid.size();
    map.width = map.grid.empty() ? 0 : map.grid[0].size();
    return in;
}

std::ostream& operator<<(std::ostream& out, const Map& map) {
    out << "Harta (" << map.width << "x" << map.height << "):\n";
    for (const auto& row : map.grid) {
        out << row << "\n";
    }
    return out;
}