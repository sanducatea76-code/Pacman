#include "Ghost.hpp"
#include <cmath>
#include <cstdlib>
#include <ctime>

// ========== CLASA DE BAZĂ GHOST ==========

// Constructor implicit
Ghost::Ghost()
    : position(0, 0), currentDirection(Direction::NONE), name("Unknown") {
}

// Constructor cu parametri
Ghost::Ghost(Position startPos, std::string ghostName)
    : position(startPos), currentDirection(Direction::UP), name(ghostName) {
}

// Constructor de copiere
Ghost::Ghost(const Ghost& other)
    : position(other.position),
    currentDirection(other.currentDirection),
    name(other.name) {
}

// Operator de atribuire
Ghost& Ghost::operator=(const Ghost& other) {
    if (this != &other) {
        position = other.position;
        currentDirection = other.currentDirection;
        name = other.name;
    }
    return *this;
}

// Operatori de comparare
bool Ghost::operator==(const Ghost& other) const {
    return position == other.position &&
        currentDirection == other.currentDirection &&
        name == other.name;
}

bool Ghost::operator!=(const Ghost& other) const {
    return !(*this == other);
}

// Operatori de intrare/ieșire
std::istream& operator>>(std::istream& in, Ghost& ghost) {
    in >> ghost.position >> ghost.name;
    int dir;
    in >> dir;
    ghost.currentDirection = static_cast<Direction>(dir);
    return in;
}

std::ostream& operator<<(std::ostream& out, const Ghost& ghost) {
    out << "Fantoma[" << ghost.getName()
        << " la " << ghost.getPosition() << "]";
    return out;
}

// ========== BLINKYGHOST ==========

BlinkyGhost::BlinkyGhost() : Ghost() {
    name = "Blinky";
}

BlinkyGhost::BlinkyGhost(Position startPos) : Ghost(startPos, "Blinky") {}

BlinkyGhost::BlinkyGhost(const BlinkyGhost& other) : Ghost(other) {}

BlinkyGhost& BlinkyGhost::operator=(const BlinkyGhost& other) {
    if (this != &other) {
        Ghost::operator=(other);
    }
    return *this;
}

void BlinkyGhost::updateNextMove(const Position& pacmanPos, Direction pacmanDir, const Map& map) {
    Position bestPos = position;
    int minDistance = 9999;

    Position candidates[] = {
        {position.x, position.y - 1}, // UP
        {position.x, position.y + 1}, // DOWN
        {position.x - 1, position.y}, // LEFT
        {position.x + 1, position.y}  // RIGHT
    };

    for (const auto& next : candidates) {
        if (!map.isWall(next)) {
            int dist = abs(next.x - pacmanPos.x) + abs(next.y - pacmanPos.y);
            if (dist < minDistance) {
                minDistance = dist;
                bestPos = next;
            }
        }
    }
    position = bestPos;
}

// ========== PINKYGHOST ==========

PinkyGhost::PinkyGhost() : Ghost() {
    name = "Pinky";
}

PinkyGhost::PinkyGhost(Position startPos) : Ghost(startPos, "Pinky") {}

PinkyGhost::PinkyGhost(const PinkyGhost& other) : Ghost(other) {}

PinkyGhost& PinkyGhost::operator=(const PinkyGhost& other) {
    if (this != &other) {
        Ghost::operator=(other);
    }
    return *this;
}

void PinkyGhost::updateNextMove(const Position& pacmanPos, Direction pacmanDir, const Map& map) {
    Position target = pacmanPos;

    // Anticipăm poziția lui Pacman (2 pătrățele în față)
    if (pacmanDir == Direction::UP) target.y -= 2;
    else if (pacmanDir == Direction::DOWN) target.y += 2;
    else if (pacmanDir == Direction::LEFT) target.x -= 2;
    else if (pacmanDir == Direction::RIGHT) target.x += 2;

    Position bestPos = position;
    int minDistance = 9999;

    Position candidates[] = {
        {position.x, position.y - 1},
        {position.x, position.y + 1},
        {position.x - 1, position.y},
        {position.x + 1, position.y}
    };

    for (const auto& next : candidates) {
        if (!map.isWall(next)) {
            int dist = abs(next.x - target.x) + abs(next.y - target.y);
            if (dist < minDistance) {
                minDistance = dist;
                bestPos = next;
            }
        }
    }
    position = bestPos;
}

// ========== CLYDEGHOST ==========

ClydeGhost::ClydeGhost() : Ghost() {
    name = "Clyde";
}

ClydeGhost::ClydeGhost(Position startPos) : Ghost(startPos, "Clyde") {}

ClydeGhost::ClydeGhost(const ClydeGhost& other) : Ghost(other) {}

ClydeGhost& ClydeGhost::operator=(const ClydeGhost& other) {
    if (this != &other) {
        Ghost::operator=(other);
    }
    return *this;
}

void ClydeGhost::updateNextMove(const Position& pacmanPos, Direction pacmanDir, const Map& map) {
    // Mișcare aleatorie simplă
    srand(time(nullptr));

    Position candidates[] = {
        {position.x, position.y - 1},
        {position.x, position.y + 1},
        {position.x - 1, position.y},
        {position.x + 1, position.y}
    };

    // Căutăm mutări valide
    Position validMoves[4];
    int count = 0;

    for (int i = 0; i < 4; i++) {
        if (!map.isWall(candidates[i])) {
            validMoves[count++] = candidates[i];
        }
    }

    // Alegem o mutare aleatorie din cele valide
    if (count > 0) {
        int idx = rand() % count;
        position = validMoves[idx];
    }
}