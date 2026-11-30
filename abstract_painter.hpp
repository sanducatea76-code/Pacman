#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif

/**
 * @file abstract_painter.hpp
 * @brief Pacman project: declares the common rendering interface.
 * @author Pacman project contributors
 * @date 2026
 */

#include <windows.h>

class Engine;

/**
 * @brief Abstract interface for rendering a game state to a Windows window.
 */
struct AbstractPainter {
    /**
     * @brief Draws a game state into the supplied client area.
     * @param engine The game state to display.
     * @param deviceContext The GDI device context used for drawing.
     * @param clientArea The client rectangle available for rendering.
     */
    virtual void render(const Engine& engine, HDC deviceContext, const RECT& clientArea) const = 0;

    /** @brief Provides safe polymorphic destruction. */
    virtual ~AbstractPainter() = default;
};