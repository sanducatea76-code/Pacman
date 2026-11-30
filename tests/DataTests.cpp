#include "Ghost.hpp"
#include "Map.hpp"
#include "Pacman.hpp"
#include "Position.hpp"
#include <iostream>
#include <sstream>
#include <string>

namespace {
int checks = 0;
int failures = 0;

void check(bool condition, const std::string& description) {
    ++checks;
    if (!condition) {
        ++failures;
        std::cerr << "FAIL: " << description << '\n';
    }
}

void testPosition() {
    Position origin;
    check(origin == Position(0, 0), "Position defaults to the origin");

    Position position(3, 7);
    Position copied(position);
    check(copied == position, "Position copy constructor copies coordinates");

    Position assigned;
    assigned = position;
    check(assigned == position, "Position assignment copies coordinates");
    check(position != origin, "Position inequality detects different coordinates");

    std::istringstream input("4 9");
    input >> position;
    check(position == Position(4, 9), "Position stream input reads both coordinates");

    std::ostringstream output;
    output << position;
    check(output.str() == "(4, 9)", "Position stream output formats coordinates");
}

void testPacman() {
    Pacman player;
    check(player.position == Position(1, 1), "Pacman default position");
    check(player.direction == Direction::NONE, "Pacman default direction");
    check(player.lives == 3 && player.score == 0, "Pacman default lives and score");

    Pacman configured(Position(4, 5), Direction::LEFT, 2, 30);
    Pacman copied(configured);
    check(copied.position == Position(4, 5) && copied.direction == Direction::LEFT,
        "Pacman copy constructor copies position and direction");
    check(copied.lives == 2 && copied.score == 30,
        "Pacman copy constructor copies lives and score");

    Pacman assigned;
    assigned = configured;
    check(assigned == configured, "Pacman assignment copies comparable state");
    check(assigned != player, "Pacman inequality detects a different state");

    std::istringstream input("2 3 2 40 4");
    input >> player;
    check(player.position == Position(2, 3) && player.lives == 2 && player.score == 40,
        "Pacman stream input reads position, lives, and score");
    check(player.direction == Direction::RIGHT, "Pacman stream input reads direction");

    std::ostringstream output;
    output << player;
    check(output.str().find("Pacman[") == 0, "Pacman stream output identifies the player");
}

void testMap() {
    Map map;
    check(map.getWidth() == 19 && map.getHeight() == 21,
        "Default map has expected dimensions");
    check(map.IsLegalPosition(Position(0, 0)), "Map accepts an in-bounds position");
    check(!map.IsLegalPosition(Position(-1, 0)), "Map rejects a negative coordinate");
    check(!map.IsLegalPosition(Position(map.getWidth(), 0)),
        "Map rejects a coordinate past its width");
    check(map.isWall(Position(0, 0)), "Default map identifies a wall");
    check(map.isWall(Position(-1, 0)), "Out-of-bounds positions are treated as walls");
    check(map.isPellet(Position(1, 1)), "Default map identifies a pellet");
    check(!map.isPellet(Position(-1, 1)), "Out-of-bounds positions are not pellets");

    const int initialPellets = map.countPellets();
    map.consumePellet(Position(1, 1));
    check(!map.isPellet(Position(1, 1)), "Consuming a pellet clears its cell");
    check(map.countPellets() == initialPellets - 1, "Consuming a pellet updates the count");
    check(map.GetSymbol(Position(-1, 1)) == ' ', "Out-of-bounds symbol is an empty cell");

    Map copied(map);
    check(copied == map, "Map copy constructor copies the grid");
    copied.clearPellets();
    check(copied.countPellets() == 0, "clearPellets removes every pellet");
    check(map.countPellets() == initialPellets - 1, "Copied maps do not share grid storage");
    copied.loadDefaultMap();
    check(copied.countPellets() == initialPellets, "Loading the default map restores pellets");

    Map assigned;
    assigned = map;
    check(assigned == map, "Map assignment copies dimensions and grid");
    check(assigned != copied, "Map inequality detects different grid contents");

    std::istringstream input("###\n#.#\n###\n");
    input >> assigned;
    check(assigned.getWidth() == 3 && assigned.getHeight() == 3,
        "Map stream input reads dimensions");
    check(assigned.countPellets() == 1, "Map stream input reads grid rows");

    std::ostringstream output;
    output << assigned;
    check(output.str().find("Harta (3x3):") == 0, "Map stream output includes dimensions");
}

void testGhosts() {
    BlinkyGhost defaultBlinky;
    check(defaultBlinky.getName() == "Blinky", "Default Blinky has its name");
    check(defaultBlinky.getPosition() == Position(0, 0), "Default Blinky starts at origin");

    BlinkyGhost blinky(Position(1, 1));
    BlinkyGhost copied(blinky);
    check(copied == blinky, "Ghost copy constructor copies its state");

    BlinkyGhost assigned(Position(5, 5));
    assigned = blinky;
    check(assigned == blinky, "Ghost assignment copies its state");
    check(assigned.getDirection() == Direction::UP,
        "Positioned ghosts start with an upward direction");

    Map map;
    blinky.updateNextMove(Position(3, 1), Direction::NONE, map);
    check(blinky.getPosition() == Position(2, 1),
        "Blinky selects the legal adjacent cell closest to Pacman");

    PinkyGhost pinky(Position(9, 9));
    pinky.updateNextMove(Position(12, 9), Direction::RIGHT, map);
    check(!map.isWall(pinky.getPosition()), "Pinky moves to a non-wall cell");

    ClydeGhost clyde(Position(9, 9));
    clyde.updateNextMove(Position(12, 9), Direction::LEFT, map);
    check(!map.isWall(clyde.getPosition()), "Clyde moves to a non-wall cell");

    std::istringstream input("4 5 Test 2");
    input >> static_cast<Ghost&>(assigned);
    check(assigned.getPosition() == Position(4, 5) && assigned.getName() == "Test",
        "Ghost stream input reads position and name");
    check(assigned.getDirection() == Direction::DOWN,
        "Ghost stream input reads direction");

    std::ostringstream output;
    output << static_cast<const Ghost&>(assigned);
    check(output.str().find("Fantoma[Test la (4, 5)]") == 0,
        "Ghost stream output formats its state");
}
}

int main() {
    testPosition();
    testPacman();
    testMap();
    testGhosts();

    if (failures != 0) {
        std::cerr << failures << " of " << checks << " checks failed.\n";
        return 1;
    }

    std::cout << "All " << checks << " checks passed.\n";
    return 0;
}
