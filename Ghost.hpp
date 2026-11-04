#ifndef GHOST_HPP
#define GHOST_HPP

#include "Position.hpp"
#include "Direction.hpp"
#include "Map.hpp"
#include <string>
#include <iostream>
#include <memory>

class Ghost {
protected:
    Position position;
    Direction currentDirection;
    std::string name;  // Deja folosim std::string ✓

public:
    Ghost();
    Ghost(Position startPos, std::string ghostName);
    Ghost(const Ghost& other);
    Ghost(Ghost&& other) noexcept;  // Move constructor
    virtual ~Ghost() = default;

    Ghost& operator=(const Ghost& other);
    Ghost& operator=(Ghost&& other) noexcept;  // Move assignment
    bool operator==(const Ghost& other) const;
    bool operator!=(const Ghost& other) const;

    virtual void updateNextMove(const Position& pacmanPos, Direction pacmanDir, const Map& map) = 0;

    Position getPosition() const { return position; }
    void setPosition(const Position& pos) { position = pos; }
    std::string getName() const { return name; }
    Direction getDirection() const { return currentDirection; }
    void setDirection(Direction dir) { currentDirection = dir; }

    friend std::istream& operator>>(std::istream& in, Ghost& ghost);
    friend std::ostream& operator<<(std::ostream& out, const Ghost& ghost);
};

// Clase derivate
class BlinkyGhost : public Ghost {
public:
    BlinkyGhost();
    BlinkyGhost(Position startPos);
    BlinkyGhost(const BlinkyGhost& other);
    BlinkyGhost& operator=(const BlinkyGhost& other);
    void updateNextMove(const Position& pacmanPos, Direction pacmanDir, const Map& map) override;
};

class PinkyGhost : public Ghost {
public:
    PinkyGhost();
    PinkyGhost(Position startPos);
    PinkyGhost(const PinkyGhost& other);
    PinkyGhost& operator=(const PinkyGhost& other);
    void updateNextMove(const Position& pacmanPos, Direction pacmanDir, const Map& map) override;
};

class ClydeGhost : public Ghost {
public:
    ClydeGhost();
    ClydeGhost(Position startPos);
    ClydeGhost(const ClydeGhost& other);
    ClydeGhost& operator=(const ClydeGhost& other);
    void updateNextMove(const Position& pacmanPos, Direction pacmanDir, const Map& map) override;
};

#endif