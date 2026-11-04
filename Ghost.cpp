#include "Ghost.hpp"
#include <cmath>
#include <algorithm>
#include <vector>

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

Ghost::Ghost(Ghost&& other) noexcept
    : position(other.position),
    currentDirection(other.currentDirection),
    name(std::move(other.name)) {
}

Ghost& Ghost::operator=(const Ghost& other) {
    if (this != &other) {
        position = other.position;
        currentDirection = other.currentDirection;
        name = other.name;
    }
    return *this;
}

Ghost& Ghost::operator=(Ghost&& other) noexcept {
    if (this != &other) {
        position = other.position;
        currentDirection = other.currentDirection;
        name = std::move(other.name);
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

// Funcție helper pentru calculul distanței
static int calculateDistance(const Position& a, const Position& b) {
    return std::abs(a.x - b.x) + std::abs(a.y - b.y);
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
    // Folosim vector pentru candidate moves
    std::vector<Position> candidates = {
        {position.x, position.y - 1},  // UP
        {position.x, position.y + 1},  // DOWN
        {position.x - 1, position.y},  // LEFT
        {position.x + 1, position.y}   // RIGHT
    };

    // Filtrăm mutările valide (fără pereți)
    std::vector<Position> validMoves;
    std::copy_if(candidates.begin(), candidates.end(),
        std::back_inserter(validMoves),
        [&map](const Position& pos) {
            return !map.isWall(pos);
        });

    if (!validMoves.empty()) {
        // Găsim mutarea care minimizează distanța față de Pacman
        auto bestMove = std::min_element(validMoves.begin(), validMoves.end(),
            [&pacmanPos](const Position& a, const Position& b) {
                return calculateDistance(a, pacmanPos) < calculateDistance(b, pacmanPos);
            });

        position = *bestMove;
    }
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

    // Anticipăm poziția lui Pacman
    switch (pacmanDir) {
    case Direction::UP: target.y -= 2; break;
    case Direction::DOWN: target.y += 2; break;
    case Direction::LEFT: target.x -= 2; break;
    case Direction::RIGHT: target.x += 2; break;
    default: break;
    }

    std::vector<Position> candidates = {
        {position.x, position.y - 1},
        {position.x, position.y + 1},
        {position.x - 1, position.y},
        {position.x + 1, position.y}
    };

    std::vector<Position> validMoves;
    std::copy_if(candidates.begin(), candidates.end(),
        std::back_inserter(validMoves),
        [&map](const Position& pos) {
            return !map.isWall(pos);
        });

    if (!validMoves.empty()) {
        auto bestMove = std::min_element(validMoves.begin(), validMoves.end(),
            [&target](const Position& a, const Position& b) {
                return calculateDistance(a, target) < calculateDistance(b, target);
            });

        position = *bestMove;
    }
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
    std::vector<Position> candidates = {
        {position.x, position.y - 1},
        {position.x, position.y + 1},
        {position.x - 1, position.y},
        {position.x + 1, position.y}
    };

    std::vector<Position> validMoves;
    std::copy_if(candidates.begin(), candidates.end(),
        std::back_inserter(validMoves),
        [&map](const Position& pos) {
            return !map.isWall(pos);
        });

    if (!validMoves.empty()) {
        // Mișcare aleatorie folosind STL
        std::random_shuffle(validMoves.begin(), validMoves.end());
        position = validMoves.front();
    }
}