#include "Engine.hpp"
#include <algorithm>

Engine::Engine() : currentState(GameState::MENU) {}

void Engine::init() {
    map.loadDefaultMap();
    pacman = Pacman{};
    ghosts.clear();
    ghosts.push_back(std::make_unique<BlinkyGhost>(Position(9, 9)));
    ghosts.push_back(std::make_unique<PinkyGhost>(Position(9, 8)));
    ghosts.push_back(std::make_unique<ClydeGhost>(Position(10, 9)));

    if (map.isPellet(pacman.position)) {
        map.consumePellet(pacman.position);
        pacman.score += 10;
    }
    currentState = GameState::PLAYING;
}

void Engine::setDirection(Direction dir) {
    pacman.direction = dir;
}

void Engine::update() {
    Position nextPosition = pacman.position;
    switch (pacman.direction) {
    case Direction::UP: --nextPosition.y; break;
    case Direction::DOWN: ++nextPosition.y; break;
    case Direction::LEFT: --nextPosition.x; break;
    case Direction::RIGHT: ++nextPosition.x; break;
    case Direction::NONE: break;
    }

    if (!map.isWall(nextPosition)) {
        pacman.position = nextPosition;
    }

    if (map.isPellet(pacman.position)) {
        map.consumePellet(pacman.position);
        pacman.score += 10;
    }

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
        return;
    }

    int pelletsLeft = map.countPellets();
    if (pelletsLeft == 0) {
        currentState = GameState::VICTORY;
    }
}

GameState Engine::getState() const {
    return currentState;
}