#ifndef GHOST_HPP
#define GHOST_HPP

#include "Position.hpp"
#include "Direction.hpp"
#include "Map.hpp"
#include <string>
#include <iostream>

// Clasa de bază Ghost
class Ghost {
protected:
    Position position;
    Direction currentDirection;
    std::string name;

public:
    // Constructor implicit
    Ghost();

    // Constructor cu parametri
    Ghost(Position startPos, std::string ghostName);

    // Constructor de copiere
    Ghost(const Ghost& other);

    // Operator de atribuire
    Ghost& operator=(const Ghost& other);

    // Operatori de comparare
    bool operator==(const Ghost& other) const;
    bool operator!=(const Ghost& other) const;

    // Destructor virtual
    virtual ~Ghost() = default;

    // Metodă virtuală pură
    virtual void updateNextMove(const Position& pacmanPos, Direction pacmanDir, const Map& map) = 0;

    // Getteri și setteri
    Position getPosition() const { return position; }
    void setPosition(const Position& pos) { position = pos; }
    std::string getName() const { return name; }
    Direction getDirection() const { return currentDirection; }
    void setDirection(Direction dir) { currentDirection = dir; }
};

// Operatori de intrare/ieșire
std::istream& operator>>(std::istream& in, Ghost& ghost);
std::ostream& operator<<(std::ostream& out, const Ghost& ghost);

// ========== CLASE DERIVATE ==========

// BlinkyGhost - urmărește direct
class BlinkyGhost : public Ghost {
public:
    // Constructor implicit
    BlinkyGhost();

    // Constructor cu parametri
    BlinkyGhost(Position startPos);

    // Constructor de copiere
    BlinkyGhost(const BlinkyGhost& other);

    // Operator de atribuire
    BlinkyGhost& operator=(const BlinkyGhost& other);

    void updateNextMove(const Position& pacmanPos, Direction pacmanDir, const Map& map) override;
};

// PinkyGhost - anticipează mișcarea
class PinkyGhost : public Ghost {
public:
    BlinkyGhost();
    PinkyGhost(Position startPos);
    PinkyGhost(const PinkyGhost& other);
    PinkyGhost& operator=(const PinkyGhost& other);
    void updateNextMove(const Position& pacmanPos, Direction pacmanDir, const Map& map) override;
};

// ClydeGhost - mișcare aleatorie
class ClydeGhost : public Ghost {
public:
    ClydeGhost();
    ClydeGhost(Position startPos);
    ClydeGhost(const ClydeGhost& other);
    ClydeGhost& operator=(const ClydeGhost& other);
    void updateNextMove(const Position& pacmanPos, Direction pacmanDir, const Map& map) override;
};

#endif