#pragma once
#include <iostream>

struct Position {
    int x;
    int y;

    Position();
    Position(int _x, int _y);
    Position(const Position& other);

    Position& operator=(const Position& other);
    bool operator==(const Position& other) const;
    bool operator!=(const Position& other) const;
};

std::istream& operator>>(std::istream& in, Position& position);
std::ostream& operator<<(std::ostream& out, const Position& position);