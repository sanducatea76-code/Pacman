#pragma once

#include "Direction.hpp"

class Listener {
public:
    Direction handleKey(int key) const;
};