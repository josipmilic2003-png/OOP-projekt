#pragma once

#include <string>

enum class Direction {
    North,
    South,
    East,
    West
};

inline std::pair<int, int> getDirectionOffset(Direction dir) {
    switch (dir) {
        case Direction::North:
            return {0, -1};
        case Direction::South:
            return {0, 1};
        case Direction::East:
            return {1, 0};
        case Direction::West:
            return {-1, 0};
        default:
            return {0, 0};
    }
}

inline std::string directionToString(Direction dir) {
    switch (dir) {
        case Direction::North:
            return "north";
        case Direction::South:
            return "south";
        case Direction::East:
            return "east";
        case Direction::West:
            return "west";
        default:
            return "unknown";
    }
}

class Hint {
public:
    virtual ~Hint() = default;
    
    virtual std::string getDescription(int distance, Direction direction) const = 0;
};

class WaterHint : public Hint {
public:
    std::string getDescription(int distance, Direction direction) const override;
};

class WindHint : public Hint {
public:
    std::string getDescription(int distance, Direction direction) const override;
};

class DangerHint : public Hint {
public:
    std::string getDescription(int distance, Direction direction) const override;
};

class SoundHint : public Hint {
public:
    std::string getDescription(int distance, Direction direction) const override;
};

