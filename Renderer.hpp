#pragma once

/**
 * @file Renderer.hpp
 * @brief Pacman project: declares the GDI renderer for the game window.
 * @author Pacman project contributors
 * @date 2026
 */

#include "abstract_painter.hpp"
#include "Engine.hpp"

/**
 * @brief Draws the maze, game entities, score, and status messages using GDI.
 */
class Renderer : public AbstractPainter {
public:
    /**
     * @brief Renders the current game state into a Windows device context.
     * @param engine The game state to display.
     * @param deviceContext The GDI device context used for drawing.
     * @param clientArea The client rectangle available for rendering.
     */
    void render(const Engine& engine, HDC deviceContext, const RECT& clientArea) const override;
};