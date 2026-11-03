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
    void init();
    void update();
    void render();
    void run();

    void setDirection(Direction dir);
    GameState getState() const;
};

#endif // ENGINE_HPP