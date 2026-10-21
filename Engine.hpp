#ifndef ENGINE_HPP
#define ENGINE_HPP

#include "Map.hpp"
#include "Pacman.hpp"
#include "Ghost.hpp"
#include <vector>
#include <memory>

class Engine {
private:
    Map map;
    Pacman pacman;
    std::vector<std::unique_ptr<Ghost>> ghosts;
    bool isRunning;

public:
    Engine();
    void init();
    void update();
    void render();
    bool running() const { return isRunning; }
};

#endif // ENGINE_HPP