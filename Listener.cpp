#include "Listener.hpp"
#include <conio.h>

Direction Listener::handleInput() const {
    if (_kbhit()) {
        char key = _getch();
        switch (key) {
        case 'w': case 'W': return Direction::UP;
        case 's': case 'S': return Direction::DOWN;
        case 'a': case 'A': return Direction::LEFT;
        case 'd': case 'D': return Direction::RIGHT;
        }
    }
    return Direction::NONE;
}