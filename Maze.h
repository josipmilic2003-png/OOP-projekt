#pragma once

#include <vector>
#include <string>
#include <memory>

#include "Cell.h"
#include "Hints.h"

struct HintSource {
    int x;
    int y;
    int radius;
    std::unique_ptr<Hint> hint;
};

class Maze {
private:
    static constexpr int WIDTH = 20;
    static constexpr int HEIGHT = 20;
    
    std::vector<std::vector<Cell>> grid;
    int startX;
    int startY;
    int exitX;
    int exitY;
    std::vector<HintSource> sources;
    
    static int manhattanDistance(int ax, int ay, int bx, int by);
    static Direction directionFromPlayerToSource(int playerX, int playerY, int srcX, int srcY);
    
    void generateRandomLayout();
    void placeRandomHintSources();

public:
    Maze();
    
    int getStartX() const;
    int getStartY() const;
    
    bool isInside(int x, int y) const;
    bool canMoveTo(int x, int y) const;
    bool isExit(int x, int y) const;
    
    std::vector<std::string> renderHidden(int playerX, int playerY) const;
    std::vector<std::string> getPerceptionHints(int playerX, int playerY) const;
};

