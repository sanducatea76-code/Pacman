#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

class Engine;

struct AbstractPainter {
    virtual void render(const Engine& engine, HDC deviceContext, const RECT& clientArea) const = 0;
    virtual ~AbstractPainter() = default;
};