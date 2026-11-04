#include "Engine.hpp"
#include "Renderer.hpp"
#include "Listener.hpp"
#include <algorithm>
#include <iostream>

Engine::Engine() : currentState(GameState::MENU) {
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
    std::for_each(ghosts.begin(), ghosts.end(),
        [this](const std::unique_ptr<Ghost>& ghost) {
            ghost->updateNextMove(pacman.position, pacman.direction, map);
        });

    bool collision = std::any_of(ghosts.begin(), ghosts.end(),
        [this](const std::unique_ptr<Ghost>& ghost) {
            return ghost->getPosition() == pacman.position;
        });

    if (collision) {
        currentState = GameState::GAME_OVER;
        std::cout << "Game Over! Scor final: " << pacman.score << std::endl;
    }

    int pelletsLeft = map.countPellets();
    if (pelletsLeft == 0) {
        currentState = GameState::VICTORY;
        std::cout << "Victorie! Scor final: " << pacman.score << std::endl;
    }
}

GameState Engine::getState() const {
    return currentState;
}