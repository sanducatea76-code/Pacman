#pragma once
#include <iostream>

struct Position {
    int x;
    int y;

    // Constructor implicit
    Position();

    // Constructor cu parametri
    Position(int _x, int _y);

    // Constructor de copiere
    Position(const Position& other);

    // Operator de atribuire
    Position& operator=(const Position& other);

    // Operatori de comparare
    bool operator==(const Position& other) const;
    bool operator!=(const Position& other) const;
};

// Operatori de intrare/ieșire
std::istream& operator>>(std::istream& in, Position& position);
std::ostream& operator<<(std::ostream& out, const Position& position);