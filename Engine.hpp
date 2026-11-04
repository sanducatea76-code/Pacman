#ifndef ENGINE_HPP
#define ENGINE_HPP

#include "Map.hpp"
#include "Pacman.hpp"
#include "GameState.hpp"
#include "Ghost.hpp"
#include <memory>
#include <vector>

class Engine {
private:
    Map map;
    Pacman pacman;
    std::vector<std::unique_ptr<Ghost>> ghosts;  // Smart pointers în loc de array de pointeri
    GameState currentState;

public:
    Engine();
    Engine(const Engine& other) = delete;  // Dezactivăm copierea pentru smart pointers
    Engine& operator=(const Engine& other) = delete;

    ~Engine() = default;

    void init();
    void update();
    void render();
    void run();

    void setDirection(Direction dir);
    GameState getState() const;

    const Map& getMap() const { return map; }
    const Pacman& getPacman() const { return pacman; }
    const std::vector<std::unique_ptr<Ghost>>& getGhosts() const { return ghosts; }
};

#endif