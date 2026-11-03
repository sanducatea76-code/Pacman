#pragma once

#include <conio.h>
#include "Direction.hpp"

class Listener {
public:
    Direction handleInput() const;
};