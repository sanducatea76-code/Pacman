#ifndef GHOST_HPP
#define GHOST_HPP

#include "Position.hpp"
#include "Direction.hpp"
#include "Map.hpp"
#include <string>
#include <iostream>

class Ghost {
protected:
    Position position;
    Direction currentDirection;
    std::string name;

public:
    Ghost();
    Ghost(Position startPos, std::string ghostName);
    Ghost(const Ghost& other);

    Ghost& operator=(const Ghost& other);
    bool operator==(const Ghost& other) const;
    bool operator!=(const Ghost& other) const;

    virtual ~Ghost() = default;

    virtual void updateNextMove(const Position& pacmanPos, Direction pacmanDir, const Map& map) = 0;

    Position getPosition() const { return position; }
    void setPosition(const Position& pos) { position = pos; }
    std::string getName() const { return name; }
    Direction getDirection() const { return currentDirection; }
    void setDirection(Direction dir) { currentDirection = dir; }

    // ✅ Friend declarations ÎN INTERIORUL clasei
    friend std::istream& operator>>(std::istream& in, Ghost& ghost);
    friend std::ostream& operator<<(std::ostream& out, const Ghost& ghost);
};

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