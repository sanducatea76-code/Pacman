#pragma once
#include "abstract_painter.hpp"
#include "Engine.hpp"

class Renderer : public AbstractPainter {
public:
    void render(const Engine& engine, HDC deviceContext, const RECT& clientArea) const override;
};