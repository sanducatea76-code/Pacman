#pragma once
#include "Position.hpp"
#include "Direction.hpp"
#include <iostream>

struct Pacman {
    Position position;
    Direction direction;
    int lives;
    int score;

    // Constructor implicit
    Pacman();

    // Constructor cu parametri
    Pacman(const Position& _position, Direction _dir, int _lives, int _score);

    // Constructor de copiere
    Pacman(const Pacman& other);

    // Operator de atribuire
    Pacman& operator=(const Pacman& other);

    // Operatori de comparare
    bool operator==(const Pacman& other) const;
    bool operator!=(const Pacman& other) const;
};

// Operatori de intrare/ieșire
std::istream& operator>>(std::istream& in, Pacman& pacman);
std::ostream& operator<<(std::ostream& out, const Pacman& pacman);