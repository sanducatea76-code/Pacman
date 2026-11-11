#include "Renderer.hpp"
#include <algorithm>
#include <string>

namespace {
constexpr int STATUS_HEIGHT = 64;

RECT cellRect(int x, int y, int left, int top, int cellSize, int inset) {
    return {
        left + x * cellSize + inset,
        top + y * cellSize + inset,
        left + (x + 1) * cellSize - inset,
        top + (y + 1) * cellSize - inset
    };
}

void setBrushColor(HDC dc, COLORREF color) {
    SetDCBrushColor(dc, color);
}

void fillCell(HDC dc, const RECT& rect, COLORREF color) {
    setBrushColor(dc, color);
    FillRect(dc, &rect, static_cast<HBRUSH>(GetStockObject(DC_BRUSH)));
}

COLORREF ghostColor(const std::string& name) {
    if (name == "Pinky") return RGB(255, 120, 180);
    if (name == "Clyde") return RGB(255, 160, 40);
    return RGB(240, 40, 50);
}
}

void Renderer::render(const Engine& engine, HDC deviceContext, const RECT& clientArea) const {
    const auto& map = engine.getMap();
    const auto& pacman = engine.getPacman();
    const auto& ghosts = engine.getGhosts();
    const int clientWidth = clientArea.right - clientArea.left;
    const int clientHeight = clientArea.bottom - clientArea.top;

    FillRect(deviceContext, &clientArea, static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)));

    const int availableHeight = clientHeight - STATUS_HEIGHT;
    const int cellSize = std::min(clientWidth / map.getWidth(), availableHeight / map.getHeight());
    if (cellSize <= 0) {
        return;
    }

    const int boardWidth = map.getWidth() * cellSize;
    const int boardHeight = map.getHeight() * cellSize;
    const int boardLeft = clientArea.left + (clientWidth - boardWidth) / 2;
    const int boardTop = clientArea.top + (availableHeight - boardHeight) / 2;
    const int savedContext = SaveDC(deviceContext);

    SelectObject(deviceContext, GetStockObject(DC_BRUSH));
    SelectObject(deviceContext, GetStockObject(DC_PEN));
    SetDCPenColor(deviceContext, RGB(0, 0, 0));

    for (int y = 0; y < map.getHeight(); ++y) {
        for (int x = 0; x < map.getWidth(); ++x) {
            const Position position(x, y);
            const RECT tile = cellRect(x, y, boardLeft, boardTop, cellSize, 1);
            const char symbol = map.GetSymbol(position);

            if (symbol == '#') {
                fillCell(deviceContext, tile, RGB(35, 75, 220));
            } else if (symbol == '.') {
                const int centerX = boardLeft + x * cellSize + cellSize / 2;
                const int centerY = boardTop + y * cellSize + cellSize / 2;
                const int radius = std::max(2, cellSize / 10);
                setBrushColor(deviceContext, RGB(255, 220, 150));
                Ellipse(deviceContext, centerX - radius, centerY - radius,
                    centerX + radius, centerY + radius);
            } else if (symbol == '-') {
                fillCell(deviceContext, tile, RGB(180, 90, 220));
            }
        }
    }

    for (const auto& ghost : ghosts) {
        const Position position = ghost->getPosition();
        const RECT rect = cellRect(position.x, position.y, boardLeft, boardTop, cellSize, cellSize / 7);
        setBrushColor(deviceContext, ghostColor(ghost->getName()));
        RoundRect(deviceContext, rect.left, rect.top, rect.right, rect.bottom, cellSize / 2, cellSize / 2);

        const int eyeY = rect.top + cellSize / 3;
        const int eyeRadius = std::max(2, cellSize / 9);
        setBrushColor(deviceContext, RGB(255, 255, 255));
        Ellipse(deviceContext, rect.left + cellSize / 4 - eyeRadius, eyeY - eyeRadius,
            rect.left + cellSize / 4 + eyeRadius, eyeY + eyeRadius);
        Ellipse(deviceContext, rect.left + cellSize * 3 / 4 - eyeRadius, eyeY - eyeRadius,
            rect.left + cellSize * 3 / 4 + eyeRadius, eyeY + eyeRadius);
    }

    const RECT playerRect = cellRect(pacman.position.x, pacman.position.y,
        boardLeft, boardTop, cellSize, cellSize / 10);
    setBrushColor(deviceContext, RGB(255, 220, 0));
    Ellipse(deviceContext, playerRect.left, playerRect.top, playerRect.right, playerRect.bottom);

    POINT mouth[3];
    const int centerX = (playerRect.left + playerRect.right) / 2;
    const int centerY = (playerRect.top + playerRect.bottom) / 2;
    const int mouthSize = cellSize / 2;
    mouth[0] = { centerX, centerY };
    switch (pacman.direction) {
    case Direction::UP:
        mouth[1] = { centerX - mouthSize / 2, playerRect.top };
        mouth[2] = { centerX + mouthSize / 2, playerRect.top };
        break;
    case Direction::DOWN:
        mouth[1] = { centerX - mouthSize / 2, playerRect.bottom };
        mouth[2] = { centerX + mouthSize / 2, playerRect.bottom };
        break;
    case Direction::LEFT:
        mouth[1] = { playerRect.left, centerY - mouthSize / 2 };
        mouth[2] = { playerRect.left, centerY + mouthSize / 2 };
        break;
    default:
        mouth[1] = { playerRect.right, centerY - mouthSize / 2 };
        mouth[2] = { playerRect.right, centerY + mouthSize / 2 };
        break;
    }
    setBrushColor(deviceContext, RGB(0, 0, 0));
    Polygon(deviceContext, mouth, 3);

    SetBkMode(deviceContext, TRANSPARENT);
    SetTextColor(deviceContext, RGB(245, 245, 245));
    HFONT font = CreateFontW(18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
    HGDIOBJ oldFont = SelectObject(deviceContext, font);

    const int statusTop = boardTop + boardHeight + 8;
    const std::wstring status = L"Score: " + std::to_wstring(pacman.score) +
        L"    Lives: " + std::to_wstring(pacman.lives) +
        L"    Pellets left: " + std::to_wstring(map.countPellets());
    TextOutW(deviceContext, boardLeft, statusTop, status.c_str(), static_cast<int>(status.size()));
    const wchar_t* controls = L"Move: W A S D or arrows    R: restart    Esc: quit";
    TextOutW(deviceContext, boardLeft, statusTop + 26, controls, lstrlenW(controls));

    if (engine.getState() != GameState::PLAYING) {
        RECT messageRect = { boardLeft, boardTop, boardLeft + boardWidth, boardTop + boardHeight };
        const wchar_t* message = engine.getState() == GameState::VICTORY
            ? L"VICTORY!" : L"GAME OVER";
        HFONT largeFont = CreateFontW(36, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
        SelectObject(deviceContext, largeFont);
        SetTextColor(deviceContext, RGB(255, 240, 120));
        DrawTextW(deviceContext, message, -1, &messageRect,
            DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        SelectObject(deviceContext, oldFont);
        DeleteObject(largeFont);
    }

    SelectObject(deviceContext, oldFont);
    RestoreDC(deviceContext, savedContext);
    DeleteObject(font);
}
