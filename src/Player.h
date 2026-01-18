#pragma once

#include <vector>
#include <string>
#include "Hints.h"

class Maze;

class Player {
private:
    int x;
    int y;

public:
    Player(int startX, int startY);
    
    int getX() const;
    int getY() const;
    void setPosition(int newX, int newY);
    
    bool move(Direction dir, const Maze& maze);
    
    std::vector<std::string> getPerception(const Maze& maze) const;
};

