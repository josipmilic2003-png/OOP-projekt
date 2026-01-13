#pragma once

#include <string>

enum class Direction {
    North,
    South,
    East,
    West
};

// Helper funkcija za pomak (dx, dy) po Direction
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

// Helper funkcija za pretvaranje Direction u string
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

// Abstract base class za različite tipove hintova
class Hint {
public:
    virtual ~Hint() = default;
    
    // Generira opis na temelju distance (0 = na izvoru) i direction (gdje se izvor nalazi)
    virtual std::string getDescription(int distance, Direction direction) const = 0;
};

// Derived klasa za vodu
class WaterHint : public Hint {
public:
    std::string getDescription(int distance, Direction direction) const override;
};

// Derived klasa za vjetar
class WindHint : public Hint {
public:
    std::string getDescription(int distance, Direction direction) const override;
};

// Derived klasa za opasnost
class DangerHint : public Hint {
public:
    std::string getDescription(int distance, Direction direction) const override;
};

// Derived klasa za zvuk
class SoundHint : public Hint {
public:
    std::string getDescription(int distance, Direction direction) const override;
};

