#pragma once

#include <vector>
#include <string>
#include <utility>

#include "Cell.h"
#include "Hints.h"

class Maze {
private:
    static constexpr int WIDTH = 60;
    static constexpr int HEIGHT = 25;
    
    std::vector<std::vector<Cell>> grid;
    int startX;
    int startY;
    int exitX;
    int exitY;
    std::vector<std::pair<int, int>> dangerTiles;
    std::vector<std::pair<int, int>> hintSources; // water wind light sources
    std::vector<std::string> hintTypes; // water wind light 
    std::vector<std::vector<bool>> path;
    
    static int manhattanDistance(int ax, int ay, int bx, int by);
    static Direction directionFromPlayerToTarget(int playerX, int playerY, int targetX, int targetY);
    
    void generateRandomLayout();
    void placeDangerTiles();
    void placeHintSources();
    int getConsoleWidth() const;
    bool pathExistsAvoidingDangers() const;
    bool pathExistsToExit() const;
    void placeRandomExit();
    
    // BFS helper functions for connectivity checks
    int countReachableFromStart() const;
    bool isReachableFromStart(int targetX, int targetY) const;
    bool ensureConnectivity();

public:
    Maze();
    
    int getStartX() const;
    int getStartY() const;
    
    bool isInside(int x, int y) const;
    bool canMoveTo(int x, int y) const;
    bool isExit(int x, int y) const;
    bool isDanger(int x, int y) const;
    
    std::vector<std::string> renderHidden(int playerX, int playerY) const;
    std::vector<std::string> getPerceptionHints(int playerX, int playerY) const;
};

