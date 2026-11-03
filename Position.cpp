#include "Position.hpp"

// Constructor implicit
Position::Position() : x(0), y(0) {}

// Constructor cu parametri
Position::Position(int _x, int _y) : x(_x), y(_y) {}

// Constructor de copiere
Position::Position(const Position& other) : x(other.x), y(other.y) {}

// Operator de atribuire
Position& Position::operator=(const Position& other) {
    if (this != &other) {
        x = other.x;
        y = other.y;
    }
    return *this;
}

// Operatori de comparare
bool Position::operator==(const Position& other) const {
    return x == other.x && y == other.y;
}

bool Position::operator!=(const Position& other) const {
    return !(*this == other);
}

// Operatori de intrare/ieșire
std::istream& operator>>(std::istream& in, Position& position) {
    in >> position.x >> position.y;
    return in;
}

std::ostream& operator<<(std::ostream& out, const Position& position) {
    out << "(" << position.x << ", " << position.y << ")";
    return out;
}