#include "Ghost.hpp"
#include <cmath>
#include <cstdlib>

// Funcție ajutătoare pentru calculul distanței Manhattan
static int getDistance(Position a, Position b) {
    return std::abs(a.x - b.x) + std::abs(a.y - b.y);
}

// Implementare Blinky (Direct Chase)
void BlinkyGhost::updateNextMove(const Position& pacmanPos, Direction pacmanDir, const Map& map) {
    // Alege direcția validă care reduce cel mai mult distanța față de Pacman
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
            int dist = getDistance(next, pacmanPos);
            if (dist < minDistance) {
                minDistance = dist;
                bestPos = next;
            }
        }
    }
    position = bestPos;
}

// Implementare Pinky (Ambush - 2 pătrățele în fața lui Pacman)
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

    for (const auto& next : candidates) {
        if (!map.isWall(next)) {
            int dist = getDistance(next, target);
            if (dist < minDistance) {
                minDistance = dist;
                bestPos = next;
            }
        }
    }
    position = bestPos;
}

// Implementare Clyde (Random / Shy)
void ClydeGhost::updateNextMove(const Position& pacmanPos, Direction pacmanDir, const Map& map) {
    std::vector<Position> validMoves;
    Position candidates[] = {
        {position.x, position.y - 1},
        {position.x, position.y + 1},
        {position.x - 1, position.y},
        {position.x + 1, position.y}
    };

    for (const auto& next : candidates) {
        if (!map.isWall(next)) {
            validMoves.push_back(next);
        }
    }

    if (!validMoves.empty()) {
        int idx = std::rand() % validMoves.size();
        position = validMoves[idx];
    }
}