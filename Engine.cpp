#include "Engine.hpp"
#include "Renderer.hpp"
#include "Listener.hpp"

Engine::Engine() : currentState(GameState::MENU) {
    ghosts[0] = new BlinkyGhost(Position(9, 9));
    ghosts[1] = new PinkyGhost(Position(9, 8));
    ghosts[2] = new ClydeGhost(Position(10, 9));
}

Engine::Engine(const Engine& other)
    : map(other.map),
    pacman(other.pacman),
    currentState(other.currentState) {
    for (int i = 0; i < 3; ++i) {
        if (other.ghosts[i]) {
            ghosts[i] = new BlinkyGhost(other.ghosts[i]->getPosition());
        }
        else {
            ghosts[i] = nullptr;
        }
    }
}

Engine& Engine::operator=(const Engine& other) {
    if (this != &other) {
        map = other.map;
        pacman = other.pacman;
        currentState = other.currentState;

        for (int i = 0; i < 3; ++i) {
            delete ghosts[i];
        }

        for (int i = 0; i < 3; ++i) {
            if (other.ghosts[i]) {
                ghosts[i] = new BlinkyGhost(other.ghosts[i]->getPosition());
            }
            else {
                ghosts[i] = nullptr;
            }
        }
    }
    return *this;
}

bool Engine::operator==(const Engine& other) const {
    return map == other.map &&
        pacman == other.pacman &&
        currentState == other.currentState;
}

bool Engine::operator!=(const Engine& other) const {
    return !(*this == other);
}

void Engine::init() {
    map.loadDefaultMap();
    currentState = GameState::PLAYING;
}

void Engine::run() {
    Renderer renderer;
    Listener listener;

    while (this->getState() == GameState::PLAYING) {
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
    // Logica de mișcare va fi adăugată aici
}

GameState Engine::getState() const {
    return currentState;
}