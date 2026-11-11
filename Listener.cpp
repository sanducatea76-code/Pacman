#include "Listener.hpp"
#include <windows.h>

Direction Listener::handleKey(int key) const {
    switch (key) {
    case 'w': case 'W': case VK_UP: return Direction::UP;
    case 's': case 'S': case VK_DOWN: return Direction::DOWN;
    case 'a': case 'A': case VK_LEFT: return Direction::LEFT;
    case 'd': case 'D': case VK_RIGHT: return Direction::RIGHT;
    }
    return Direction::NONE;
}