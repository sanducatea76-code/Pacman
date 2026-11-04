#include "Engine.hpp"
#include "Renderer.hpp"
#include "Listener.hpp"
#include <algorithm>
#include <iostream>

Engine::Engine() : currentState(GameState::MENU) {
    // Folosim make_unique în loc de new
    ghosts.push_back(std::make_unique<BlinkyGhost>(Position(9, 9)));
    ghosts.push_back(std::make_unique<PinkyGhost>(Position(9, 8)));
    ghosts.push_back(std::make_unique<ClydeGhost>(Position(10, 9)));
}

void Engine::init() {
    map.loadDefaultMap();
    currentState = GameState::PLAYING;
}

void Engine::run() {
    Renderer renderer;
    Listener listener;

    while (getState() == GameState::PLAYING) {
        Direction direction = listener.handleInput();
        setDirection(direction);
        update();
        renderer.render(*this);
    }
}

void Engine::setDirection(Direction dir) {
    pacman.direction = dir;
}

void Engine::update() {
    // Folosim STL algorithms pentru a itera prin ghost-uri
    std::for_each(ghosts.begin(), ghosts.end(),
        [this](const std::unique_ptr<Ghost>& ghost) {
            ghost->updateNextMove(pacman.position, pacman.direction, map);
        });

    // Verificăm coliziuni folosind algoritmi STL
    bool collision = std::any_of(ghosts.begin(), ghosts.end(),
        [this](const std::unique_ptr<Ghost>& ghost) {
            return ghost->getPosition() == pacman.position;
        });

    if (collision) {
        currentState = GameState::GAME_OVER;
        std::cout << "Game Over! Scor final: " << pacman.score << std::endl;
    }

    // Verificăm dacă au mai rămas puncte folosind count_if
    int pelletsLeft = 0;
    for (int y = 0; y < map.getHeight(); ++y) {
        for (int x = 0; x < map.getWidth(); ++x) {
            Position pos(x, y);
            if (map.isPellet(pos)) {
                pelletsLeft++;
            }
        }
    }

    if (pelletsLeft == 0) {
        currentState = GameState::VICTORY;
        std::cout << "Victorie! Scor final: " << pacman.score << std::endl;
    }
}

GameState Engine::getState() const {
    return currentState;
}