#include "Engine.hpp"
#include "Listener.hpp"
#include "Renderer.hpp"
#include <windows.h>

namespace {
constexpr UINT GAME_TIMER_ID = 1;
constexpr UINT GAME_TICK_MILLISECONDS = 400;

LRESULT CALLBACK WindowProcedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    auto* engine = reinterpret_cast<Engine*>(GetWindowLongPtrW(window, GWLP_USERDATA));

    switch (message) {
    case WM_NCCREATE: {
        const auto* createInfo = reinterpret_cast<const CREATESTRUCTW*>(lParam);
        SetWindowLongPtrW(window, GWLP_USERDATA,
            reinterpret_cast<LONG_PTR>(createInfo->lpCreateParams));
        return TRUE;
    }
    case WM_CREATE:
        if (SetTimer(window, GAME_TIMER_ID, GAME_TICK_MILLISECONDS, nullptr) == 0) {
            return -1;
        }
        return 0;
    case WM_KEYDOWN:
        if (wParam == VK_ESCAPE) {
            DestroyWindow(window);
            return 0;
        }
        if (engine != nullptr) {
            if (wParam == 'R' || wParam == 'r') {
                engine->init();
                if (SetTimer(window, GAME_TIMER_ID, GAME_TICK_MILLISECONDS, nullptr) == 0) {
                    MessageBoxW(window, L"Could not restart the game timer.", L"Pacman",
                        MB_OK | MB_ICONERROR);
                }
                InvalidateRect(window, nullptr, FALSE);
                return 0;
            }

            const Direction direction = Listener().handleKey(static_cast<int>(wParam));
            if (direction != Direction::NONE) {
                engine->setDirection(direction);
            }
        }
        return 0;
    case WM_TIMER:
        if (engine != nullptr && engine->getState() == GameState::PLAYING) {
            engine->update();
            InvalidateRect(window, nullptr, FALSE);
            if (engine->getState() != GameState::PLAYING) {
                KillTimer(window, GAME_TIMER_ID);
            }
        }
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT:
        if (engine != nullptr) {
            PAINTSTRUCT paint;
            HDC deviceContext = BeginPaint(window, &paint);
            RECT clientArea;
            GetClientRect(window, &clientArea);
            Renderer().render(*engine, deviceContext, clientArea);
            EndPaint(window, &paint);
            return 0;
        }
        break;
    case WM_DESTROY:
        KillTimer(window, GAME_TIMER_ID);
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(window, message, wParam, lParam);
}
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int showCommand) {
    Engine game;
    game.init();

    const wchar_t* className = L"PacmanGameWindow";
    WNDCLASSW windowClass = {};
    windowClass.lpfnWndProc = WindowProcedure;
    windowClass.hInstance = instance;
    windowClass.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
    windowClass.hbrBackground = static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));
    windowClass.lpszClassName = className;

    if (RegisterClassW(&windowClass) == 0) {
        MessageBoxW(nullptr, L"Could not register the game window.", L"Pacman",
            MB_OK | MB_ICONERROR);
        return 1;
    }

    HWND window = CreateWindowExW(
        0,
        className,
        L"Pacman",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        640,
        740,
        nullptr,
        nullptr,
        instance,
        &game);

    if (window == nullptr) {
        MessageBoxW(nullptr, L"Could not create the game window.", L"Pacman",
            MB_OK | MB_ICONERROR);
        return 1;
    }

    ShowWindow(window, showCommand);
    UpdateWindow(window);

    MSG message;
    BOOL result;
    while ((result = GetMessageW(&message, nullptr, 0, 0)) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    if (result == -1) {
        MessageBoxW(nullptr, L"An error occurred in the game window.", L"Pacman",
            MB_OK | MB_ICONERROR);
        return 1;
    }

    return static_cast<int>(message.wParam);
}
