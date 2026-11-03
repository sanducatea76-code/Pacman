#include "Pacman.hpp"

// Constructor implicit
Pacman::Pacman()
    : position(1, 1), direction(Direction::NONE), lives(3), score(0) {
}

// Constructor cu parametri
Pacman::Pacman(const Position& _position, Direction _dir, int _lives, int _score)
    : position(_position), direction(_dir), lives(_lives), score(_score) {
}

// Constructor de copiere
Pacman::Pacman(const Pacman& other)
    : position(other.position),
    direction(other.direction),
    lives(other.lives),
    score(other.score) {
}

// Operator de atribuire
Pacman& Pacman::operator=(const Pacman& other) {
    if (this != &other) {
        position = other.position;
        direction = other.direction;
        lives = other.lives;
        score = other.score;
    }
    return *this;
}

// Operatori de comparare
bool Pacman::operator==(const Pacman& other) const {
    return position == other.position &&
        lives == other.lives &&
        score == other.score;
}

bool Pacman::operator!=(const Pacman& other) const {
    return !(*this == other);
}

// Operatori de intrare/ieșire
std::istream& operator>>(std::istream& in, Pacman& pacman) {
    in >> pacman.position >> pacman.lives >> pacman.score;
    int dir;
    in >> dir;
    pacman.direction = static_cast<Direction>(dir);
    return in;
}

std::ostream& operator<<(std::ostream& out, const Pacman& pacman) {
    out << "Pacman[Poziție: " << pacman.position
        << ", Vieți: " << pacman.lives
        << ", Scor: " << pacman.score << "]";
    return out;
}