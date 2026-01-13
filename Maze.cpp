#include "Maze.h"
#include <algorithm>
#include <cstdlib>
#include <random>
#include <utility>
#include <vector>

Maze::Maze() : grid(HEIGHT, std::vector<Cell>(WIDTH, Cell(CellType::Normal))),
               startX(1), startY(1),
               exitX(WIDTH - 2), exitY(HEIGHT - 2) {
    generateRandomLayout();
    placeRandomHintSources();
}

int Maze::getStartX() const {
    return startX;
}

int Maze::getStartY() const {
    return startY;
}

bool Maze::isInside(int x, int y) const {
    return x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT;
}

bool Maze::canMoveTo(int x, int y) const {
    if (!isInside(x, y)) {
        return false;
    }
    return !grid[y][x].isWall();
}

bool Maze::isExit(int x, int y) const {
    return x == exitX && y == exitY;
}

void Maze::generateRandomLayout() {
    std::random_device rd;
    std::mt19937 rng(rd());
    std::uniform_int_distribution<int> dirDist(0, 3);
    std::uniform_int_distribution<int> wallDist(0, 99);
    
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            grid[y][x] = Cell(CellType::Normal);
        }
    }
    
    grid[exitY][exitX].setType(CellType::Exit);
    
    std::vector<std::pair<int, int>> path;
    std::vector<std::vector<bool>> inPath(HEIGHT, std::vector<bool>(WIDTH, false));
    
    int currentX = startX;
    int currentY = startY;
    path.push_back(std::make_pair(currentX, currentY));
    inPath[currentY][currentX] = true;
    
    int maxSteps = 800; 
    int steps = 0;
    
    while ((currentX != exitX || currentY != exitY) && steps < maxSteps) {
        std::vector<Direction> validDirections;
        
        Direction directions[] = {Direction::North, Direction::South, Direction::East, Direction::West};
        for (int i = 0; i < 4; ++i) {
            Direction dir = directions[i];
            std::pair<int, int> offset = getDirectionOffset(dir);
            int nextX = currentX + offset.first;
            int nextY = currentY + offset.second;
            
            if (isInside(nextX, nextY)) {
                int currentDist = manhattanDistance(currentX, currentY, exitX, exitY);
                int nextDist = manhattanDistance(nextX, nextY, exitX, exitY);
                if (nextDist <= currentDist + 1) {
                    validDirections.push_back(dir);
                }
            }
        }
        if (validDirections.empty()) {
            for (int i = 0; i < 4; ++i) {
                Direction dir = directions[i];
                std::pair<int, int> offset = getDirectionOffset(dir);
                int nextX = currentX + offset.first;
                int nextY = currentY + offset.second;
                
                if (isInside(nextX, nextY)) {
                    validDirections.push_back(dir);
                }
            }
        }
        
        if (!validDirections.empty()) {
            Direction chosenDir = validDirections[dirDist(rng) % validDirections.size()];
            std::pair<int, int> offset = getDirectionOffset(chosenDir);
            currentX += offset.first;
            currentY += offset.second;
            
            if (!inPath[currentY][currentX]) {
                path.push_back(std::make_pair(currentX, currentY));
                inPath[currentY][currentX] = true;
            }
        }
        
        steps++;
    }
    
    if (!inPath[exitY][exitX]) {
        int currentX = startX;
        int currentY = startY;
        while (currentX != exitX || currentY != exitY) {
            int dx = 0;
            int dy = 0;
            
            if (currentX < exitX) {
                dx = 1;
            } else if (currentX > exitX) {
                dx = -1;
            }
            
            if (dx == 0) {
                if (currentY < exitY) {
                    dy = 1;
                } else if (currentY > exitY) {
                    dy = -1;
                }
            }
            
            if (dx != 0 || dy != 0) {
                currentX += dx;
                currentY += dy;
                
                if (!inPath[currentY][currentX]) {
                    path.push_back(std::make_pair(currentX, currentY));
                    inPath[currentY][currentX] = true;
                }
            } else {
                break; 
            }
        }
    }
    
    
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {

            if (inPath[y][x] || (x == startX && y == startY) || (x == exitX && y == exitY)) {
                continue;
            }
            
            if (wallDist(rng) < 25) {
                grid[y][x].setType(CellType::Wall);
            }
        }
    }
    
    
    bool exitAccessible = false;
    Direction exitDirs[] = {Direction::North, Direction::South, Direction::East, Direction::West};
    for (int i = 0; i < 4; ++i) {
        std::pair<int, int> offset = getDirectionOffset(exitDirs[i]);
        int neighborX = exitX + offset.first;
        int neighborY = exitY + offset.second;
        
        if (isInside(neighborX, neighborY) && !grid[neighborY][neighborX].isWall()) {
            exitAccessible = true;
            break;
        }
    }
    
    
    if (!exitAccessible) {
        for (int i = 0; i < 4; ++i) {
            std::pair<int, int> offset = getDirectionOffset(exitDirs[i]);
            int neighborX = exitX + offset.first;
            int neighborY = exitY + offset.second;
            
            if (isInside(neighborX, neighborY)) {
                grid[neighborY][neighborX].setType(CellType::Normal);
                break;
            }
        }
    }
}

