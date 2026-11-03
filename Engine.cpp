#include "Engine.hpp"
#include "Renderer.hpp"
#include "Listener.hpp"

Engine::Engine(): currentState (GameState::MENU) {}

void Engine::init() {
    map.loadDefaultMap();
    currentState = GameState::PLAYING;
}

void Engine::run() {
    Renderer renderer;
    Listener listener;

    while (this->getState() == GameState::PLAYING) {
        Direction  direction = listener.handleInput();
        setDirection(direction);

        update();
        renderer.render(*this);
    }
}

void Engine::setDirection(Direction dir) {
    pacman.direction = dir;
}

void Engine::update() {
    // Aici vei adăuga logica de mișcare a lui Pacman și a Ghost-urilor
    // frameCounter++;
}

GameState Engine::getState() const { return currentState; }
