# Pacman Game

A standalone Windows implementation of the classic **Pacman** game written in C++. The game opens in its own graphical window.

---

## 📖 Description

The game uses the Win32 API to create its window and draw the maze, player, ghosts, score, and remaining pellets. The ghosts move automatically while the player navigates the maze and collects pellets.

---

## 🎮 Gameplay & Symbols

The game takes place inside a grid-based maze. Walls block movement, pellets increase the score, and three ghosts pursue Pacman.

Collect all pellets to win. A collision with a ghost ends the game.

---

## 🏆 Game Rules & Conditions

### 🟢 Win Condition (Victory)
* You win the game by navigating through the maze and collecting **all** remaining dots (`.`).
* Once the final dot is eaten, the game state updates to `VICTORY` and displays the final score.

### 🔴 Lose Condition (Game Over)
* You lose the game if the Ghost (`G`) touches Pacman (`C`).
* Upon collision, the game state updates to `GAME_OVER` and stops the execution loop.

---

## 🕹️ Controls

| Key   | Action      |
| :---: | :---------- |
| **W** | Move Up     |
| **S** | Move Down   |
| **A** | Move Left   |
| **D** | Move Right  |
| **Arrow keys** | Move |
| **R** | Restart the game |
| **Esc** | Close the game |

---

## 💻 Tech Stack & Features

* **Language**: C++17
* **Window and Rendering**: Win32 API and GDI
* **Input Handling**: Window keyboard events
* **Ghost AI**: Distance-based pursuit and random movement


## Build and Run

Build from the project directory in PowerShell:

```powershell
cmake -S . -B build
cmake --build build
```

The build places `Pacman.exe` in the project directory. Double-click it to open
the game window, or run `.\Pacman.exe` in PowerShell; the game opens separately
from the terminal.