#ifndef GHOST_HPP
#define GHOST_HPP

#include "Position.hpp"
#include "Direction.hpp"
#include "Map.hpp"
#include <string>

class Ghost {
protected:
    Position position;
    Direction currentDirection;
    std::string name;

public:
    Ghost(Position startPos, std::string ghostName)
        : position(startPos), currentDirection(Direction::UP), name(ghostName) {
    }

    virtual ~Ghost() = default;

    // Metodă virtuală pură pentru a defini comportamentul specific al fiecărei fantome
    virtual void updateNextMove(const Position& pacmanPos, Direction pacmanDir, const Map& map) = 0;

    Position getPosition() const { return position; }
    void setPosition(const Position& pos) { position = pos; }
    std::string getName() const { return name; }
};

// 1. Blinky - Urmărește direct poziția lui Pacman
class BlinkyGhost : public Ghost {
public:
    BlinkyGhost(Position startPos) : Ghost(startPos, "Blinky") {}
    void updateNextMove(const Position& pacmanPos, Direction pacmanDir, const Map& map) override;
};

// 2. Pinky - Anticipează mișcarea (țintește în fața lui Pacman)
class PinkyGhost : public Ghost {
public:
    PinkyGhost(Position startPos) : Ghost(startPos, "Pinky") {}
    void updateNextMove(const Position& pacmanPos, Direction pacmanDir, const Map& map) override;
};

// 3. Clyde - Se mișcă aleatoriu sau se retrage când e prea aproape
class ClydeGhost : public Ghost {
public:
    ClydeGhost(Position startPos) : Ghost(startPos, "Clyde") {}
    void updateNextMove(const Position& pacmanPos, Direction pacmanDir, const Map& map) override;
};

#endif // GHOST_HPP