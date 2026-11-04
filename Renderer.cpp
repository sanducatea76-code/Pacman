#include "Renderer.hpp"
#include <iostream>
#include <windows.h>
#include <algorithm>

void Renderer::render(const Engine& engine) const {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleCursorPosition(hConsole, { 0, 0 });

    const auto& map = engine.getMap();
    const auto& pacman = engine.getPacman();
    const auto& ghosts = engine.getGhosts();

    // Desenăm harta folosind range-based for loop
    for (int y = 0; y < map.getHeight(); ++y) {
        for (int x = 0; x < map.getWidth(); ++x) {
            Position pos(x, y);
            char symbol = map.GetSymbol(pos);

            // Verificăm dacă Pacman e aici
            if (pos == pacman.position) {
                std::cout << 'C';
                continue;
            }

            // Verificăm dacă o fantomă e aici folosind STL algorithms
            auto ghostIt = std::find_if(ghosts.begin(), ghosts.end(),
                [&pos](const std::unique_ptr<Ghost>& ghost) {
                    return ghost->getPosition() == pos;
                });

            if (ghostIt != ghosts.end()) {
                std::cout << 'G';
            }
            else {
                std::cout << symbol;
            }
        }
        std::cout << '\n';
    }

    // Afișăm scorul și viețile
    std::cout << "Scor: " << pacman.score << " | Vieți: " << pacman.lives << "\n";
    std::cout << "Puncte rămase: " << map.countPellets() << "\n";
}

void Renderer::DrawImage(Position topLeft, Position bottomRight, char** image) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    for (int y = topLeft.y; y <= bottomRight.y; ++y) {
        SetConsoleCursorPosition(hConsole, { static_cast<SHORT>(topLeft.x), static_cast<SHORT>(y) });
        for (int x = topLeft.x; x <= bottomRight.x; ++x) {
            std::cout << image[y - topLeft.y][x - topLeft.x];
        }
    }
}

void Renderer::WriteText(Position position, char* text) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleCursorPosition(hConsole, { static_cast<SHORT>(position.x), static_cast<SHORT>(position.y) });
    std::cout << text;
}