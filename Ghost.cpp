#include "Ghost.hpp"
#include <cmath>
#include <cstdlib>
#include <ctime>

// ========== CLASA DE BAZĂ GHOST ==========

Ghost::Ghost()
    : position(0, 0), currentDirection(Direction::NONE), name("Unknown") {
}

Ghost::Ghost(Position startPos, std::string ghostName)
    : position(startPos), currentDirection(Direction::UP), name(ghostName) {
}

Ghost::Ghost(const Ghost& other)
    : position(other.position),
    currentDirection(other.currentDirection),
    name(other.name) {
}

Ghost& Ghost::operator=(const Ghost& other) {
    if (this != &other) {
        position = other.position;
        currentDirection = other.currentDirection;
        name = other.name;
    }
    return *this;
}

bool Ghost::operator==(const Ghost& other) const {
    return position == other.position &&
        currentDirection == other.currentDirection &&
        name == other.name;
}

bool Ghost::operator!=(const Ghost& other) const {
    return !(*this == other);
}

std::istream& operator>>(std::istream& in, Ghost& ghost) {
    in >> ghost.position >> ghost.name;
    int dir;
    in >> dir;
    ghost.currentDirection = static_cast<Direction>(dir);
    return in;
}

std::ostream& operator<<(std::ostream& out, const Ghost& ghost) {
    out << "Fantoma[" << ghost.name
        << " la " << ghost.position << "]";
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
        {position.x, position.y - 1},
        {position.x, position.y + 1},
        {position.x - 1, position.y},
        {position.x + 1, position.y}
    };

    for (int i = 0; i < 4; i++) {
        if (!map.isWall(candidates[i])) {
            int dist = abs(candidates[i].x - pacmanPos.x) + abs(candidates[i].y - pacmanPos.y);
            if (dist < minDistance) {
                minDistance = dist;
                bestPos = candidates[i];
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

    for (int i = 0; i < 4; i++) {
        if (!map.isWall(candidates[i])) {
            int dist = abs(candidates[i].x - target.x) + abs(candidates[i].y - target.y);
            if (dist < minDistance) {
                minDistance = dist;
                bestPos = candidates[i];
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
    srand(time(nullptr));

    Position candidates[] = {
        {position.x, position.y - 1},
        {position.x, position.y + 1},
        {position.x - 1, position.y},
        {position.x + 1, position.y}
    };

    Position validMoves[4];
    int count = 0;

    for (int i = 0; i < 4; i++) {
        if (!map.isWall(candidates[i])) {
            validMoves[count++] = candidates[i];
        }
    }

    if (count > 0) {
        int idx = rand() % count;
        position = validMoves[idx];
    }
}