void Maze::placeRandomHintSources() {
    std::random_device rd;
    std::mt19937 rng(rd());
    std::uniform_int_distribution<int> xDist(0, WIDTH - 1);
    std::uniform_int_distribution<int> yDist(0, HEIGHT - 1);
    std::uniform_int_distribution<int> radiusDist(3, 5);
    std::uniform_int_distribution<int> windDist(2, 3);
    
    
    sources.clear();
    
    
    auto isValidHintPosition = [this](int x, int y) -> bool {
        if (!isInside(x, y)) {
            return false;
        }
        if (grid[y][x].isWall()) {
            return false;
        }
        if (x == startX && y == startY) {
            return false;
        }
        if (x == exitX && y == exitY) {
            return false;
        }
        return true;
    };
    
   
    auto isPositionTaken = [this](int x, int y) -> bool {
        for (const auto& source : sources) {
            if (source.x == x && source.y == y) {
                return true;
            }
        }
        return false;
    };
    
    
    int waterX, waterY;
    int attempts = 0;
    do {
        waterX = xDist(rng);
        waterY = yDist(rng);
        attempts++;
    } while ((!isValidHintPosition(waterX, waterY) || isPositionTaken(waterX, waterY)) && attempts < 100);
    
    if (attempts < 100) {
        HintSource waterSource;
        waterSource.x = waterX;
        waterSource.y = waterY;
        waterSource.radius = radiusDist(rng);
        waterSource.hint = std::make_unique<WaterHint>();
        sources.push_back(std::move(waterSource));
    }
    
  
    int dangerX, dangerY;
    attempts = 0;
    do {
        dangerX = xDist(rng);
        dangerY = yDist(rng);
        attempts++;
    } while ((!isValidHintPosition(dangerX, dangerY) || isPositionTaken(dangerX, dangerY)) && attempts < 100);
    
    if (attempts < 100) {
        HintSource dangerSource;
        dangerSource.x = dangerX;
        dangerSource.y = dangerY;
        dangerSource.radius = radiusDist(rng);
        dangerSource.hint = std::make_unique<DangerHint>();
        sources.push_back(std::move(dangerSource));
    }
    
  
    int soundX, soundY;
    attempts = 0;
    do {
        soundX = xDist(rng);
        soundY = yDist(rng);
        attempts++;
    } while ((!isValidHintPosition(soundX, soundY) || isPositionTaken(soundX, soundY)) && attempts < 100);
    
    if (attempts < 100) {
        HintSource soundSource;
        soundSource.x = soundX;
        soundSource.y = soundY;
        soundSource.radius = radiusDist(rng);
        soundSource.hint = std::make_unique<SoundHint>();
        sources.push_back(std::move(soundSource));
    }
    
    
    int windRadius = windDist(rng);
    std::vector<std::pair<int, int>> validWindPositions;
    
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            int dist = manhattanDistance(x, y, exitX, exitY);
            if (dist >= 2 && dist <= 3 && isValidHintPosition(x, y) && !isPositionTaken(x, y)) {
                validWindPositions.push_back(std::make_pair(x, y));
            }
        }
    }
    
    if (!validWindPositions.empty()) {
        std::uniform_int_distribution<int> windPosDist(0, validWindPositions.size() - 1);
        int windIndex = windPosDist(rng);
        HintSource windSource;
        windSource.x = validWindPositions[windIndex].first;
        windSource.y = validWindPositions[windIndex].second;
        windSource.radius = radiusDist(rng);
        windSource.hint = std::make_unique<WindHint>();
        sources.push_back(std::move(windSource));
    }
}

std::vector<std::string> Maze::renderHidden(int playerX, int playerY) const {
    std::vector<std::string> result;
    
    for (int y = 0; y < HEIGHT; ++y) {
        std::string line = "#";
        
        for (int x = 0; x < WIDTH; ++x) {
            if (x == playerX && y == playerY) {
                line += '@';
            } else {
                line += ' ';
            }
        }
        
        line += "#";
        result.push_back(line);
    }
    
    return result;
}

int Maze::manhattanDistance(int ax, int ay, int bx, int by) {
    return std::abs(ax - bx) + std::abs(ay - by);
}

Direction Maze::directionFromPlayerToSource(int playerX, int playerY, int srcX, int srcY) {
    int dx = srcX - playerX;
    int dy = srcY - playerY;
    
    if (std::abs(dx) >= std::abs(dy)) {
        return dx > 0 ? Direction::East : Direction::West;
    } else {
        return dy > 0 ? Direction::South : Direction::North;
    }
}

std::vector<std::string> Maze::getPerceptionHints(int playerX, int playerY) const {
    std::vector<std::string> perceptions;
    
    for (const auto& source : sources) {
        int dist = manhattanDistance(playerX, playerY, source.x, source.y);
        
        if (dist > source.radius) {
            continue;
        }
        
        Direction dir;
        if (dist == 0) {
            dir = Direction::North; 
        } else {
            dir = directionFromPlayerToSource(playerX, playerY, source.x, source.y);
        }
        
        std::string description = source.hint->getDescription(dist, dir);
        perceptions.push_back(description);
    }
    
    if (perceptions.empty()) {
        perceptions.push_back("Silence surrounds you.");
    }
    
    return perceptions;
}

