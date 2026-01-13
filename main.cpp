#include <iostream>
#include <string>
#include <cctype>
#include "Maze.h"
#include "Player.h"

Direction charToDirection(char c) {
    switch (c) {
        case 'N':
            return Direction::North;
        case 'S':
            return Direction::South;
        case 'E':
            return Direction::East;
        case 'W':
            return Direction::West;
        default:
            return Direction::North; 
    }
}

int main() {
    Maze maze;
    Player player(maze.getStartX(), maze.getStartY());

    while (true) {
        for (const auto& line : maze.renderHidden(player.getX(), player.getY())) {
            std::cout << line << "\n";
        }
        std::cout << "\n";

        auto perceptions = player.getPerception(maze);
        for (const auto& s : perceptions) {
            std::cout << s << "\n";
        }

        for (const auto& s : perceptions) {
            if (s == "You are standing at the danger source. The source is here!") {
                std::cout << "Igra gotova, izgubili ste\n";
                return 0;
            }
        }

        if (maze.isExit(player.getX(), player.getY())) {
            std::cout << "Igra gotova, nasli ste izlaz iz labirinta\n";
            return 0;
        }

        std::cout << "Move (N/S/E/W) or Q to quit: ";
        std::string input;
        std::getline(std::cin, input);

        if (input.empty()) {
            std::cout << "Invalid input.\n";
            continue;
        }

        char firstChar = std::toupper(input[0]);

        if (firstChar == 'Q') {
            break;
        }

        if (firstChar == 'N' || firstChar == 'S' || firstChar == 'E' || firstChar == 'W') {
            Direction dir = charToDirection(firstChar);
            if (!player.move(dir, maze)) {
                std::cout << "You cannot go that way.\n";
            }
        } else {
            std::cout << "Invalid input.\n";
        }
    }

    return 0;
}
