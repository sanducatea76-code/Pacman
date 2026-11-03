#ifndef ENGINE_HPP
#define ENGINE_HPP

#include "Map.hpp"
#include "Pacman.hpp"
#include "GameState.hpp"
#include "Ghost.hpp"

class Engine {
private:
    Map map;
    Pacman pacman;
    Ghost* ghosts[3];
    GameState currentState;

public:
    Engine();
    Engine(const Engine& other);
    Engine& operator=(const Engine& other);
    bool operator==(const Engine& other) const;
    bool operator!=(const Engine& other) const;

    void init();
    void update();
    void render();
    void run();

    void setDirection(Direction dir);
    GameState getState() const;

    const Map& getMap() const { return map; }
    const Pacman& getPacman() const { return pacman; }
};

#endif